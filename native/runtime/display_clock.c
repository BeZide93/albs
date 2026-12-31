/* The vblanks of the display the game's window is on (Windows, #48).
 *
 * main.c's VBlank follows the display's, so that a 60 Hz display shows every frame of the game once: it steps 60 times a
 * second of the display's, not the 3DS's 59.83 nor the PC clock's 60 (the sound has a clock of its own and stays as it is).
 * The time of the display's vblanks comes from DWM; with several displays that is the vblank DWM composes at, another
 * display's for a window on the second one. Two "60 Hz" displays differ by a few hundredths of a hertz, and a frame was then
 * shown twice or not at all every half minute or so. This asks the kernel's display driver interface to wait for the vblanks of
 * the window's own display, on a thread of its own, and fits their period and time to the last two seconds of them (a thread
 * wakes a little after a vblank, never before). */
#ifdef _WIN32
#include <windows.h>
#include <math.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

double video_display_hz(void);
void *video_window_handle(void);

/* (d3dkmthk.h's, which not every toolchain has) */
typedef struct { WCHAR name[32]; UINT adapter; LUID luid; UINT source; } OpenByName;
typedef struct { UINT adapter, device, source; } WaitVblank;
typedef LONG (WINAPI *OpenFn)(OpenByName *);
typedef LONG (WINAPI *WaitFn)(const WaitVblank *);
typedef LONG (WINAPI *CloseFn)(const UINT *);
static OpenFn open_fn; static WaitFn wait_fn; static CloseFn close_fn;

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static double out_period, out_vblank, out_at;   /* under lock; out_at: when they were last set */
static HWND window; static double window_hz;    /* under lock: the game's window and SDL's rate for its display (display_clock) */

static double now_s(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (double)t.tv_sec + t.tv_nsec * 1e-9; }

#define SAMPLES 128
static double at[SAMPLES]; static double number[SAMPLES]; static int count, head;
static void note(double t) {
    static double last, last_number, period;
    if (!count) {
        pthread_mutex_lock(&lock); const double hz = window_hz; pthread_mutex_unlock(&lock);
        period = 1.0 / (hz > 20 ? hz : 60.0); last_number = 0;
    } else {
        const double dt = t - last, k = floor(dt / period + .5);
        if (k < 1) return;
        if (k > 30 || fabs(dt - k * period) > period * .35) { count = head = 0; note(t); return; }   /* (another mode, a stall) */
        last_number += k;
    }
    last = t;
    at[head] = t; number[head] = last_number; head = (head + 1) % SAMPLES; if (count < SAMPLES) count++;
    if (count < 40) return;
    double mt = 0, mn = 0, tn = 0, nn = 0, early = 1e9;
    for (int i = 0; i < count; i++) mt += at[i] - t, mn += number[i];
    mt /= count; mn /= count;
    for (int i = 0; i < count; i++) tn += (at[i] - t - mt) * (number[i] - mn), nn += (number[i] - mn) * (number[i] - mn);
    const double slope = tn / nn;
    if (!(slope > 1.0 / 1000 && slope < 1.0 / 20)) { count = head = 0; return; }
    period = slope;
    for (int i = 0; i < count; i++) { const double e = at[i] - t - slope * (number[i] - last_number); if (e < early) early = e; }
    pthread_mutex_lock(&lock);
    out_period = slope; out_vblank = t + early; out_at = t;
    pthread_mutex_unlock(&lock);
}

static void *waits(void *arg) {
    (void)arg;
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
    OpenByName o; memset(&o, 0, sizeof o);
    WCHAR name[32] = L"";
    for (unsigned n = 0;; n++) {
        if (n % 32 == 0) {   /* the window's display */
            MONITORINFOEXW mi; memset(&mi, 0, sizeof mi); mi.cbSize = sizeof mi;
            pthread_mutex_lock(&lock); const HWND w = window; pthread_mutex_unlock(&lock);
            if (w && GetMonitorInfoW(MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST), (MONITORINFO *)&mi) && wcscmp(mi.szDevice, name)) {
                if (o.adapter) close_fn(&o.adapter);
                memset(&o, 0, sizeof o); wcsncpy(o.name, mi.szDevice, 31); wcsncpy(name, mi.szDevice, 31);
                if (open_fn(&o)) o.adapter = 0;
                count = head = 0;
            }
        }
        const WaitVblank v = { o.adapter, 0, o.source };
        if (!o.adapter || wait_fn(&v)) { Sleep(100); count = head = 0; continue; }   /* (asleep, or none) */
        note(now_s());
    }
    return NULL;
}

/* The period and a vblank's time of the window's display, once they are known; 0 until then. Starts the thread. */
int display_clock(double *period, double *vblank) {
    static int state;   /* 1 running, -1 not here */
    const HWND w = (HWND)video_window_handle(); const double hz = video_display_hz();
    pthread_mutex_lock(&lock); window = w; window_hz = hz; pthread_mutex_unlock(&lock);
    if (!state) {
        const HMODULE g = GetModuleHandleW(L"gdi32.dll");
        open_fn = g ? (OpenFn)(void *)GetProcAddress(g, "D3DKMTOpenAdapterFromGdiDisplayName") : NULL;
        wait_fn = g ? (WaitFn)(void *)GetProcAddress(g, "D3DKMTWaitForVerticalBlankEvent") : NULL;
        close_fn = g ? (CloseFn)(void *)GetProcAddress(g, "D3DKMTCloseAdapter") : NULL;
        pthread_t th;
        state = open_fn && wait_fn && close_fn && !pthread_create(&th, NULL, waits, NULL) ? 1 : -1;
        if (state > 0) pthread_detach(th);
    }
    if (state < 0) return 0;
    pthread_mutex_lock(&lock);
    const int ok = out_at > 0 && now_s() - out_at < 1.0;
    *period = out_period; *vblank = out_vblank;
    pthread_mutex_unlock(&lock);
    return ok;
}
#endif
