package com.alensw.jni;

import java.awt.image.BufferedImage;
import java.awt.image.IndexColorModel;
import java.io.FileDescriptor;
import java.io.RandomAccessFile;
import java.lang.reflect.Field;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.util.Arrays;
import java.util.Random;
import javax.imageio.ImageIO;

/** Linux/JVM probe of the reconstructed library. No Android classes or libjnigraphics needed. */
final class JniUtils {
    static native int init(String directory);
    static native int gifOpenFD(int fd, boolean bitmapOrder);
    static native void gifClose(int image);
    static native int gifGetFrameCount(int image);
    static native int gifGetImageWidth(int image);
    static native int gifGetImageHeight(int image);
    static native int gifGetDuration(int image);
    static native void gifSetBkColor(int image, int color);
    static native int gifAllocBuffer(int bytes);
    static native void gifFreeBuffer(int buffer);
    static native int gifDecodeFrame(int image, int number, int buffer);
    static native boolean gifDrawFrame2(int image, int number, int buffer, int[] pixels, int sample);

    private static void check(boolean ok, String what) {
        if (!ok) throw new AssertionError(what);
    }
    private static int open(Path path, boolean bitmapOrder) throws Exception {
        Field fd = FileDescriptor.class.getDeclaredField("fd");
        fd.setAccessible(true);
        try (RandomAccessFile f = new RandomAccessFile(path.toFile(), "r")) {
            f.seek(7);
            int handle = gifOpenFD(fd.getInt(f.getFD()), bitmapOrder);
            check(handle != 0 && f.getFilePointer() == 7, "open from byte zero, preserve fd position");
            return handle; // the descriptor is closed before any decode or draw
        }
    }
    private static byte[] hex(String s) {
        s = s.replace(" ", "");
        byte[] b = new byte[s.length() / 2];
        for (int i = 0; i < b.length; ++i) b[i] = (byte)Integer.parseInt(s.substring(2*i, 2*i + 2), 16);
        return b;
    }
    private static void animation(Path path) throws Exception {
        Files.write(path, hex("474946383961 0300 0200 810200 102030 dd4008 01a203 0405b6 "
                + "21f9040901000000 2c 000000000200010000 02020c0a00 "
                + "2c 010001000100010000 02025c0100 3b"));
        int buffer = gifAllocBuffer(6);
        check(buffer != 0, "allocate separate index handle");
        try {
            for (boolean bitmapOrder : new boolean[]{false, true}) {
                int image = open(path, bitmapOrder);
                try {
                    check(gifGetImageWidth(image) == 3 && gifGetImageHeight(image) == 2 &&
                          gifGetFrameCount(image) == 2 && gifGetDuration(image) == 200, "index");
                    int r = bitmapOrder ? 0xff0840dd : 0xffdd4008;
                    int g = bitmapOrder ? 0xff03a201 : 0xff01a203;
                    int b = bitmapOrder ? 0xffb60504 : 0xff0405b6;
                    int c = 0x784321ab;
                    int[] canvas = new int[6];
                    check(gifDecodeFrame(image, 0, buffer) == 100 &&
                          gifDrawFrame2(image, 0, buffer, canvas, 1) &&
                          Arrays.equals(canvas, new int[]{r,g,g,g,g,g}), "frame 0, transparency");
                    gifSetBkColor(image, c);
                    check(gifDecodeFrame(image, 1, buffer) == 100 &&
                          gifDrawFrame2(image, 1, buffer, canvas, 1) &&
                          Arrays.equals(canvas, new int[]{c,c,g,g,b,g}), "frame 1, disposal");
                    check(!gifDrawFrame2(image, 1, buffer, new int[5], 1), "short array");
                } finally {
                    gifClose(image);
                }
                check(gifGetFrameCount(image) == 0, "released image handle");
            }
        } finally {
            gifFreeBuffer(buffer);
        }
    }
    private static BufferedImage writeImageIO(Path path) throws Exception {
        final int w = 195, h = 103;
        byte[] r = new byte[256], g = new byte[256], b = new byte[256];
        for (int i = 0; i < 256; ++i) {
            r[i] = (byte)i; g[i] = (byte)(29*i + 7); b[i] = (byte)(i ^ 0x95);
        }
        BufferedImage source = new BufferedImage(w, h, BufferedImage.TYPE_BYTE_INDEXED,
                new IndexColorModel(8, 256, r, g, b));
        Random random = new Random(156);
        for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x)
            source.getRaster().setSample(x, y, 0,
                    (x/9 + y/5) % 3 == 0 ? (3*y + x) % 23 : random.nextInt(256));
        check(ImageIO.write(source, "GIF", path.toFile()), "JDK GIF encoder");
        return source;
    }
    private static void imageIO(Path path) throws Exception {
        BufferedImage source = writeImageIO(path);
        int w = source.getWidth(), h = source.getHeight();
        int image = open(path, false), buffer = gifAllocBuffer(w * h);
        try {
            check(buffer != 0 && gifGetImageWidth(image) == w && gifGetImageHeight(image) == h &&
                  gifDecodeFrame(image, 0, buffer) == 100, "decode JDK-compressed GIF");
            for (int scale : new int[]{1, 2, 4, 8}) {
                int width = w / scale, height = h / scale, n = width * height;
                int[] canvas = new int[n + 1];
                canvas[n] = 0x543210;
                check(gifDrawFrame2(image, 0, buffer, canvas, scale), "JNI draw");
                for (int y = 0; y < height; ++y) for (int x = 0; x < width; ++x)
                    check(canvas[y*width + x] == source.getRGB((x+1)*scale-1, (y+1)*scale-1),
                          "ImageIO source pixel at scale " + scale);
                check(canvas[n] == 0x543210, "untouched array tail");
            }
        } finally {
            gifFreeBuffer(buffer);
            gifClose(image);
        }
    }
    public static void main(String[] args) throws Exception {
        // The same independent reference is usable by the portable C++ test.
        if (args.length == 3 && args[0].equals("--fixture")) {
            BufferedImage src = writeImageIO(Paths.get(args[1]));
            byte[] rgb = new byte[3 * src.getWidth() * src.getHeight()];
            int n = 0;
            for (int y = 0; y < src.getHeight(); ++y) for (int x = 0; x < src.getWidth(); ++x) {
                int c = src.getRGB(x, y);
                rgb[n++] = (byte)(c >> 16); rgb[n++] = (byte)(c >> 8); rgb[n++] = (byte)c;
            }
            Files.write(Paths.get(args[2]), rgb);
            return;
        }
        System.load(args[0]);
        init(System.getProperty("java.io.tmpdir"));
        Path path = Files.createTempFile("qpic-gif-", ".gif");
        try {
            animation(path);
            imageIO(path);
        } finally {
            Files.delete(path);
        }
        System.out.println("GIF JNI: fd, handles, animation and ImageIO pixels passed");
    }
}
