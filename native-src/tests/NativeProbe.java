package com.alensw.jni;

import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.os.ParcelFileDescriptor;
import android.os.StatFs;
import android.system.Os;
import android.system.OsConstants;
import java.io.*;
import java.lang.reflect.Method;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.security.MessageDigest;
import java.util.*;
import static com.alensw.jni.JniUtils.*;

/** Runs in a fresh ART process per library. The only writable inputs are fixture copies. */
public final class NativeProbe {
    private static File fixtures, work;
    private static int rows;
    private static void report(String key, Object value) {
        System.out.println("QPIC\t" + key + "\t" + value);
        ++rows;
    }
    private static void require(boolean value, String message) {
        if (!value) throw new AssertionError(message);
    }
    private static byte[] bytes(File f) throws IOException {
        ByteArrayOutputStream out = new ByteArrayOutputStream();
        try (InputStream in = new FileInputStream(f)) {
            byte[] buf = new byte[8192];
            for (int n; (n = in.read(buf)) != -1;) out.write(buf, 0, n);
        }
        return out.toByteArray();
    }
    private static void put(File f, byte[] b) throws IOException {
        try (OutputStream out = new FileOutputStream(f)) { out.write(b); }
    }
    private static String digest(byte[] b) throws Exception {
        if (b == null) return "null";
        StringBuilder hex = new StringBuilder();
        for (byte v : MessageDigest.getInstance("SHA-256").digest(b))
            hex.append(String.format(Locale.ROOT, "%02x", v & 255));
        return b.length + ":" + hex;
    }
    private static void writtenJpeg(String name, File file) throws Exception {
        byte[] b = bytes(file);
        report(name + ".bytes", digest(b));
        // The original writes all 12 entry bytes, but only assigns a two-byte
        // SHORT value. Compare *every other byte* as a second, independent row.
        for (int i = 2; i + 4 < b.length && (b[i] & 255) == 255;) {
            int marker = b[i+1] & 255, n = ((b[i+2] & 255) << 8) | (b[i+3] & 255);
            if (marker == 0xda || n < 2 || i+2+n > b.length) break;
            if (marker == 0xe1 && n >= 16 && b[i+4]=='E' && b[i+5]=='x' && b[i+6]=='i'
                    && b[i+7]=='f' && b[i+8]==0 && b[i+9]==0) {
                int t = i + 10, end = i+2+n;
                ByteBuffer view = ByteBuffer.wrap(b).order(b[t]=='M' ? ByteOrder.BIG_ENDIAN : ByteOrder.LITTLE_ENDIAN);
                int d = t + view.getInt(t+4);
                require(d >= t && d+2 <= end, "TIFF root");
                int entries = view.getShort(d) & 65535;
                for (int k=0; k<entries; k++) {
                    int e = d+2+12*k;
                    require(e+12 <= end, "IFD0 entry");
                    if (view.getShort(e)==0x112 && view.getShort(e+2)==3 && view.getInt(e+4)==1) {
                        b[e+10] = b[e+11] = 0;
                        report(name + ".defined-bytes", digest(b));
                        return;
                    }
                }
            }
            i += n+2;
        }
        throw new AssertionError("missing IFD0 SHORT Orientation in " + name);
    }
    private static final int READ = ParcelFileDescriptor.MODE_READ_ONLY;
    private static final int RW = ParcelFileDescriptor.MODE_READ_WRITE;
    private static long pos(ParcelFileDescriptor fd) throws Exception {
        return Os.lseek(fd.getFileDescriptor(), 0, OsConstants.SEEK_CUR);
    }
    private static String info(int h) {
        int[] v = new int[7]; int i = 0;
        for (int tag : new int[]{1,2,3,4,10,11,17}) v[i++] = exifGetInfo(h, tag);
        return Arrays.toString(v);
    }
    private static String value(int h, int tag, boolean gps) {
        Object v = exifGetValue(h, tag, gps);
        if (v == null) return "null";
        return v instanceof byte[] ? "bytes:" + Arrays.toString((byte[])v)
                                   : v.getClass().getSimpleName() + ":" + v;
    }
    private static void exif() throws Exception {
        for (String name : new String[]{"plain","little","big","no-tag","offset"}) {
            File f = new File(work, name + ".jpg");
            put(f, bytes(new File(fixtures, f.getName())));
            try (ParcelFileDescriptor fd = ParcelFileDescriptor.open(f, RW)) {
                if (name.equals("offset")) Os.lseek(fd.getFileDescriptor(), 9, OsConstants.SEEK_SET);
                int h = exifOpenFD(fd.getFd(), true);
                require(h != 0, "open jpeg " + name);
                report(name + ".fd", pos(fd));
                report(name + ".info", info(h));
                for (int tag : new int[]{0x10f,0x110,0x112,0x829a,0x8827,0x9204,0xa002,
                                         0xc010,0xc011,0xc012,0xc013,0xaaaa})
                    report(name + ".t" + tag, value(h, tag, false));
                report(name + ".gps-ascii", value(h, 1, true));
                report(name + ".gps", Arrays.toString(exifGet3RealValue(h, 2, true)));
                report(name + ".thumb", digest(exifGetThumbnail(h)));
                if (!name.equals("offset")) {
                    report(name + ".set", exifSetDegrees(h, -90));
                    report(name + ".after-set", info(h));
                    report(name + ".fd-write", pos(fd));
                    writtenJpeg(name, f);
                    BitmapFactory.Options size = new BitmapFactory.Options();
                    size.inJustDecodeBounds = true;
                    BitmapFactory.decodeFile(f.getAbsolutePath(), size);
                    report(name + ".jpeg-size", size.outWidth + "x" + size.outHeight);
                    Os.lseek(fd.getFileDescriptor(), 0, OsConstants.SEEK_SET);
                    int readback = exifOpenFD(fd.getFd(), false);
                    report(name + ".reopen", info(readback));
                    exifClose(readback);
                }
                exifClose(h);
            }
        }
        File f = new File(work, "copy-exif.jpg");
        put(f, bytes(new File(fixtures, "plain.jpg")));
        try (ParcelFileDescriptor src = ParcelFileDescriptor.open(new File(fixtures, "big.jpg"), READ);
             ParcelFileDescriptor dst = ParcelFileDescriptor.open(f, RW)) {
            int a = exifOpenFD(src.getFd(), false), b = exifOpenFD(dst.getFd(), true);
            require(a != 0 && b != 0, "copy exif handles");
            report("save", exifSaveTo(a, b));
            report("save.source", info(a) + "/" + digest(exifGetThumbnail(a)));
            report("save.target-before-reopen", info(b));
            exifClose(a); exifClose(b);
            Os.lseek(dst.getFileDescriptor(), 0, OsConstants.SEEK_SET);
            int h = exifOpenFD(dst.getFd(), false);
            writtenJpeg("save", f);
            report("save.reopen", info(h) + "/" + value(h, 0x10f, false));
            exifClose(h);
        }
    }
    private static void gif(String name, boolean bitmap, int sample) throws Exception {
        String prefix = name + (bitmap ? ".bitmap" : ".array") + sample;
        int g;
        try (ParcelFileDescriptor fd = ParcelFileDescriptor.open(new File(fixtures, name + ".gif"), READ)) {
            Os.lseek(fd.getFileDescriptor(), 3, OsConstants.SEEK_SET);
            g = gifOpenFD(fd.getFd(), bitmap);
            require(g != 0, "open gif " + prefix);
            report(prefix + ".fd", pos(fd));
        }
        int w = gifGetImageWidth(g), h = gifGetImageHeight(g), count = gifGetFrameCount(g);
        require(w > 0 && h > 0 && w <= 80 && h <= 60 && count > 0 && count <= 3, "gif geometry");
        report(prefix + ".meta", w + "x" + h + "/" + count + "/" + gifGetDuration(g));
        int id = gifAllocBuffer(w * h);
        require(id != 0, "gif buffer");
        int[] canvas = new int[(w/sample) * (h/sample)];
        Bitmap bmp = bitmap ? Bitmap.createBitmap(w/sample, h/sample, Bitmap.Config.ARGB_8888) : null;
        gifSetBkColor(g, 0xff557755);
        for (int i=0; i<count; ++i) {
            int delay = gifDecodeFrame(g, i, id);
            boolean ok = bitmap ? gifDrawFrame(g, i, id, bmp) : gifDrawFrame2(g, i, id, canvas, sample);
            if (bitmap) bmp.getPixels(canvas, 0, w/sample, 0, 0, w/sample, h/sample);
            if (canvas.length > 64) {
                ByteArrayOutputStream b = new ByteArrayOutputStream();
                DataOutputStream pixels = new DataOutputStream(b);
                for (int color : canvas) pixels.writeInt(color);
                report(prefix + ".frame" + i, delay + "/" + ok + "/" + digest(b.toByteArray()));
            } else report(prefix + ".frame" + i, delay + "/" + ok + "/" + Arrays.toString(canvas));
        }
        if (bmp != null) bmp.recycle();
        gifFreeBuffer(id);
        gifClose(g);
    }
    private static final long MTIME = 1600000000000L;
    public static final class Folder extends File {
        final List<String> events = new ArrayList<>();
        boolean interrupt;
        Folder(File parent, String name) { super(parent, name); }
        public void item(char type, int t, long size, String name) {
            if (interrupt) throw new IllegalStateException("test callback");
            events.add(type + ":" + name + ":" + t + ":" + size);
        }
    }
    private static void scan(int s, Folder folder, int flags, boolean dirs, String label) {
        folder.events.clear();
        int result = dirs ? fsScanFolders(s, folder, flags) : fsScanPictures(s, folder, flags);
        Collections.sort(folder.events); // readdir has no portable ordering guarantee
        report(label, result + "/" + folder.events);
    }
    private static void scanner() throws Exception {
        Folder folder = new Folder(work, "scan");
        require(folder.mkdir(), "mkdir scan");
        for (String n : new String[]{"dir",".hidden-dir","a.JPG","b.mp4","dup.jpeg",".h.jpg","no.txt","long.jpggg"}) {
            File f = new File(folder, n);
            if (n.endsWith("dir")) require(f.mkdir(), "mkdir " + n);
            else put(f, new byte[]{5,8,13});
            require(f.setLastModified(MTIME), "set time " + n);
        }
        Method m = Folder.class.getMethod("item", char.class, int.class, long.class, String.class);
        int s = fsCreateScanner(m);
        require(s != 0, "scanner");
        fsInitExtensions(s, "prefix/Ijpg/Vmp4/Ijpeg/VJPG");
        scan(s, folder, 0, true, "scan.dir");
        scan(s, folder, 0xf2, true, "scan.dir.hidden.meta");
        scan(s, folder, 0, false, "scan.media");
        scan(s, folder, 0xf3, false, "scan.combined.meta");
        fsCancelScan(s, true);
        scan(s, folder, 1, false, "scan.cancel");
        fsCancelScan(s, false);
        fsInitExtensions(s, "/Vjpeg");
        scan(s, folder, 0, false, "scan.reinit");
        require(new File(folder, ".nomedia").createNewFile(), "create .nomedia");
        scan(s, folder, 8, false, "scan.nomedia");
        Folder nonAscii = new Folder(work, "unicode-ext");
        require(nonAscii.mkdir() && new File(nonAscii, "p.\u00ea").createNewFile(), "unicode name");
        fsInitExtensions(s, "/I\u00e9/V\u00ea");
        scan(s, nonAscii, 0, false, "scan.abi-char");
        Folder empty = new Folder(work, "empty-dir");
        require(empty.mkdir(), "empty dir");
        scan(s, empty, 1, false, "scan.empty");
        scan(s, empty, 0, false, "scan.empty.media-only");
        folder.interrupt = true;
        scan(s, folder, 0, true, "scan.callback-error");
        folder.interrupt = false;
        for (int i=0; i<305; i++) require(new File(empty, "ignored" + i).createNewFile(), "entry");
        fsCancelScan(s, true);
        scan(s, empty, 1, false, "scan.cancel-at-300");
        fsCancelScan(s, false);
        fsDestroyScanner(s);
        report("scan.closed-null", fsScanFolders(0, folder, 0));
    }
    private static void files() throws Exception {
        File a = new File(work,"input"), b = new File(work,"output"), empty = new File(work,"empty");
        byte[] input = new byte[8205];
        for (int i=0; i<input.length; i++) input[i] = (byte)(i % 251);
        put(a, input); put(b, new byte[]{1,2,3,4}); put(empty, new byte[0]);
        require(a.setLastModified(MTIME), "file mtime");
        report("file.size", fuGetFileSize(a.getPath()));
        report("file.time", fuGetFileTime(a.getPath()));
        File sparse = new File(work, "sparse");
        try (RandomAccessFile file = new RandomAccessFile(sparse, "rw")) {
            file.setLength((1L << 32) + 17); // sparse extent; no image buffer or bulk copy
        }
        report("file.size64", fuGetFileSize(sparse.getPath()));
        long available = fuGetAvailBytes(work.getPath());
        long actual = new StatFs(work.getPath()).getAvailableBytes();
        report("file.space", available > 0 && Math.abs(actual - available) < 1024L * 1024);
        report("file.nomedia", fuHasNoMedia(new File(work,"scan/dir").getPath()));
        report("file.clean", fuHasNoMedia(a.getPath()));
        try (ParcelFileDescriptor in = ParcelFileDescriptor.open(a, READ);
             ParcelFileDescriptor out = ParcelFileDescriptor.open(b, RW);
             ParcelFileDescriptor zero = ParcelFileDescriptor.open(empty, READ)) {
            Os.lseek(in.getFileDescriptor(), 4, OsConstants.SEEK_SET);
            Os.lseek(out.getFileDescriptor(), 2, OsConstants.SEEK_SET);
            report("file.fd", fuCopyFD(in.getFd(), out.getFd()));
            report("file.offsets", pos(in) + "/" + pos(out));
            report("file.empty", fuCopyFD(zero.getFd(), out.getFd()));
        }
        report("file.copy-content", digest(bytes(b)));
        put(a, new byte[]{99,98});
        report("file.byname", fuCopyFile(a.getPath(), b.getPath()) + "/" + digest(bytes(b)));
        int[] sockets = new int[2];
        boolean ok = fuSocketPair(sockets);
        report("file.socketpair", ok);
        if (ok) {
            try (ParcelFileDescriptor s0 = ParcelFileDescriptor.adoptFd(sockets[0]);
                 ParcelFileDescriptor s1 = ParcelFileDescriptor.adoptFd(sockets[1])) {
                Os.write(s0.getFileDescriptor(), new byte[]{42}, 0, 1);
                byte[] recv = new byte[1];
                report("file.socket-io", Os.read(s1.getFileDescriptor(), recv, 0, 1) + "/" + recv[0]);
            }
        }
    }
    public static void main(String[] args) throws Exception {
        fixtures = new File(args[1]); work = new File(args[2]);
        require(work.mkdir(), "new run directory");
        System.load(args[0]);
        init(work.getPath()); // ignored by original JniUtils; return may be an ASLR-dependent pointer
        exif(); scanner(); files();
        for (boolean bitmap : new boolean[]{false, true}) {
            gif("frames", bitmap, 1);
            gif("frames", bitmap, 2);
            gif("dictionary", bitmap, 1);
            gif("wide", bitmap, 1);
        }
        System.out.println("QPIC-END\t" + rows);
    }
}
