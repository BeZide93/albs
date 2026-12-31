package io.github.gminustwo.albw;

import android.content.Context;
import android.content.ContentResolver;
import android.net.Uri;
import java.io.*;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.StandardCopyOption;
import java.security.MessageDigest;
import java.security.NoSuchAlgorithmException;
import java.util.zip.ZipEntry;
import java.util.zip.ZipInputStream;

final class AndroidRecompiler {
    private static void copy(InputStream in, OutputStream out) throws IOException {
        byte[] buf = new byte[65536];
        for (int n; (n = in.read(buf)) != -1;) out.write(buf, 0, n);
    }

    // Only asset entries from this signed APK are installed. Publish a complete kit in one rename.
    static File unpack(Context context) throws IOException {
        File root = new File(context.getCodeCacheDir(), "albs-recompiler");
        Files.createDirectories(root.toPath());
        String id;
        try (InputStream stream = context.getAssets().open("recompiler.id")) {
            ByteArrayOutputStream bytes = new ByteArrayOutputStream();
            copy(stream, bytes);
            id = bytes.toString(StandardCharsets.US_ASCII.name());
        }
        if (!id.matches("[0-9a-f]{64}")) throw new IOException("Invalid compiler kit ID");
        File kit = new File(root, id);
        if (kit.isDirectory()) return kit;
        File[] old = root.listFiles();
        if (old != null) for (File file : old) remove(file);
        File stage = Files.createTempDirectory(root.toPath(), "install-").toFile();
        try (ZipInputStream zip = new ZipInputStream(new BufferedInputStream(context.getAssets().open("recompiler.zip")))) {
            for (ZipEntry entry; (entry = zip.getNextEntry()) != null;) {
                File dest = new File(stage, entry.getName());
                if (!dest.getCanonicalPath().startsWith(stage.getCanonicalPath() + File.separator))
                    throw new IOException("Invalid compiler asset path");
                Files.createDirectories(dest.getParentFile().toPath());
                try (OutputStream out = new BufferedOutputStream(new FileOutputStream(dest))) {
                    copy(zip, out);
                }
            }
            Files.move(stage.toPath(), kit.toPath(), StandardCopyOption.ATOMIC_MOVE);
        } finally {
            if (stage.exists()) remove(stage);
        }
        return kit;
    }

    private static void remove(File file) throws IOException {
        File[] children = file.listFiles();
        if (children != null) for (File child : children) remove(child);
        Files.delete(file.toPath());
    }

    // The existing reader recognizes raw and compressed images by their contents.
    // Content-addressed names also allow switching regions without overwriting an earlier dump.
    static native String validateGame(String path);

    static File importGame(ContentResolver resolver, Uri uri, File folder, long size, Imports.Progress progress) throws IOException {
        Files.createDirectories(folder.toPath());
        File tmp = File.createTempFile("import-", ".part", folder);
        try {
            MessageDigest hash = MessageDigest.getInstance("SHA-256");
            try (InputStream src = resolver.openInputStream(uri);
                 OutputStream out = new FileOutputStream(tmp)) {
                if (src == null) throw new IOException("The document could not be opened");
                byte[] buf = new byte[1 << 20];
                long done = 0, told = 0;
                for (int n; (n = src.read(buf)) != -1;) {
                    out.write(buf, 0, n);
                    hash.update(buf, 0, n);
                    done += n;
                    if (done - told >= (8L << 20)) {
                        progress.at(done, size);
                        told = done;
                    }
                }
                progress.at(done, size);
            }
            String error = validateGame(tmp.getAbsolutePath());
            if (error == null || !error.isEmpty()) throw new IOException(error);
            StringBuilder name = new StringBuilder();
            for (byte b : hash.digest()) name.append(String.format(java.util.Locale.ROOT, "%02x", b));
            File game = new File(folder, name + ".cci");
            if (!game.exists()) Files.move(tmp.toPath(), game.toPath(), StandardCopyOption.ATOMIC_MOVE);
            return game;
        } catch (NoSuchAlgorithmException e) {
            throw new AssertionError(e);
        } finally {
            Files.deleteIfExists(tmp.toPath());
        }
    }
}
