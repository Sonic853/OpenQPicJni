package org.openqpic.bench;

import android.app.Activity;
import android.app.Instrumentation;
import android.content.Context;
import android.graphics.Bitmap;
import android.os.Build;
import android.os.Bundle;
import android.os.ParcelFileDescriptor;
import android.system.Os;
import android.util.Log;
import java.io.*;
import java.lang.reflect.Method;
import java.security.MessageDigest;
import org.json.JSONArray;
import org.json.JSONObject;
import static com.alensw.jni.JniUtils.*;

/** Identical runner DEX for both APKs. All times are monotonic wall-clock nanoseconds. */
public final class Bench extends Instrumentation {
    private static final int W = 192, H = 128, FRAMES = 8, ENTRIES = 256, MATCHES = 192;
    private static final int READ = ParcelFileDescriptor.MODE_READ_ONLY;
    private static final int RW = ParcelFileDescriptor.MODE_READ_WRITE;
    private static final long MTIME = 1600000000L;
    private static final String[] EXT = {".jpg", ".png", ".mp4", ".txt"};
    private Bundle args;
    private boolean javaVersion;
    private Context app;
    private final JSONObject samples = new JSONObject(), checks = new JSONObject();

    @Override public void onCreate(Bundle extras) { super.onCreate(extras); args = extras; start(); }
    @Override public void onStart() {
        Bundle result = new Bundle();
        try {
            app = getTargetContext();
            javaVersion = app.getPackageName().endsWith(".jvm");
            if (javaVersion) {
                Class.forName("com.alensw.jni.MediaDates").getMethod("configure", Context.class).invoke(null, app);
                Class.forName("com.alensw.jni.QuickPicExif").getMethod("setCacheDirectory", File.class)
                    .invoke(null, app.getCacheDir());
            }
            int warm = Integer.parseInt(args.getString("warm")), reps = Integer.parseInt(args.getString("reps"));
            runCases(warm, reps);
            JSONObject record = new JSONObject();
            record.put("bits", android.os.Process.is64Bit() ? 64 : 32);
            record.put("java", javaVersion);
            record.put("build", Build.FINGERPRINT);
            record.put("checks", checks);
            record.put("samples_ns", samples);
            result.putString("qpic", record.toString());
            finish(Activity.RESULT_OK, result);
        } catch (Throwable t) {
            result.putString("failure", Log.getStackTraceString(t));
            finish(Activity.RESULT_CANCELED, result);
        }
    }

    private static void check(boolean ok, String why) { if (!ok) throw new AssertionError(why); }
    private void record(String key, int iteration, long ns) throws Exception {
        if (iteration < 0) return;
        JSONArray series = samples.optJSONArray(key);
        if (series == null) { series = new JSONArray(); samples.put(key, series); }
        series.put(ns);
    }
    private static String hex(byte[] bytes) {
        StringBuilder s = new StringBuilder();
        for (byte b : bytes) s.append(Character.forDigit((b & 255) >>> 4, 16)).append(Character.forDigit(b & 15, 16));
        return s.toString();
    }
    private static String hashFile(File file) throws Exception {
        MessageDigest h = MessageDigest.getInstance("SHA-256");
        try (InputStream in = new FileInputStream(file)) {
            byte[] buf = new byte[65536];
            for (int n; (n = in.read(buf)) != -1;) h.update(buf, 0, n);
        }
        return hex(h.digest());
    }
    private File asset(String name, String local) throws IOException {
        File f = new File(app.getFilesDir(), local);
        try (InputStream in = app.getAssets().open(name); FileOutputStream out = new FileOutputStream(f)) {
            byte[] buf = new byte[65536];
            for (int n; (n = in.read(buf)) != -1;) out.write(buf, 0, n);
            out.getFD().sync();
        }
        return f;
    }

    // The native scanner calls an instance method on a java.io.File. The checksum is
    // order independent, since readdir/listFiles need not use the same order.
    public static final class Folder extends File {
        int count, nameKindSum;
        long bytes, seconds;
        Folder(File parent) { super(parent, "scan"); }
        public void hit(char kind, int time, long size, String name) {
            ++count; nameKindSum += name.hashCode() * 31 + kind; bytes += size; seconds += time;
        }
        void reset() { count = nameKindSum = 0; bytes = seconds = 0; }
    }
    private void scan(int handle, Folder folder, int flags, int expected, int iteration) throws Exception {
        folder.reset();
        long t = System.nanoTime();
        int n = fsScanPictures(handle, folder, flags);
        long elapsed = System.nanoTime() - t;
        check(n == MATCHES && folder.count == MATCHES && folder.nameKindSum == expected
            && folder.bytes == (flags == 0 ? 0 : MATCHES * 3L)
            && folder.seconds == (flags == 0 ? 0 : MATCHES * MTIME), "scan result/metadata: " + flags);
        record(flags == 0 ? "scan_names" : "scan_stat", iteration, elapsed);
    }

    private static void play(int gif, int buf, Bitmap dst, MessageDigest verify) {
        int[] px = verify == null ? null : new int[W * H];
        byte[] rgba = verify == null ? null : new byte[W * H * 4];
        for (int i = 0; i < FRAMES; i++) {
            check(gifDecodeFrame(gif, i, buf) == 80 && gifDrawFrame(gif, i, buf, dst), "GIF frame " + i);
            if (verify == null) continue;
            dst.getPixels(px, 0, W, 0, 0, W, H);
            int j = 0;
            for (int color : px) {
                rgba[j++] = (byte)(color >>> 16); rgba[j++] = (byte)(color >>> 8);
                rgba[j++] = (byte)color; rgba[j++] = (byte)(color >>> 24);
            }
            verify.update(rgba);
        }
    }
    private static void freshPass(int fd, Bitmap dst) {
        int gif = gifOpenFD(fd, true), buf = gifAllocBuffer(W * H);
        check(gif != 0 && buf != 0, "new GIF");
        try { play(gif, buf, dst, null); }
        finally { gifFreeBuffer(buf); gifClose(gif); }
    }

    private void copy(File src, File dst, int iteration) throws Exception {
        try (ParcelFileDescriptor in = ParcelFileDescriptor.open(src, READ);
             ParcelFileDescriptor out = ParcelFileDescriptor.open(dst,
                 RW | ParcelFileDescriptor.MODE_CREATE | ParcelFileDescriptor.MODE_TRUNCATE)) {
            int a = in.getFd(), b = out.getFd();
            long t = System.nanoTime();
            boolean ok = fuCopyFD(a, b);
            long returned = System.nanoTime();
            // The pinned Java implementation already fsyncs before returning.
            long synced = returned;
            if (!javaVersion) { Os.fsync(out.getFileDescriptor()); synced = System.nanoTime(); }
            check(ok && dst.length() == src.length(), "copy result/length");
            record("copy_return", iteration, returned - t);
            record("copy_synced", iteration, synced - t);
        }
    }

    private void runCases(int warm, int reps) throws Exception {
        File gifFile = asset("clip.gif", "clip.gif"), jpeg = asset("photo.jpg", "photo.jpg");
        File edit = asset("photo.jpg", "edit.jpg"), src = asset("copy.bin", "copy.bin");
        File dst = new File(app.getFilesDir(), "copied.bin");
        Folder folder = new Folder(app.getFilesDir());
        check(folder.isDirectory() || folder.mkdir(), "scan directory");
        int expected = 0;
        for (int i = 0; i < ENTRIES; i++) {
            int k = i % 4; String name = "pic" + i + EXT[k];
            File entry = new File(folder, name);
            if (!entry.isFile()) try (FileOutputStream out = new FileOutputStream(entry)) { out.write(new byte[]{1,2,3}); }
            check(entry.length() == 3 && entry.setLastModified(MTIME * 1000), "scan input");
            if (k != 3) expected += name.hashCode() * 31 + (k == 2 ? 'V' : 'I');
        }
        Method m = Folder.class.getMethod("hit", char.class, int.class, long.class, String.class);
        int scanner = fsCreateScanner(m);
        check(scanner != 0, "scanner"); fsInitExtensions(scanner, "/Ijpg/Ipng/Vmp4");
        Bitmap canvas = Bitmap.createBitmap(W, H, Bitmap.Config.ARGB_8888);
        try (ParcelFileDescriptor gfd = ParcelFileDescriptor.open(gifFile, READ);
             ParcelFileDescriptor efd = ParcelFileDescriptor.open(jpeg, READ);
             ParcelFileDescriptor writable = ParcelFileDescriptor.open(edit, RW)) {
            int gf = gfd.getFd(), ef = efd.getFd();
            int live = gifOpenFD(gf, true), buf = gifAllocBuffer(W * H), editor = exifOpenFD(writable.getFd(), false);
            check(live != 0 && buf != 0 && editor != 0, "open handles");
            try {
                check(gifGetImageWidth(live) == W && gifGetImageHeight(live) == H
                    && gifGetFrameCount(live) == FRAMES && gifGetDuration(live) == 80 * FRAMES, "GIF metadata");
                MessageDigest digest = MessageDigest.getInstance("SHA-256");
                play(live, buf, canvas, digest);
                checks.put("frames_rgba_sha256", hex(digest.digest()));
                int angle = 0; // Source orientation is 90; every timed edit changes it.
                for (int i = -warm; i < reps; ++i) {
                    long t = System.nanoTime();
                    int g = gifOpenFD(gf, true); gifClose(g);
                    long elapsed = System.nanoTime() - t;
                    check(g != 0, "open"); record("gif_open_close", i, elapsed);

                    t = System.nanoTime(); freshPass(gf, canvas);
                    record("gif_first_8", i, System.nanoTime() - t);
                    t = System.nanoTime(); play(live, buf, canvas, null);
                    record("gif_replay_8", i, System.nanoTime() - t);

                    t = System.nanoTime();
                    int h = exifOpenFD(ef, true);
                    check(h != 0, "EXIF handle");
                    int width = exifGetInfo(h, 1), height = exifGetInfo(h, 2), orientation = exifGetInfo(h, 4);
                    Object iso = exifGetValue(h, 0x8827, false);
                    exifClose(h);
                    elapsed = System.nanoTime() - t;
                    check(width == 1024 && height == 768 && orientation == 90
                        && Integer.valueOf(640).equals(iso), "EXIF payload");
                    record("exif_read", i, elapsed);

                    t = System.nanoTime();
                    boolean written = exifSetDegrees(editor, angle);
                    if (!javaVersion) Os.fsync(writable.getFileDescriptor());
                    elapsed = System.nanoTime() - t;
                    try (ParcelFileDescriptor readback = ParcelFileDescriptor.open(edit, READ)) {
                        int read = exifOpenFD(readback.getFd(), true);
                        check(written && read != 0 && exifGetInfo(read, 4) == angle, "EXIF write readback");
                        exifClose(read);
                    }
                    record("exif_edit_synced", i, elapsed);
                    angle = angle == 0 ? 90 : 0;
                    scan(scanner, folder, 0, expected, i); scan(scanner, folder, 0xf0, expected, i);
                    copy(src, dst, i);
                }
            } finally { exifClose(editor); gifFreeBuffer(buf); gifClose(live); }
        } finally { canvas.recycle(); fsDestroyScanner(scanner); }
        checks.put("copy_sha256", hashFile(dst));
        checks.put("copy_bytes", dst.length());
        checks.put("scan_matches", MATCHES);
    }
}
