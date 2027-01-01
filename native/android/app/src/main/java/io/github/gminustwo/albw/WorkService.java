package io.github.gminustwo.albw;

import android.app.Notification;
import android.app.NotificationChannel;
import android.app.NotificationManager;
import android.app.PendingIntent;
import android.app.Service;
import android.content.Context;
import android.content.Intent;
import android.content.pm.ServiceInfo;
import android.os.IBinder;
import android.os.PowerManager;

/**
 * While the native code is built on the phone (launcher.cpp, Build): Android then leaves the app and the build tools it
 * started alone when the player is in another app or the screen is off, and shows how far the build is.
 */
public class WorkService extends Service {
    private static final String CHANNEL = "build", EXTRA_TEXT = "text", EXTRA_PERCENT = "percent";
    private static final long MOST = 45 * 60 * 1000;   // ms that the processor is kept awake for
    private static boolean running, up;   // wanted; started (one is never stopped before it is: Android ends the app for that)
    private static String last;     // shown now, and how far
    private static int lastPercent;
    private PowerManager.WakeLock awake;

    /** How far it is ({@code percent} -1: not known); text null: over. */
    static synchronized void show(Context context, String text, int percent) {
        last = text;
        lastPercent = percent;
        if (text == null) {
            running = false;
            if (up) context.stopService(new Intent(context, WorkService.class));
        } else if (running) {
            context.getSystemService(NotificationManager.class).notify(1, notification(context, text, percent));
        } else {
            running = true;
            context.startForegroundService(new Intent(context, WorkService.class).putExtra(EXTRA_TEXT, text).putExtra(EXTRA_PERCENT, percent));
        }
    }

    /** The player allowed notifications just now: Android didn't show the ones before that. */
    static synchronized void again(Context context) {
        if (running && last != null) context.getSystemService(NotificationManager.class).notify(1, notification(context, last, lastPercent));
    }

    private static Notification notification(Context context, String text, int percent) {
        final Intent open = new Intent(context, AlbwActivity.class).setAction(Intent.ACTION_MAIN).addCategory(Intent.CATEGORY_LAUNCHER)
            .addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
        return new Notification.Builder(context, CHANNEL).setSmallIcon(android.R.drawable.stat_sys_download)
            .setContentTitle(context.getString(R.string.build_title)).setContentText(text).setProgress(100, Math.max(percent, 0), percent < 0)
            .setOnlyAlertOnce(true).setOngoing(true).setContentIntent(PendingIntent.getActivity(context, 0, open, PendingIntent.FLAG_IMMUTABLE)).build();
    }

    @Override
    public int onStartCommand(Intent intent, int flags, int id) {
        getSystemService(NotificationManager.class).createNotificationChannel(
            new NotificationChannel(CHANNEL, getString(R.string.build_channel), NotificationManager.IMPORTANCE_LOW));
        final String text = intent != null ? intent.getStringExtra(EXTRA_TEXT) : null;
        startForeground(1, notification(this, text != null ? text : "", intent != null ? intent.getIntExtra(EXTRA_PERCENT, -1) : -1),
            ServiceInfo.FOREGROUND_SERVICE_TYPE_DATA_SYNC);
        if (awake == null) {
            awake = getSystemService(PowerManager.class).newWakeLock(PowerManager.PARTIAL_WAKE_LOCK, "alinkbetweenscreens:build");
            awake.acquire(MOST);
        }
        synchronized (WorkService.class) {
            up = true;
            if (!running) stopSelf();   // over already
        }
        return START_NOT_STICKY;
    }

    @Override
    public void onDestroy() {
        synchronized (WorkService.class) {
            up = false;
        }
        if (awake != null && awake.isHeld()) awake.release();
        super.onDestroy();
    }

    /** (Android 15: it has been long enough) */
    @Override
    public void onTimeout(int id, int type) {
        stopSelf();
    }

    @Override
    public IBinder onBind(Intent intent) {
        return null;
    }
}
