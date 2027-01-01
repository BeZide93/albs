package io.github.gminustwo.albw;

import android.content.ContentResolver;
import android.database.Cursor;
import android.net.Uri;
import android.provider.DocumentsContract;
import android.provider.OpenableColumns;

import java.io.BufferedInputStream;
import java.io.File;
import java.io.FileOutputStream;
import java.io.FilterInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.util.ArrayList;
import java.util.List;
import java.util.Locale;
import java.util.zip.ZipEntry;
import java.util.zip.ZipInputStream;

/**
 * Texture packs and game mods the player chooses with the system's file picker, a folder or a .zip, copied into their
 * folder in the user folder (#58). A folder another app copied there (a file manager) can belong to that app: Android then
 * shows this one an empty folder, or none of its files. What the app copies in itself is its own. Each returns {the folder
 * made, ""} or {"", why not}.
 */
final class Packs {
    private static final int MAX_DEPTH = 24;

    private Packs() {}

    private static final class Item {
        final String id, path;
        final long size;

        Item(String id, String path, long size) {
            this.id = id;
            this.path = path;
            this.size = size;
        }
    }

    /** The folder chosen (a tree), with everything in it, as root/its name; textures: it must have a pack's */
    static String[] folder(ContentResolver resolver, Uri tree, File root, boolean textures, Imports.Progress progress) {
        final File part = new File(root, ".importing");
        try {
            final String top = DocumentsContract.getTreeDocumentId(tree);
            final List<Item> items = new ArrayList<>();
            list(resolver, tree, top, "", 0, items);
            long total = 0;
            boolean found = !textures;
            for (Item item : items) {
                total += Math.max(item.size, 0);
                found |= isTexture(item.path);
            }
            if (items.isEmpty()) return failed(part, "That folder has no files.");
            if (!found) return failed(part, noTextures("folder"));
            final String why = begin(part, root, total);
            if (!why.isEmpty()) return failed(part, why);
            final byte[] buf = new byte[1 << 20];
            long done = 0, told = 0;
            for (Item item : items) {
                final File to = inside(part, item.path);
                try (InputStream in = resolver.openInputStream(DocumentsContract.buildDocumentUriUsingTree(tree, item.id))) {
                    if (in == null) throw new IOException(item.path + " could not be opened");
                    done += write(in, to, buf);
                }
                if (done - told >= (4L << 20)) {
                    told = done;
                    progress.at(done, total);
                }
            }
            return finish(part, root, nameOf(resolver, DocumentsContract.buildDocumentUriUsingTree(tree, top)));
        } catch (IOException | RuntimeException e) {
            return failed(part, "The folder could not be copied: " + e.getMessage());
        }
    }

    /** The .zip chosen, unpacked as root/its name */
    static String[] zip(ContentResolver resolver, Uri uri, File root, boolean textures, Imports.Progress progress) {
        final File part = new File(root, ".importing");
        final String name = nameOf(resolver, uri);
        final String lower = name.toLowerCase(Locale.ROOT);
        if (lower.endsWith(".7z") || lower.endsWith(".rar")) {
            return failed(part, "Only a .zip can be unpacked here: unpack that file with another app, then add its folder.");
        }
        try {
            final long size = sizeOf(resolver, uri);
            final String why = begin(part, root, Math.max(size, 0));
            if (!why.isEmpty()) return failed(part, why);
            final byte[] buf = new byte[1 << 20];
            boolean found = !textures;
            int files = 0;
            try (InputStream opened = resolver.openInputStream(uri)) {
                if (opened == null) throw new IOException("it could not be opened");
                final Counted counted = new Counted(opened);
                final ZipInputStream zip = new ZipInputStream(new BufferedInputStream(counted, 1 << 16));
                long told = 0;
                for (ZipEntry entry; (entry = zip.getNextEntry()) != null; ) {
                    final String path = entry.getName().replace('\\', '/');
                    if (entry.isDirectory() || path.endsWith("/") || skipped(path)) continue;
                    write(zip, inside(part, path), buf);
                    found |= isTexture(path);
                    ++files;
                    if (counted.count - told >= (4L << 20)) {
                        told = counted.count;
                        progress.at(counted.count, size);
                    }
                }
            }
            if (files == 0) return failed(part, "That file is not a .zip, or it is empty.");
            if (!found) return failed(part, noTextures(".zip"));
            return finish(part, root, lower.endsWith(".zip") ? name.substring(0, name.length() - 4) : name);
        } catch (IOException | RuntimeException e) {
            return failed(part, "The .zip could not be unpacked: " + e.getMessage());
        }
    }

    private static String noTextures(String what) {
        return "That " + what + " has no textures for the game: a pack's are .png files named tex1_..., in it or in its folders.";
    }

    private static boolean isTexture(String path) {
        final String name = path.substring(path.lastIndexOf('/') + 1).toLowerCase(Locale.ROOT);
        return name.startsWith("tex1_") && name.endsWith(".png");
    }

    /** What a computer adds to a .zip of its own */
    private static boolean skipped(String path) {
        return path.startsWith("__MACOSX/") || path.endsWith("/.DS_Store") || path.equals(".DS_Store");
    }

    private static void list(ContentResolver resolver, Uri tree, String parent, String prefix, int depth, List<Item> items) {
        if (depth > MAX_DEPTH) return;
        final List<Item> folders = new ArrayList<>();
        try (Cursor c = resolver.query(DocumentsContract.buildChildDocumentsUriUsingTree(tree, parent),
                                       new String[] {DocumentsContract.Document.COLUMN_DOCUMENT_ID,
                                                     DocumentsContract.Document.COLUMN_DISPLAY_NAME,
                                                     DocumentsContract.Document.COLUMN_SIZE,
                                                     DocumentsContract.Document.COLUMN_MIME_TYPE}, null, null, null)) {
            while (c != null && c.moveToNext()) {
                final String path = prefix + c.getString(1);
                final Item item = new Item(c.getString(0), path, c.isNull(2) ? 0 : c.getLong(2));
                if (DocumentsContract.Document.MIME_TYPE_DIR.equals(c.getString(3))) folders.add(item);
                else if (!skipped(path)) items.add(item);
            }
        }
        for (Item folder : folders) list(resolver, tree, folder.id, folder.path + "/", depth + 1, items);
    }

    /** `path` under `folder`, never outside it, its folder made */
    private static File inside(File folder, String path) throws IOException {
        final File to = new File(folder, path);
        if (!to.getCanonicalPath().startsWith(folder.getCanonicalPath() + File.separator)) throw new IOException("a file outside the folder: " + path);
        final File parent = to.getParentFile();
        if (parent != null && !parent.isDirectory() && !parent.mkdirs()) throw new IOException("could not make the folder of " + path);
        return to;
    }

    private static long write(InputStream in, File to, byte[] buf) throws IOException {
        long done = 0;
        try (OutputStream out = new FileOutputStream(to)) {
            for (int n; (n = in.read(buf)) > 0; done += n) out.write(buf, 0, n);
        }
        return done;
    }

    private static String begin(File part, File root, long total) {
        deleteTree(part);
        if (!part.mkdirs()) return "Could not make a folder in " + root + ".";
        if (root.getUsableSpace() < total + (64L << 20)) {
            return "Not enough free space: it needs " + (total >> 20) + " MB, and " + (root.getUsableSpace() >> 20) + " MB are free.";
        }
        return "";
    }

    /** What was copied, put in place under its name; one already there with that name makes room, or keeps it when it can't be removed */
    private static String[] finish(File part, File root, String wanted) {
        File from = part;   // (a .zip whose one folder holds everything: that folder is the pack)
        final File[] top = part.listFiles();
        if (top != null && top.length == 1 && top[0].isDirectory() && !isModFolder(top[0].getName())) from = top[0];
        String name = wanted.replace('/', '_').replace('\\', '_').replace(':', '_').trim();
        while (name.startsWith(".")) name = name.substring(1);
        if (name.isEmpty()) name = "pack";
        File old = new File(root, ".replaced");
        for (int n = 2; n < 100; ++n) {
            deleteTree(old);
            if (!old.exists()) break;   // (one of another app's can be moved aside, not always deleted)
            old = new File(root, ".replaced " + n);
        }
        for (int n = 1; n < 100; ++n) {
            final File to = new File(root, n == 1 ? name : name + " " + n);
            if (to.exists() && !to.renameTo(old)) continue;   // (another app's: Android doesn't let this one move it)
            if (from.renameTo(to)) {
                deleteTree(old);
                deleteTree(part);
                return new String[] {to.getPath(), ""};
            }
            if (old.exists()) old.renameTo(to);
            break;
        }
        return failed(part, "Could not put it in place in " + root + ".");
    }

    private static boolean isModFolder(String name) {
        final String lower = name.toLowerCase(Locale.ROOT);
        return lower.equals("romfs") || lower.equals("exefs") || lower.equals("romfs_ext");
    }

    private static String nameOf(ContentResolver resolver, Uri uri) {
        try (Cursor c = resolver.query(uri, new String[] {OpenableColumns.DISPLAY_NAME}, null, null, null)) {
            if (c != null && c.moveToFirst() && !c.isNull(0)) return c.getString(0);
        } catch (RuntimeException e) {
            System.err.println("albw: the chosen one's name: " + e);
        }
        return "pack";
    }

    private static long sizeOf(ContentResolver resolver, Uri uri) {
        try (Cursor c = resolver.query(uri, new String[] {OpenableColumns.SIZE}, null, null, null)) {
            if (c != null && c.moveToFirst() && !c.isNull(0)) return c.getLong(0);
        } catch (RuntimeException e) {
            System.err.println("albw: the chosen file's size: " + e);
        }
        return -1;
    }

    private static String[] failed(File part, String why) {
        deleteTree(part);
        return new String[] {"", why};
    }

    private static void deleteTree(File file) {
        final File[] files = file.listFiles();
        if (files != null) for (File f : files) deleteTree(f);
        file.delete();
    }

    /** How many bytes of the .zip were read, for the progress */
    private static final class Counted extends FilterInputStream {
        long count;

        Counted(InputStream in) {
            super(in);
        }

        @Override
        public int read() throws IOException {
            final int b = super.read();
            if (b >= 0) ++count;
            return b;
        }

        @Override
        public int read(byte[] b, int off, int len) throws IOException {
            final int n = super.read(b, off, len);
            if (n > 0) count += n;
            return n;
        }
    }
}
