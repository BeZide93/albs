package io.github.gminustwo.albw;

import android.content.ContentResolver;
import android.net.Uri;
import java.io.*;
import java.nio.file.Files;
import java.nio.file.StandardCopyOption;
import java.security.MessageDigest;
import java.security.NoSuchAlgorithmException;

final class AndroidRecompiler {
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
