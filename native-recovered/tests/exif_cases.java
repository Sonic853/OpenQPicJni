package com.alensw.jni;

import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.FileDescriptor;
import java.io.IOException;
import java.io.RandomAccessFile;
import java.lang.reflect.Field;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.nio.charset.StandardCharsets;
import java.util.Arrays;

// Standalone ART / POSIX JVM probe. Compile this file on its own: its facade has
// the application's JNI names but no Android Activity or static library loader.
final class JniUtils {
    static native int init(String path);
    static native int exifOpenFD(int fd, boolean flag);
    static native void exifClose(int h);
    static native int exifGetInfo(int h, int which);
    static native Object exifGetValue(int h, int id, boolean gps);
    static native double[] exifGet3RealValue(int h, int id, boolean gps);
    static native byte[] exifGetThumbnail(int h);
    static native boolean exifSetDegrees(int h, int degrees);
    static native boolean exifSaveTo(int src, int dst);
}

public final class exif_cases {
    static int checks;
    static File work;
    static final ByteOrder II = ByteOrder.LITTLE_ENDIAN, MM = ByteOrder.BIG_ENDIAN;
    static void check(boolean ok, String what) {
        if (!ok) throw new AssertionError(what);
        ++checks;
    }
    static byte[] ascii(String s) { return s.getBytes(StandardCharsets.US_ASCII); }
    static byte[] join(byte[]... parts) {
        ByteArrayOutputStream out = new ByteArrayOutputStream();
        for (byte[] p : parts) out.write(p, 0, p.length);
        return out.toByteArray();
    }
    static byte[] octets(int... b) {
        byte[] r = new byte[b.length];
        for (int i = 0; i < r.length; ++i) r[i] = (byte)b[i];
        return r;
    }
    static byte[] marker(int id, byte[] p) {
        return join(octets(255, id, (p.length + 2) >> 8, p.length + 2), p);
    }
    static byte[] app1(byte[] tiff) { return marker(225, join(ascii("Exif\0\0"), tiff)); }
    static final byte[] XMP = marker(225, ascii("http://ns.adobe.com/xap/1.0/\0" +
        "<rdf:Description xmlns:GPano=\"http://ns.google.com/photos/1.0/panorama/\"/>"));

    // Complete grayscale 7x5 baseline JPEG: one constant 8x8 block. The two
    // one-bit canonical Huffman codes encode a zero DC difference and AC EOB.
    static byte[] jpeg(byte[]... segments) {
        byte[] quant = new byte[65];
        Arrays.fill(quant, 1, quant.length, (byte)1);
        byte[] huff = new byte[36];
        huff[1] = huff[19] = 1;
        huff[18] = 16;
        return join(octets(255,216), join(segments), marker(219, quant),
            marker(192, octets(8,0,5,0,7,1,1,17,0)), marker(196,huff),
            marker(218,octets(1,1,0,0,63,0)), octets(63,255,217));
    }

    static final class Photo implements AutoCloseable {
        final File file;
        final RandomAccessFile rw;
        int h;
        Photo(byte[] content) throws Exception {
            file = File.createTempFile("qpic-exif-", ".jpg", work);
            rw = new RandomAccessFile(file, "rw");
            rw.write(content);
            reopen();
        }
        void reopen() throws Exception {
            if (h != 0) JniUtils.exifClose(h);
            rw.seek(0);
            Field raw;
            try { raw = FileDescriptor.class.getDeclaredField("descriptor"); } // ART
            catch (NoSuchFieldException e) { raw = FileDescriptor.class.getDeclaredField("fd"); }
            raw.setAccessible(true);
            h = JniUtils.exifOpenFD(raw.getInt(rw.getFD()), true);
            check(h != 0 && rw.getFilePointer() == 0, "seekable JPEG open/offset");
        }
        byte[] bytes() throws Exception {
            long pos = rw.getFilePointer();
            byte[] b = new byte[(int)rw.length()];
            rw.seek(0); rw.readFully(b); rw.seek(pos);
            return b;
        }
        int info(int sel) { return JniUtils.exifGetInfo(h, sel); }
        Object val(int id) { return JniUtils.exifGetValue(h, id, false); }
        void rotate(int n) { check(JniUtils.exifSetDegrees(h, n), "set " + n); }
        public void close() throws IOException {
            JniUtils.exifClose(h);
            rw.close();
            if (!file.delete()) throw new AssertionError("temp cleanup: " + file);
        }
    }

    static final class Tiff {
        final ByteBuffer b;
        Tiff(ByteOrder order, int size) {
            b = ByteBuffer.allocate(size).order(order);
            b.putShort(order == II ? (short)0x4949 : (short)0x4d4d).putShort((short)42).putInt(8);
        }
        void record(int at, int id, int type, int count) {
            b.position(at); b.putShort((short)id).putShort((short)type).putInt(count);
        }
        void word(int at, int id, int type, int count, int value) {
            record(at, id, type, count); b.putInt(value);
        }
        void shorts(int at, int id, int... values) {
            record(at, id, 3, values.length);
            for (int v : values) b.putShort((short)v);
        }
        void text(int at, int id, int offset, String s) {
            byte[] v = ascii(s);
            record(at, id, 2, v.length);
            if (v.length > 4) { b.putInt(offset); b.position(offset); }
            b.put(v);
        }
    }

    // Independently placed directories with ample APP1 padding for the preview
    // rewrite. The test deliberately doesn't derive offsets from the native writer.
    static byte[] rich(ByteOrder order, boolean direction, String model) {
        Tiff t = new Tiff(order, 1200);
        t.b.putShort(8, (short)(direction ? 5 : 4));
        t.text(10, 0x10f, 300, "ACME\0X\0");
        t.text(22, 0x110, 316, model + "\0");
        int p = 34;
        if (direction) { t.shorts(p, 0x112, 6); p += 12; }
        t.word(p, 0x8769, 4, 1, 144);
        t.word(p + 12, 0x8825, 4, 1, 240);
        t.b.putInt(p + 24, 80);
        t.b.putShort(80, (short)4);
        t.shorts(82, 0x100, 7);
        byte[] thumb = jpeg();
        t.word(94, 0x201, 4, 1, 512);
        t.word(106, 0x202, 4, 1, thumb.length);
        t.text(118, 0xa431, 0, "ID1\0");
        t.b.putShort(144, (short)6);
        t.word(146, 0x829a, 5, 1, 352);
        t.shorts(158, 0x8827, 640, 800);
        t.word(170, 0x927c, 7, 24, 448);
        t.word(182, 0xc001, 11, 6, 416);
        t.record(194, 0xc002, 6, 1); t.b.put(octets(254,0x31,0x52,0x73));
        t.word(206, 0xc003, 5, 1, 360);
        t.b.putShort(240, (short)2);
        t.text(242, 1, 0, "N\0");
        t.word(254, 2, 5, 3, 384);
        t.b.putInt(352,1).putInt(356,125).putInt(360,0x80000000).putInt(364,2);
        t.b.position(384);
        for (int v : new int[]{37,1,30,1,1,2}) t.b.putInt(v);
        for (int i = 0; i < 6; ++i) t.b.putFloat(416+i*4, i+1.25f);
        for (int i = 0; i < 24; ++i) t.b.put(448+i,(byte)(91-i));
        t.b.position(512); t.b.put(thumb);
        return t.b.array();
    }

    static byte[] small(int orientation) {
        Tiff t = new Tiff(II, 26);
        t.b.putShort(8, (short)1); t.shorts(10, 0x112, orientation);
        return t.b.array();
    }
    static void sameExceptPadding(byte[] actual, byte[] expected, int pad) {
        // Fresh SHORT records in the old libraries specify only the first
        // two bytes of the value field. All other bytes must compare exactly.
        check(actual.length == expected.length, "wire length");
        actual[pad] = expected[pad]; actual[pad+1] = expected[pad+1];
        check(Arrays.equals(actual, expected), "wire bytes except inline SHORT padding");
    }
    static void missingApp1() throws Exception {
        byte[] comment = new byte[10319];
        for (int i=0; i<comment.length; ++i) comment[i]=(byte)(i*17);
        byte[] com = marker(254, comment), plain = jpeg(com);
        try (Photo p = new Photo(plain)) {
            for (int[] pair : new int[][]{{90,6}, {-90,8}, {-450,1}}) {
                p.rotate(pair[0]);
                sameExceptPadding(p.bytes(), jpeg(app1(small(pair[1])), com), 32);
                check(p.rw.getFilePointer() == 38, "write position shared through dup");
                check(p.val(0x112) == null, "temporary root on EXIF-less source");
            }
            p.reopen();
            check(p.info(4)==0 && p.info(1)==7 && p.info(2)==5 && p.info(3)==1, "insert reopen");
        }
        // An existing, tightly packed IFD0 needs 12 more bytes for the new tag.
        Tiff tight = new Tiff(MM, 26);
        tight.b.putShort(8, (short)1); tight.shorts(10, 0x102, 8);
        byte[] compact = app1(tight.b.array());
        try (Photo p = new Photo(jpeg(XMP, compact, com))) {
            byte[] before = p.bytes();
            p.rotate(180);
            byte[] after = p.bytes();
            int end = 2 + XMP.length + compact.length;
            check(after.length==before.length+12 && Arrays.equals(
                Arrays.copyOfRange(before,end,before.length), Arrays.copyOfRange(after,end+12,after.length)),
                "backwards growth of existing non-first APP1");
            p.reopen(); check(p.info(4)==180 && p.info(10)==1, "grown MM IFD0");
        }
    }

    static double firstFloat(ByteOrder order, int i) {
        float v = i+1.25f;
        return order == II ? v : Float.intBitsToFloat(Integer.reverseBytes(Float.floatToRawIntBits(v)));
    }
    static void tags(Photo p, ByteOrder order) {
        check(Arrays.equals((byte[])p.val(0x10f), ascii("ACME")), "first ASCII string");
        check(Integer.valueOf(640).equals(p.val(0x8827)), "first inline SHORT");
        check(Double.valueOf(1.0/125).equals(p.val(0x829a)), "EXIF rational");
        check(Double.valueOf(-1073741824.0).equals(p.val(0xc003)), "type 5 signed numerator");
        boolean arm = System.getProperty("os.arch").toLowerCase().matches("arm.*|aarch.*");
        check(Integer.valueOf(arm ? 254 : -2).equals(p.val(0xc002)), "SBYTE ABI");
        check(p.val(0x927c)==null && Arrays.equals(new double[3],
            JniUtils.exifGet3RealValue(p.h,0x927c,false)), "undefined tag/triple");
        check(Arrays.equals(new double[]{firstFloat(order,0),firstFloat(order,2),firstFloat(order,4)},
            JniUtils.exifGet3RealValue(p.h,0xc001,false)), "native FLOAT, fixed 8-byte stride");
        check(Arrays.equals((byte[])JniUtils.exifGetValue(p.h,1,true),ascii("N")) &&
            Arrays.equals(new double[]{37,30,.5},JniUtils.exifGet3RealValue(p.h,2,true)), "GPS");
    }
    static int slot(ByteBuffer b, int dir, int id) {
        int count = b.getShort(dir) & 0xffff;
        for (int i=0; i<count; ++i) {
            int pos = dir + 2 + 12*i;
            if ((b.getShort(pos) & 0xffff)==id) return pos;
        }
        throw new AssertionError("missing wire tag: " + id);
    }
    static void packedLayout(byte[] jpeg, ByteOrder order, boolean preview) {
        // These outputs all have their new EXIF APP1 immediately after SOI.
        ByteBuffer b = ByteBuffer.wrap(jpeg,12,jpeg.length-12).slice().order(order);
        int root = b.getInt(4), count = b.getShort(root);
        int values = root + 6 + count*12 + (preview ? 30 : 0);
        int exif = b.getInt(slot(b,root,0x8769)+8), gps = b.getInt(slot(b,root,0x8825)+8);
        check(b.getInt(slot(b,root,0x10f)+8)==values && b.getInt(slot(b,root,0x110)+8)==values+7 &&
            exif==values+16, "packed root values (odd offsets preserved)");
        int note = slot(b,exif,0x927c), noteData = b.getInt(note+8);
        check(b.getShort(note+2)==7 && b.getInt(note+4)==24, "MakerNote wire type and count");
        boolean same = true;
        for (int i=0; i<24; ++i) same &= b.get(noteData+i)==91-i;
        check(same, "opaque MakerNote contents");
        int sbyte = slot(b,exif,0xc002);
        check(b.get(sbyte+9)==0x31 && b.get(sbyte+10)==0x52 && b.get(sbyte+11)==0x73,
            "original inline value padding retained");
        int next = b.getInt(root+2+count*12);
        if (preview) {
            check(next==gps+2+2*12+24 && b.getShort(next)==2 &&
                b.getInt(slot(b,next,0x201)+8)==next+26 &&
                b.getInt(slot(b,next,0x202)+8)==jpeg().length, "synthesized IFD1 layout");
        } else {
            check(next==0, "no IFD1 pointer");
        }
    }
    static void richCases(ByteOrder order) throws Exception {
        byte[] main = rich(order, true, "Studio 1");
        byte[] input = jpeg(app1(main), XMP, app1(small(3)));
        try (Photo src = new Photo(input); Photo dst = new Photo(jpeg())) {
            check(src.info(4)==90 && src.info(10)==1 && src.info(11)==1, "first EXIF, XMP, sampling");
            check(src.val(0x112)==null && src.val(0x100)==null, "consumed orientation / low IFD1 tag");
            check(Arrays.equals((byte[])JniUtils.exifGetValue(src.h,0xa431,true),ascii("ID1")),
                  "high-tag IFD1 fallback even on GPS lookup");
            check(Arrays.equals(JniUtils.exifGetThumbnail(src.h),jpeg()), "preview JPEG");
            tags(src, order);
            src.rotate(-90);
            ByteBuffer.wrap(main).order(order).putShort(34+8,(short)8);
            sameExceptPadding(src.bytes(),jpeg(app1(main),XMP,app1(small(3))),12+34+10);
            check(src.rw.getFilePointer()==12+34+12, "in-place update position");
            byte[] sourceFile = src.bytes();
            check(JniUtils.exifSaveTo(src.h,dst.h), "SaveTo between handles");
            check(Arrays.equals(src.bytes(),sourceFile) && src.info(4)==0 &&
                JniUtils.exifGetThumbnail(src.h)==null, "source file vs source handle");
            check(dst.val(0x10f)==null, "destination handle is not reparsed");
            packedLayout(dst.bytes(),order,false);
            dst.reopen();
            tags(dst, order);
            check(dst.info(4)==0 && dst.info(10)==0 && dst.val(0xa431)==null &&
                JniUtils.exifGetThumbnail(dst.h)==null, "SaveTo rebuilt directories only");
        }
        try (Photo p = new Photo(jpeg(app1(rich(order, false, "Studio 1"))))) {
            p.rotate(90);
            check(Arrays.equals(JniUtils.exifGetThumbnail(p.h),jpeg()), "retained preview on handle");
            p.rotate(180);
            check(p.info(4)==180 && Integer.valueOf(6).equals(p.val(0x112)), "append order on rebuild");
            packedLayout(p.bytes(),order,true);
            p.reopen();
            check(p.info(4)==90 && Arrays.equals(JniUtils.exifGetThumbnail(p.h),jpeg()) &&
                p.val(0xa431)==null, "packed preview IFD and first orientation on disk");
            tags(p, order);
        }
    }
    static void previewAndOem() throws Exception {
        byte[] thumb = jpeg();
        Tiff t = new Tiff(II, 44 + thumb.length);
        t.b.putShort(8,(short)0).putInt(10,14).putShort(14,(short)2);
        t.word(16,0x201,4,1,44);
        t.word(28,0x202,4,1,thumb.length);
        t.b.position(44); t.b.put(thumb);
        try (Photo p = new Photo(jpeg(app1(t.b.array())))) {
            check(Arrays.equals(JniUtils.exifGetThumbnail(p.h),thumb), "tight preview readable");
            p.rotate(90); p.reopen();
            check(p.info(4)==90 && JniUtils.exifGetThumbnail(p.h)==null, "tight preview omitted");
        }
        byte[] oem = jpeg(app1(rich(II,true,"GT-I8190N")));
        try (Photo shortTail = new Photo(oem); Photo cameraTail = new Photo(join(oem,new byte[3356]))) {
            check(shortTail.info(11)==0 && cameraTail.info(11)==1, "Samsung EOI/trailer compatibility");
        }
        // Save a smaller source over a larger target: old tail and file size stay put.
        try (Photo src = new Photo(jpeg()); Photo dst = new Photo(jpeg(app1(rich(MM,true,"Studio 1"))))) {
            byte[] before = dst.bytes();
            check(JniUtils.exifSaveTo(src.h,dst.h), "shorter SaveTo");
            byte[] prefix = join(octets(255,216),app1(small(1)));
            System.arraycopy(prefix,0,before,0,prefix.length);
            sameExceptPadding(dst.bytes(),before,32);
        }
    }

    public static void main(String[] args) throws Exception {
        if (args.length!=2) throw new IllegalArgumentException("absolute-library-path existing-temp-directory");
        work = new File(args[1]);
        System.load(args[0]);
        JniUtils.init(work.getPath());
        missingApp1();
        richCases(II);
        richCases(MM);
        previewAndOem();
        System.out.println("EXIF PASS: " + checks + " checks");
    }
}
