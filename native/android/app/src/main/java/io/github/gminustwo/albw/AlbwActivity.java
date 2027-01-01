package io.github.gminustwo.albw;

import android.Manifest;
import android.app.ActivityManager;
import android.content.ActivityNotFoundException;
import android.content.Intent;
import android.content.pm.PackageManager;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.os.PowerManager;
import android.view.WindowManager;

import java.io.File;

import org.libsdl.app.SDLActivity;

/**
 * alinkbetweenscreens's app: SDL's activity around the program (libmain.so, native/CMakeLists.txt). Its process runs the
 * launcher (no arguments) or the game (the launcher's Play passes the game's arguments), as the PC's launcher and game
 * are processes of their own; {@link #relaunch} starts the app again with other arguments (native/runtime/android.c).
 */
public class AlbwActivity extends SDLActivity {
    static final String EXTRA_ARGS = "io.github.gminustwo.albw.ARGS";
    static final int PICK_GPU_DRIVER = 1;
    static final int PICK_IMPORT = 10;   // and what: pickImport's
    private BottomDisplay bottom;   // the 3DS's bottom screen on a second display (BottomDisplay)
    private File importFolder;      // where the file chosen with pickImport goes

    @Override
    protected String[] getLibraries() {
        return new String[] {"SDL2", "main"};
    }

    @Override
    protected String[] getArguments() {
        final Intent intent = getIntent();
        final String[] args = intent != null ? intent.getStringArrayExtra(EXTRA_ARGS) : null;
        return args != null ? args : new String[0];
    }

    @Override
    protected void onCreate(Bundle state) {
        super.onCreate(state);
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        bottom = new BottomDisplay(this);
    }

    @Override
    protected void onPause() {
        bottom.onPause();   // first: the game's thread still runs to let go of the bottom screen's surface
        super.onPause();
    }

    @Override
    protected void onResume() {
        super.onResume();
        bottom.onResume();
    }

    /** From the game (video.c, through android.c): the bottom screen on a second display, or not. */
    public void bottomDisplay(boolean on) {
        bottom.want(on);
    }

    /** From the settings (overlay_host.cpp, through android.c): whether there is a display for the bottom screen. */
    public boolean hasBottomDisplay() {
        return bottom.available();
    }

    /**
     * From the launcher (launcher.cpp, its GPU driver section): the system's file picker for a GPU driver package, a .zip
     * as emulators take them. {@link #onActivityResult} unpacks the one chosen ({@link GpuDrivers}).
     */
    public void pickGpuDriver() {
        runOnUiThread(() -> {
            final Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT);
            intent.addCategory(Intent.CATEGORY_OPENABLE);
            intent.setType("*/*");
            intent.putExtra(Intent.EXTRA_MIME_TYPES, new String[] {
                "application/zip", "application/x-zip-compressed", "application/x-zip", "application/octet-stream"});
            try {
                startActivityForResult(intent, PICK_GPU_DRIVER);
            } catch (ActivityNotFoundException e) {
                gpuDriverInstalled("", "This device has no file picker to choose the driver package with.");
            }
        });
    }

    /**
     * From the launcher (launcher.cpp, #27): the system's file picker for the game file (what 0: Browse...) or for the
     * native code's recomp-android folder from a PC (what 1), copied into `folder` ({@link Imports}); a texture pack's
     * folder (2) or .zip (3), a game mod's folder (4) or .zip (5), copied to a folder in it ({@link Packs}, #58). The
     * launcher hears how far it got ({@link #importProgress}) and where it went ({@link #imported}).
     */
    public void pickImport(int what, String folder) {
        runOnUiThread(() -> {
            importFolder = new File(folder);
            final Intent intent;
            if (what == 0 || what == 3 || what == 5) {
                intent = new Intent(Intent.ACTION_OPEN_DOCUMENT);
                intent.addCategory(Intent.CATEGORY_OPENABLE);
                intent.setType("*/*");
            } else {
                intent = new Intent(Intent.ACTION_OPEN_DOCUMENT_TREE);
            }
            try {
                startActivityForResult(intent, PICK_IMPORT + what);
            } catch (ActivityNotFoundException e) {
                imported(what, "", "This device has no file picker to choose it with.");
            }
        });
    }

    @Override
    protected void onActivityResult(int request, int result, Intent data) {
        if (request >= PICK_IMPORT && request <= PICK_IMPORT + 5) {
            final int what = request - PICK_IMPORT;
            final Uri uri = result == RESULT_OK && data != null ? data.getData() : null;
            final File folder = importFolder;
            if (uri == null || folder == null) {
                imported(what, "", "");   // the picker closed without a choice
                return;
            }
            new Thread(() -> {
                final Imports.Progress progress = (done, total) -> importProgress(what, done, total);
                final String[] got = what == 0 ? Imports.game(getContentResolver(), uri, folder, progress)
                    : what == 1 ? Imports.nativeCode(getContentResolver(), uri, folder, progress)
                    : what == 2 || what == 4 ? Packs.folder(getContentResolver(), uri, folder, what == 2, progress)
                                             : Packs.zip(getContentResolver(), uri, folder, what == 3, progress);
                imported(what, got[0], got[1]);
            }, "albw-import").start();
            return;
        }
        if (request != PICK_GPU_DRIVER) {
            super.onActivityResult(request, result, data);
            return;
        }
        final Uri uri = result == RESULT_OK && data != null ? data.getData() : null;
        if (uri == null) {
            gpuDriverInstalled("", "");   // the picker closed without a file
            return;
        }
        final File root = new File(getFilesDir(), "gpu_drivers");   // (android.c albw_android_gpu_drivers)
        new Thread(() -> {
            final String[] installed = GpuDrivers.install(getContentResolver(), uri, root);
            gpuDriverInstalled(installed[0], installed[1]);
        }, "albw-gpu-driver").start();
    }

    /** The launcher's (launcher.cpp): the driver's folder name once installed, else "" and why ("": nothing chosen). */
    static native void gpuDriverInstalled(String id, String note);

    /** The launcher's (launcher.cpp): a copy from {@link #pickImport} under way, its bytes so far and in all (-1 unknown). */
    static native void importProgress(int what, long done, long total);

    /** The launcher's (launcher.cpp): the copy's path once done, else "" and why ("": nothing chosen). */
    static native void imported(int what, String path, String note);

    /** From the program: the app again, in a new process, with these arguments; this process ends after it. */
    public void relaunch(String[] args) {
        final Intent intent = new Intent(this, RelaunchActivity.class);
        intent.putExtra(EXTRA_ARGS, args);
        intent.putExtra(RelaunchActivity.EXTRA_PID, android.os.Process.myPid());
        intent.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
        startActivity(intent);
    }

    /** Sampled by the launcher before and during the ARM64 build. */
    public int compileJobs() {
        ActivityManager manager = getSystemService(ActivityManager.class);
        PowerManager power = getSystemService(PowerManager.class);
        if (manager == null || power == null || manager.isLowRamDevice()) return 1;
        ActivityManager.MemoryInfo memory = new ActivityManager.MemoryInfo();
        manager.getMemoryInfo(memory);
        if (memory.lowMemory || power.getCurrentThermalStatus() >= PowerManager.THERMAL_STATUS_MODERATE) return 1;

        // Reserve at least 1 GiB for Android and budget 512 MiB per compiler.
        long available = memory.availMem - Math.max(1L << 30, memory.threshold);
        long byMemory = available / (512L << 20);
        int byCpu = Runtime.getRuntime().availableProcessors() / 2;
        return (int)Math.max(1, Math.min(4, Math.min(byCpu, byMemory)));
    }

    private static final int ASK_NOTIFY = 4;
    private static boolean askedToNotify;

    /** From the launcher's build of the native code (its thread): how far it is, or text null: it is over ({@link WorkService}). */
    public void work(String text, int percent) {
        // Android 13 shows no notification without the player's word: asked once, as the build begins (it goes on either way)
        if (text != null && !askedToNotify && Build.VERSION.SDK_INT >= 33) {
            askedToNotify = true;
            runOnUiThread(() -> {
                if (checkSelfPermission(Manifest.permission.POST_NOTIFICATIONS) != PackageManager.PERMISSION_GRANTED)
                    requestPermissions(new String[] {Manifest.permission.POST_NOTIFICATIONS}, ASK_NOTIFY);
            });
        }
        try {
            WorkService.show(getApplicationContext(), text, percent);
        } catch (RuntimeException e) {
            System.err.println("albw: no service for the build: " + e);   // (begun while the app is not in front: it goes on without)
        }
    }

    @Override
    public void onRequestPermissionsResult(int request, String[] permissions, int[] results) {
        super.onRequestPermissionsResult(request, permissions, results);
        if (request == ASK_NOTIFY) WorkService.again(getApplicationContext());
    }

    /** From the launcher: a page in the system's browser (the Discord invite, GitHub's sign-in page, an issue). */
    public void openUrl(String url) {
        try {
            final Intent intent = new Intent(Intent.ACTION_VIEW, Uri.parse(url));
            intent.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
            startActivity(intent);
        } catch (ActivityNotFoundException e) {
            System.err.println("albw: no app opens " + url);
        }
    }

    /**
     * From the launcher's bug reports (launcher.cpp, on its worker thread): an HTTPS request with these headers (one a
     * line, "Name: value") and the body in the file bodyPath ("": none); the answer's body written to outPath, error
     * statuses' too. The status, or -1 when there was no answer.
     */
    public int httpRequest(String method, String url, String headers, String bodyPath, String outPath) {
        java.net.HttpURLConnection connection = null;
        try {
            connection = (java.net.HttpURLConnection) new java.net.URL(url).openConnection();
            connection.setRequestMethod(method);
            connection.setConnectTimeout(20000);
            connection.setReadTimeout(120000);
            for (String line : headers.split("\n")) {
                final int colon = line.indexOf(':');
                if (colon > 0) connection.setRequestProperty(line.substring(0, colon).trim(), line.substring(colon + 1).trim());
            }
            if (!bodyPath.isEmpty()) {
                final File body = new File(bodyPath);
                connection.setDoOutput(true);
                connection.setFixedLengthStreamingMode(body.length());
                try (java.io.InputStream in = new java.io.FileInputStream(body);
                     java.io.OutputStream out = connection.getOutputStream()) {
                    final byte[] buf = new byte[65536];
                    for (int n; (n = in.read(buf)) > 0;) out.write(buf, 0, n);
                }
            }
            final int status = connection.getResponseCode();
            final java.io.InputStream answer = status >= 400 ? connection.getErrorStream() : connection.getInputStream();
            try (java.io.OutputStream out = new java.io.FileOutputStream(outPath)) {
                if (answer != null) {
                    final byte[] buf = new byte[65536];
                    for (int n; (n = answer.read(buf)) > 0;) out.write(buf, 0, n);
                    answer.close();
                }
            }
            return status;
        } catch (java.io.IOException | RuntimeException e) {
            System.err.println("albw: " + method + " " + url + ": " + e);
            return -1;
        } finally {
            if (connection != null) connection.disconnect();
        }
    }
}
