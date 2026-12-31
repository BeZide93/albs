/* Frame interpolation: 60, 90, 120 and 144 FPS from Super Mario 3D Land's 30.
 *
 * The game advances by a fixed step a frame at 30 frames a second (two VBlanks a frame, in play and in its cutscenes),
 * so it keeps its own rate, and the pictures between are made here: each frame's GPU work for the top screen's left eye is kept
 * (its GX commands from the touch screen's transfer before it to the left eye's transfer, with each command list's bytes,
 * and the PICA state they started from), with the vertex shader's float uniforms at each of its draws. A picture at time t
 * between frame N-1 (t = 0) and frame N (t = 1) is frame N's work run again (gsp.c gsp_fi_replay) with each draw's
 * uniforms (the camera, each model's matrices, the skeletons' bones, the HUD's places) moved from N's toward those of
 * the same draw in N-1: draws are matched by their shader, vertex and index buffers, count, texture and target, in order,
 * and among those alike (two birds, two eyes) the one whose uniforms are nearest, each of N-1's taken once.
 * The run again draws into shadow copies of the game's render targets (VRAM addresses moved by FI_SHADOW past the 6 MB
 * the 3DS has), so the game's own targets and its next frame's work are left alone, and its left eye's transfer goes to a
 * picture of its own (FI_OUT_VA), which video.c shows in place of the game's framebuffer. The picture shown is one game
 * frame late (17 ms in play): N-1 to N while N+1 is under way. What the CPU moves itself (some particles) moves at the
 * game's rate.
 * A uniform that jumps (a camera cut, a teleport, a counter) is drawn as in N, and so are the uniforms changed next to it
 * (the rest of its matrix, its skeleton's other bones): a matrix half blended and half not twisted the title screen's
 * birds at 120 FPS (2026-12-05, the user: "at 120 fps the birds go CRAZY in the home screen"). */
#include "frame_interp.h"
#include "pica_int.h"
#include "gpu.h"
#include "state.h"
#include "runtime.h"
#include "cpu.h"
#include <math.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

extern V4 pica_vs_cf[96];

typedef struct {
    uint32_t key[6]; V4 cf[96];
    V4 dcf[96]; int has_d;       /* its uniforms' change from its match in the frame before (has_d: it had one) */
    uint32_t own[3];             /* the vectors set for it (the others as the draw before it left them) */
    uint32_t reads[3], table[3]; /* the vectors its shader reads; those of them in a table (the bones: pica_vs_reads) */
    int particle;                /* a model of the effects (one particle: fi_particle_hook) */
    int effect;                  /* the shader of the game's effects: quads, their values in a table from c1 on (find_particles) */
    int mesh, bones;             /* one of the game's models: its place or its bones from c25 on, three vectors each; how many vectors it was given */
    int part0, nparts, nall;     /* a draw of the effects: its particles in the frame's list (find_particles; nparts 0: another, or PWR_FI_NO_PARTICLES=1, nall not) */
    int depth;                   /* drawn with a depth test: in the world (the camera's: match_frames) */
    uint32_t khash; int alike, nth, placed;   /* its key, hashed; the frame's draws alike, which of them it is; whether any of them sets a place (c25-c27) */
    int cam_row;                 /* its camera rows (c3-c5) changed as the camera moved: never a jump */
    int cam_here;                /* its c3-c5 are the camera's: drawn as in N, it still follows the camera (camera_only) */
    int cam_second;              /* so are its c90-c92 */
    uint32_t ibh, vbh;           /* (PWR_FI_VBCHECK: its buffers' hashes as recorded) */
    uint32_t vbase, voff[12], ioff;   /* its buffers' copy (vtx_copy; 0 none), the loaders' and indices' offsets from it */
} FiDraw;
typedef struct { uint32_t va, n, off; } FiJump;   /* a command buffer a list jumped to (0x23C/0x23D): its bytes in the arena */
typedef struct { double m[3][4]; } Aff;
typedef struct { uint32_t tex, id; int owned, draw, slot, from, next; float move[3]; } FiPart;   /* from: the same particle in N-1's list (-1 none), and how it moved since */
typedef struct {
    Aff back; int back_ok;       /* the camera from this frame back to the one before (find_camera) */
    int votes, voters;           /* (PWR_FI_WHY: how many draws agreed on it, of how many) */
    FiCmd *cmds; int ncmd, capc;
    uint8_t *arena; size_t narena, capa;
    FiJump *jumps; int njump, capj;
    FiDraw *draws; int ndraw, capd;
    int *match; int capm;
    FiPart *parts; int npart, cappt;
    SBuf start;
    double done;
    double anchor;   /* its place on a steady timeline of the game's frames (fi_note_transfer): pictures' moments count from it */
    int ok;
    int whole;  /* recorded from its first command to its end: where its things are is known, whether or not it can be run again */
    int kept;   /* its textures in VRAM are read from the copy made as the game was about to overwrite them (fi_hold) */
    int menu;   /* the touch screen's menu was drawn into its left eye (pica.c): its pictures get it too */
    int hud;    /* the touch screen's course HUD was drawn into it (pica.c hud_replay): its pictures get it too */
    unsigned seq;   /* the game's frames shown when it was recorded (gsp.c g_gsp_top_frames) */
    uint32_t made[64][2]; int nmade;   /* VRAM the frame writes (its targets, its fills', copies' and transfers' outputs) */
    uint32_t vused;   /* its buffer copies' area (FI_VTX_PA): bytes taken */
} FiFrame;

static FiFrame frames[3];
static int rec_i = 0, cur_i = -1, prev_i = -1;   /* being recorded, the last whole (N), the one before (N-1) */
static int last_i = -1;                          /* the game's last frame: N, or while going_on the one N is moved toward (prev_i) */
static int going_on;                             /* N is that many frames old, the ones after it not to be run again (an area coming in): 0 N is the last */
static int phase;                                /* 0 waiting for a frame's first command, 1 recording, 2 its right eye and touch screen */
static int after_right;                          /* recording since the right eye: the next frame, or the touch screen first (fi_note_transfer) */
static V4 last_rec[96]; static int last_rec_ok;  /* the frame before's last draw's uniforms (fi_draw_pre: the first draw's own) */
static int on;                                   /* interpolation wanted (fi_set_enabled) */
int g_fi_replaying;                              /* gsp.c is running frame N again */
static double fi_t;
static int replay_draw;                          /* the draw of the run again (index into N's) */
/* a draw's vectors overwritten for a picture (row_save) and what the list had there: only those are put back after it */
static V4 saved_cf[96]; static uint32_t saved_rows[3];
static inline void row_save(int r) {
    if (saved_rows[r >> 5] >> (r & 31) & 1) return;
    saved_rows[r >> 5] |= 1u << (r & 31); saved_cf[r] = pica_vs_cf[r];
}
/* These run for each of a draw's 96 vectors, some 600 draws a picture (2026-12-30, in front of Hyrule Castle: memcmp and
   fmaxf, which GCC calls in the C library on Windows, were an eighth of the GX thread's time) */
static inline int same16(const void *a, const void *b) {
    uint64_t x[2], y[2]; memcpy(x, a, 16); memcpy(y, b, 16);
    return ((x[0] ^ y[0]) | (x[1] ^ y[1])) == 0;
}
static inline float maxf(float a, float b) { return b > a ? b : a; }   /* fmaxf, for an a that is a number */
static unsigned st_shifted;   /* runs held as tables that moved along (fi_stats) */
static unsigned st_pictures, st_draws, st_blended, st_jumps, st_batches; static double st_ms, st_t, st_begin;   /* fi_stats */
static unsigned st_frames, st_repeats;   /* the game's frames, those that drew the one before again (fi_stats) */
static unsigned st_vcopy, st_vcopies, st_vfull;   /* bytes of buffers copied, draws, frames whose area filled (fi_stats) */
static int rp_draws, rp_blended, rp_jumped, rp_unmatched; static uint32_t rp_key[6];   /* this picture's (PWR_FI_TRACE) */
/* PWR_FI_TRACE=1: the first lines of each trace; =<s> above 1: every line from that run time (from the first ask) for 1.5 s */
static double now_s(void);
int fi_trace(int *count, int cap) {
    static double from = -2, t0;
    if (from == -2) { const char *e = getenv("PWR_FI_TRACE"); from = e ? atof(e) : -1; t0 = now_s(); }
    if (from < 0) return 0;
    if (from <= 1) return (*count)++ < cap;
    extern double albw_test_clock(double t0);   /* (PWR_TEST_FROM_LOAD=1: from the quick load) */
    const double t = getenv("PWR_TEST_FROM_LOAD") ? albw_test_clock(t0) : now_s() - t0;
    return t >= from && t < from + 1.5;
}
static pthread_mutex_t L = PTHREAD_MUTEX_INITIALIZER;
volatile unsigned g_fi_pictures;                 /* pictures made (video.c presents each) */
static double last_picture_t = -1;
static double period = 1.0 / 60;   /* the time between the game's frames (fi_note_transfer) */

static double now_s(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (double)t.tv_sec + t.tv_nsec * 1e-9; }

void fi_set_enabled(int enabled) {
    pthread_mutex_lock(&L);
    if (on != (enabled != 0)) { on = enabled != 0; phase = 0; cur_i = prev_i = last_i = -1; rec_i = 0; going_on = 0; }
    pthread_mutex_unlock(&L);
    fprintf(stderr, "[settings] frame interpolation %s\n", enabled ? "on" : "off");
}
int fi_enabled(void) { return on; }

/* The frames so far are not run again: the game is about to put other things where their meshes and textures are (the areas'
   memory switched at the edge of a field: what is read where it is, in VRAM and the large meshes, was the next area's by
   then, and one picture between came out as a few stray planes on black, at 90 FPS, 2026-12-29). The last picture
   stays until a frame is recorded from the start again. Waits for a picture under way.
   So the view stood still for 42 ms at every edge, went on 6 pictures' way at once and stood again for two (120 FPS, 2026-12-31,
   the user: "the camera is jerky in transition areas"). With Vulkan the frames so far are run again all the same: VRAM as it is
   now is copied (FI_KEEP_VA; under a millisecond), and what they read there and nothing has changed on the graphics card since is
   taken as it is there, the rest from the copy (pica_vk.c tex_get_). The frame the area comes in with is not run again, but it
   tells where its things are: until the next, N's are moved on toward them (fi_note_transfer, going_on), and the next frame is
   between it and itself as any other. (PWR_FI_OLD_HOLD=1: as before, a test) */
static volatile int rec_held;   /* a recording under way began before that */
static volatile double held_at = -1;   /* when that was last */
static unsigned st_holds, st_going;     /* (fi_stats) */
static void hold_note(const char *what);
static uint32_t keep_gen;   /* the writes' generation when the copy was made */
static int old_hold(void) { static int o = -1; if (o < 0) o = getenv("PWR_FI_OLD_HOLD") != NULL; return o; }
void fi_hold(void) {
    held_at = now_s();
    static int off_ = -1; if (off_ < 0) off_ = getenv("PWR_FI_NO_HOLD") != NULL;   /* (a test) */
    if (!on || off_) return;
    extern int pica_vk_keep(void);
    pthread_mutex_lock(&L);
    int busy = 0; for (int k = 0; k < 3; k++) busy |= frames[k].kept && (k == cur_i || (k == rec_i && phase == 1));   /* (the copy is another's still) */
    if (!old_hold() && !busy && pica_vk_keep()) {
        memcpy(g_mem + FI_KEEP_VA, g_mem + 0x1F000000u, 0x600000u);
        rt_mem_written_own(FI_KEEP_VA, FI_KEEP_VA + 0x600000u);
        keep_gen = rt_mem_gen();
        if (cur_i >= 0) frames[cur_i].kept = 1;
        if (phase == 1) frames[rec_i].kept = 1;   /* (its commands were all given before this) */
        st_holds++;
        hold_note("hold");
    } else {
        rec_held = 1;
        if (cur_i >= 0) frames[cur_i].ok = 0;
    }
    pthread_mutex_unlock(&L);
}
/* pica_vk.c, for a texture of size bytes at va: whether the picture being made reads it as it was before the game overwrote it. Only
   what the game has written since: what the graphics card draws there itself (the shadows on the ground) has its newest pixels
   on the card, not in the copy, and the trees stood without their shadows for four pictures (2026-12-31) */
int fi_reads_kept(uint32_t va, uint32_t size) {
    return g_fi_replaying && cur_i >= 0 && frames[cur_i].kept && va >= 0x1F000000u && va < 0x1F600000u && rt_mem_game_written_since(va, va + size, keep_gen);
}

/* gsp.c, as the top screen's left eye is sent out: whether the frame is the one an area comes in with (its loads: copies from
   main memory into VRAM; 31 to 65 of them, none in play). The game draws the new area's things from the next frame on: off
   its screen on the 3DS, but in a wide view, or walking back into an area still in sight, the signs, plants and logs were
   gone for that frame; and each picture between made the copies again (2026-12-29). So it is neither run again nor shown:
   the frame before stays for it. Two in a row at most.
   (PWR_FI_LOADS=1: as before, a test) */
static int loading_now;
int fi_loading_frame(int loads) {
    static int off_ = -1, in_a_row; if (off_ < 0) off_ = getenv("PWR_FI_LOADS") != NULL;
    loading_now = !off_ && loads >= 12 && held_at >= 0 && now_s() - held_at < 0.5 && in_a_row < 2;
    in_a_row = loading_now ? in_a_row + 1 : 0;
    return loading_now;
}

/* PWR_FI_HOLD_LOG=1 (a test): the frames recorded and the pictures made within a quarter of a second of a hold */
static void hold_note(const char *what) {
    static int lg = -1; if (lg < 0) lg = getenv("PWR_FI_HOLD_LOG") != NULL;
    if (!lg || held_at < 0 || now_s() - held_at > .25) return;
    fprintf(stderr, "fi hold: %+.1f ms: %s %u: N in %d, before %d, recording %d, last %d, going on %d, t %.3f;", (now_s() - held_at) * 1e3, what, g_fi_pictures, cur_i, prev_i, rec_i, last_i, going_on, fi_t);
    for (int k = 0; k < 3; k++) fprintf(stderr, " %d: %s%s%s %d draws, %d commands, seq %u;", k, frames[k].ok ? "ok" : "not", frames[k].whole ? " whole" : "", frames[k].kept ? " kept" : "", frames[k].ndraw, frames[k].ncmd, frames[k].seq);
    fprintf(stderr, " phase %d held %d loading %d\n", phase, rec_held, loading_now);
}

static void vtx_frame(void);
static void frame_reset(FiFrame *f) {
    rec_held = 0;
    f->ncmd = 0; f->narena = 0; f->ndraw = 0; f->start.n = 0; f->ok = f->whole = f->kept = 0; f->nmade = 0; f->vused = 0; f->njump = 0;
    vtx_frame();
}
/* VRAM [lo, hi) written by the frame: run again, it goes to the shadow copy; what the frame does not write (the textures
   the game put in VRAM when the course loaded) is read where it is */
static void made_add(FiFrame *f, uint32_t lo, uint32_t hi) {
    if (hi > 0x1F600000u) hi = 0x1F600000u;
    if (lo < 0x1F000000u) lo = 0x1F000000u;
    if (lo >= hi) return;
    for (int i = 0; i < f->nmade; i++) if (f->made[i][0] <= lo && hi <= f->made[i][1]) return;
    if (f->nmade < 64) { f->made[f->nmade][0] = lo; f->made[f->nmade][1] = hi; f->nmade++; }
}
static int made_has(const FiFrame *f, uint32_t va) {
    for (int i = 0; i < f->nmade; i++) if (va >= f->made[i][0] && va < f->made[i][1]) return 1;
    return 0;
}

/* gsp.c, before each GX command the game sent runs (not the runs again): kept while a frame's left eye is recorded */
void fi_note_cmd(const uint32_t w[8], const uint8_t *list) {
    if (!on || g_fi_replaying) return;
    FiFrame *f = &frames[rec_i];
    if (phase == 0) {   /* the frame's first command: the PICA state it starts from */
        frame_reset(f);
        pica_state_save(&f->start);
        phase = 1;
    }
    if (phase != 1) return;
    if (f->ncmd == f->capc) {
        int cap = f->capc ? f->capc * 2 : 256;
        FiCmd *p = realloc(f->cmds, (size_t)cap * sizeof *p); if (!p) { phase = 2; return; }
        f->cmds = p; f->capc = cap;
    }
    FiCmd *c = &f->cmds[f->ncmd++];
    memcpy(c->w, w, sizeof c->w);
    switch (w[0] & 0xff) {   /* what it writes */
    case 0x00: made_add(f, w[2], w[2] + w[3]); break;   /* RequestDma */
    case 0x02: if (w[1]) made_add(f, w[1], w[3]); if (w[4]) made_add(f, w[4], w[6]); break;   /* MemoryFill */
    case 0x03: made_add(f, w[2], w[2] + (w[4] & 0xffff) * (w[4] >> 16) * 4); break;   /* DisplayTransfer */
    case 0x04: made_add(f, w[2], w[2] + w[3] * 2); break;   /* TextureCopy (its gaps: at most twice the bytes) */
    }
    c->off = c->size = 0;
    if ((w[0] & 0xff) == 0x01 && list && w[2] && w[2] <= (8u << 20)) {
        if (f->narena + w[2] > f->capa) {
            size_t cap = f->capa ? f->capa * 2 : (1u << 20);
            while (cap < f->narena + w[2]) cap *= 2;
            uint8_t *p = realloc(f->arena, cap); if (!p) { phase = 2; return; }
            f->arena = p; f->capa = cap;
        }
        memcpy(f->arena + f->narena, list, w[2]);
        c->off = (uint32_t)f->narena; c->size = w[2];
        f->narena += w[2];
    }
}

/* pica.c, a list of the frame jumping to another command buffer (0x23C/0x23D): its bytes kept too, and a run again
   jumps to the copy (fi_jump_bytes). Read where they were, the buffers the game's lists jump to held a later frame's
   commands by the time the frame was run again (A Link Between Worlds fills them again for the frame after): a picture
   between drew another frame's draws, from one of them on, with this frame's uniforms, triangles stretched from one
   object to another (thin lines across the view, as the camera zoomed on a weathervane at 144 FPS, 2026-12-08) */
static const FiFrame *replay_f; static int replay_jump;   /* the frame being run again, its next jump (fi_replay_begin) */
static unsigned st_jruns, st_jdiff;   /* jumps run again from their copies; of them, those the game had changed by then (fi_stats) */
static const uint8_t *jump_copy(const FiFrame *f, int k) {
    const FiJump *j = &f->jumps[k];
    /* (how many the game has changed by now: a test, PWR_FI_JUMPDIFF=1, for it reads each whole list twice) */
    static int diff = -1; if (diff < 0) diff = getenv("PWR_FI_JUMPDIFF") != NULL;
    st_jruns++; if (diff) st_jdiff += memcmp(f->arena + j->off, g_mem + j->va, j->n) != 0;
    return f->arena + j->off;
}
void fi_note_jump(uint32_t va, uint32_t n) {
    if (!on || g_fi_replaying || phase != 1 || !n || n > (8u << 20) || pica_overlay_replaying()) return;
    FiFrame *f = &frames[rec_i];
    if (f->njump == f->capj) {
        int cap = f->capj ? f->capj * 2 : 64;
        FiJump *p = realloc(f->jumps, (size_t)cap * sizeof *p); if (!p) { phase = 2; return; }
        f->jumps = p; f->capj = cap;
    }
    if (f->narena + n > f->capa) {
        size_t cap = f->capa ? f->capa * 2 : (1u << 20);
        while (cap < f->narena + n) cap *= 2;
        uint8_t *p = realloc(f->arena, cap); if (!p) { phase = 2; return; }
        f->arena = p; f->capa = cap;
    }
    memcpy(f->arena + f->narena, g_mem + va, n);
    f->jumps[f->njump++] = (FiJump){ va, n, (uint32_t)f->narena };
    f->narena += n;
}
const uint8_t *fi_jump_bytes(uint32_t va, uint32_t n) {
    const FiFrame *f = replay_f;
    if (!g_fi_replaying || !f) return NULL;
    if (replay_jump < f->njump && f->jumps[replay_jump].va == va && f->jumps[replay_jump].n == n) return jump_copy(f, replay_jump++);
    for (int k = 0; k < f->njump; k++)   /* (out of order: the first alike) */
        if (f->jumps[k].va == va && f->jumps[k].n == n) { replay_jump = k + 1; return jump_copy(f, k); }
    static int told; if (told++ < 5) fprintf(stderr, "fi: a run again jumps to a command buffer the frame did not (%08x, %u bytes): read where it is\n", va, n);
    return NULL;
}

/* how far apart two draws' uniforms are (the sum of their differences) */
static int parts_off = -1;   /* PWR_FI_NO_PARTICLES=1: the effects paired as before (the effects' particles, below) */
/* (Only between numbers: the last part of a particle's place is what older commands had left there, 2.5e26 in one draw and 1e-39 in the
   next, and drowned the places themselves; 2026-12-30) */
static inline float apart(float x, float y) { return fabsf(x) < 1e7f && fabsf(y) < 1e7f ? fabsf(x - y) : 0.f; }
static float cf_distance(const V4 *a, const V4 *b) {
    float s = 0.f;
    if (parts_off > 0) { for (int r = 0; r < 96; r++) s += fabsf(a[r].x - b[r].x) + fabsf(a[r].y - b[r].y) + fabsf(a[r].z - b[r].z) + fabsf(a[r].w - b[r].w); return s; }   /* (as before) */
    for (int r = 0; r < 96; r++) s += apart(a[r].x, b[r].x) + apart(a[r].y, b[r].y) + apart(a[r].z, b[r].z) + apart(a[r].w, b[r].w);
    return s;
}
/* how far apart two draws are by the vectors either sets for itself (FiDraw.own): the ones left by the draws before
   (a table of the sparkles' matrices, changing every frame) are the same for both and hid the ones that tell two alike
   apart, and A Link Between Worlds' hearts, one quad each with the same texture, were paired the wrong way round when
   N-1 had a draw more before them: each was drawn halfway to the other in the pictures between (2026-12-09). The whole
   when neither sets any. (PWR_FI_MATCH_ALL=1: the whole, as before) */
static float cf_distance_own(const FiDraw *a, const FiDraw *b) {
    static int all = -1; if (all < 0) all = getenv("PWR_FI_MATCH_ALL") != NULL;
    float s = 0.f; int any = 0;
    for (int r = 0; r < 96 && !all; r++) {
        if (!((a->own[r >> 5] | b->own[r >> 5]) >> (r & 31) & 1)) continue;
        if (parts_off <= 0) {   /* (what its shader reads) */
            if (!((a->reads[r >> 5] | b->reads[r >> 5]) >> (r & 31) & 1)) continue;
            any = 1; s += apart(a->cf[r].x, b->cf[r].x) + apart(a->cf[r].y, b->cf[r].y) + apart(a->cf[r].z, b->cf[r].z) + apart(a->cf[r].w, b->cf[r].w);
            continue;
        }
        any = 1;
        s += fabsf(a->cf[r].x - b->cf[r].x) + fabsf(a->cf[r].y - b->cf[r].y) + fabsf(a->cf[r].z - b->cf[r].z) + fabsf(a->cf[r].w - b->cf[r].w);
    }
    return any ? s : cf_distance(a->cf, b->cf);
}
/* the change over those vectors alone (mask: 96 bits), all four parts or their last alone (w: a transform row's move) */
static float cf_distance_mask(const FiDraw *a, const FiDraw *b, const uint32_t mask[3], int w_only) {
    float s = 0.f;
    for (int r = 0; r < 96; r++) {
        if (!(mask[r >> 5] >> (r & 31) & 1)) continue;
        if (parts_off <= 0) {
            if (!((a->reads[r >> 5] | b->reads[r >> 5]) >> (r & 31) & 1)) continue;
            s += apart(a->cf[r].w, b->cf[r].w);
            if (!w_only) s += apart(a->cf[r].x, b->cf[r].x) + apart(a->cf[r].y, b->cf[r].y) + apart(a->cf[r].z, b->cf[r].z);
            continue;
        }
        s += fabsf(a->cf[r].w - b->cf[r].w);
        if (!w_only) s += fabsf(a->cf[r].x - b->cf[r].x) + fabsf(a->cf[r].y - b->cf[r].y) + fabsf(a->cf[r].z - b->cf[r].z);
    }
    return s;
}
/* the draws of frame N matched with those of N-1: the same key, near the same place in the order (32 back, 64 ahead),
   each of N-1's once; among several alike (two birds, two eyes), the nearest uniforms pair first, over the whole frame
   (the first ahead was taken before: alike draws in another order were blended into each other; then each draw in
   order took the nearest left: a bird the game drew again after skipping it (beside its 3DS view, the title's) took
   the other bird's place in N-1 when it came first, and was drawn between the two, 2026-12-05) */
typedef struct { int i, k; float d; } FiCand;
static unsigned g_fi_far_count;   /* draws paired far out of line, unpaired (the [perf] line) */
static unsigned g_fi_part_count;  /* draws matched with another part of their mesh (the [perf] line) */
static int cand_order(const void *x, const void *y) {
    const FiCand *a = x, *b = y;
    return a->d < b->d ? -1 : a->d > b->d ? 1 : a->i != b->i ? a->i - b->i : a->k - b->k;
}
/* ---- the camera between two frames ----
   A world draw carries the camera in c3-c5 (its rows, the mesh's scale and corner in them) or in c90-c92, and its place in
   the world in c25-c27. A draw with no pair in N-1 (new in the view), or held as in N (a batch of objects, an effect's
   quads), stood still on the screen in the pictures between while the world moved past. So the camera's change between the
   frames is found, from the draws that can only be each other (a key once in each frame), the change most of them agree
   on: such a draw follows it (camera_only), and it is taken out of the distances draws alike are paired by. From
   3DNewLand, where the shadows, flowers and coins flickered as its camera turned (its #9); here the places are mostly set
   apart from the camera, and few draws were off. (PWR_FI_NO_CAMERA=1: as before) */
#define WORLD .01f     /* this game's world is drawn a hundredth the size of Super Mario 3D Land's, which the distances here are for */
#define ROW_CAM 3
#define ROW_PLACE 25
#define TELEPORT (250.f * WORLD)   /* farther in one frame, a thing was put there at once */
#define PART_ROW 1
#define PART_STEP 10
#define ROW_SECOND 90   /* the camera again: the meshes with bones are drawn by this one */
#define BONES_END 85    /* (the last bone's last vector is c84 at most) */
static void aff_of(const V4 *c, Aff *a) { for (int r = 0; r < 3; r++) { a->m[r][0] = c[r].x; a->m[r][1] = c[r].y; a->m[r][2] = c[r].z; a->m[r][3] = c[r].w; } }
static int aff_change(const V4 *to, const V4 *from, Aff *d) {   /* d x from = to */
    Aff t, f; aff_of(to, &t); aff_of(from, &f);
    const double (*m)[4] = (const double (*)[4])f.m;
    const double c00 = m[1][1] * m[2][2] - m[1][2] * m[2][1], c01 = m[1][2] * m[2][0] - m[1][0] * m[2][2], c02 = m[1][0] * m[2][1] - m[1][1] * m[2][0];
    const double det = m[0][0] * c00 + m[0][1] * c01 + m[0][2] * c02;
    double size = 0; for (int r = 0; r < 3; r++) for (int c = 0; c < 3; c++) size += fabs(m[r][c]);
    if (!isfinite(det) || !(fabs(det) > 1e-9 * size * size * size)) return 0;
    const double inv[3][3] = {
        { c00 / det, (m[0][2] * m[2][1] - m[0][1] * m[2][2]) / det, (m[0][1] * m[1][2] - m[0][2] * m[1][1]) / det },
        { c01 / det, (m[0][0] * m[2][2] - m[0][2] * m[2][0]) / det, (m[0][2] * m[1][0] - m[0][0] * m[1][2]) / det },
        { c02 / det, (m[0][1] * m[2][0] - m[0][0] * m[2][1]) / det, (m[0][0] * m[1][1] - m[0][1] * m[1][0]) / det } };
    for (int r = 0; r < 3; r++) {
        double moved = t.m[r][3];
        for (int c = 0; c < 3; c++) {
            d->m[r][c] = t.m[r][0] * inv[0][c] + t.m[r][1] * inv[1][c] + t.m[r][2] * inv[2][c];
            moved -= d->m[r][c] * m[c][3];
        }
        d->m[r][3] = moved;
        for (int c = 0; c < 4; c++) if (!isfinite(d->m[r][c])) return 0;
    }
    return 1;
}
static int aff_same(const Aff *a, const Aff *b) {
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) if (fabs(a->m[r][c] - b->m[r][c]) > 2e-3) return 0;
        if (fabs(a->m[r][3] - b->m[r][3]) > 4.0 * WORLD) return 0;
    }
    return 1;
}
static Aff cam; static int cam_ok;   /* N-1's view into N's */
static int cam_smooth;               /* a camera that moves, not a cut */
static int no_camera(void) { static int no = -1; if (no < 0) no = getenv("PWR_FI_NO_CAMERA") != NULL; return no; }
static double cam_axes[3][3];       /* N's camera rows' columns, each of length 1 (the meshes' scales taken out) */
static unsigned st_cam, st_nocam;    /* frames with the camera's change found, without (fi_stats) */
static void draw_kinds(FiFrame *f) {   /* each draw's key hashed, how many alike, whether any alike sets a place */
    for (int i = 0; i < f->ndraw; i++) {
        uint32_t h = 2166136261u;
        for (int k = 0; k < 6; k++) h = (h ^ f->draws[i].key[k]) * 16777619u;
        f->draws[i].khash = h;
    }
    for (int i = 0; i < f->ndraw; i++) {
        FiDraw *d = &f->draws[i]; d->alike = d->nth = 0; d->placed = 0;
        for (int k = 0; k < f->ndraw; k++) if (f->draws[k].khash == d->khash) { d->alike++; d->nth += k < i; d->placed |= (f->draws[k].own[0] & (7u << ROW_PLACE)) != 0; }
    }
}
static int axes_of(const V4 *c, double ax[3][3]) {
    for (int k = 0; k < 3; k++) {
        double l = 0; for (int r = 0; r < 3; r++) { ax[r][k] = (&c[r].x)[k]; l += ax[r][k] * ax[r][k]; }
        l = sqrt(l); if (!(l > 1e-12) || !isfinite(l)) return 0;
        for (int r = 0; r < 3; r++) ax[r][k] /= l;
    }
    return 1;
}
/* A draw without a depth test is the interface's, but for the game's models and effects, whose shaders the interface does not use:
   Link's outline behind a wall, a glow drawn over what it lights. (Those with the camera's turn in their rows: find_camera) */
static int is_world(const FiDraw *d) { static int old = -1; if (old < 0) old = getenv("PWR_FI_OLD_RUNS") != NULL; return !old && (d->mesh || d->effect || d->particle); }
static void find_camera(FiFrame *n, const FiFrame *p) {
    cam_ok = cam_smooth = 0; n->back_ok = 0;
    for (int i = 0; i < n->ndraw; i++) n->draws[i].cam_here = n->draws[i].cam_second = 0;
    Aff votes[48]; int who[48], nv = 0;
    for (int i = 0; i < n->ndraw && nv < 48; i++) {
        const FiDraw *d = &n->draws[i];
        if (d->alike != 1 || !d->depth) continue;
        for (int k = 0; k < p->ndraw; k++) {
            const FiDraw *e = &p->draws[k];
            if (e->khash != d->khash) continue;
            if (e->alike == 1 && e->depth && aff_change(&d->cf[ROW_CAM], &e->cf[ROW_CAM], &votes[nv])) who[nv++] = i;
            break;
        }
    }
    int best = -1, best_n = 0;
    for (int a = 0; a < nv; a++) { int c = 0; for (int b = 0; b < nv; b++) c += aff_same(&votes[a], &votes[b]); if (c > best_n) { best_n = c; best = a; } }
    n->votes = best_n; n->voters = nv;
    if (best < 0 || best_n < 4 || best_n * 3 < nv) { st_nocam++; return; }
    cam = votes[best]; cam_ok = 1; st_cam++;
    const double turn = (cam.m[0][0] + cam.m[1][1] + cam.m[2][2] - 1.0) * .5;   /* (the cosine of its turn) */
    cam_smooth = turn > .94 && fabs(cam.m[0][3]) + fabs(cam.m[1][3]) + fabs(cam.m[2][3]) < 600.0 * WORLD;   /* (under 20 degrees a frame) */
    if (!cam_smooth || !axes_of(&n->draws[who[best]].cf[ROW_CAM], cam_axes)) return;
    for (int r = 0; r < 3; r++) {   /* (a turn and a move: its inverse) */
        n->back.m[r][3] = 0;
        for (int c = 0; c < 3; c++) { n->back.m[r][c] = cam.m[c][r]; n->back.m[r][3] -= cam.m[c][r] * cam.m[c][3]; }
    }
    n->back_ok = 1;
    for (int i = 0; i < n->ndraw; i++) {   /* the draws with this camera in c3-c5 (each mesh's scale along its axes) */
        double ax[3][3], off = 0;
        n->draws[i].cam_second = 0;
        if (!n->draws[i].depth && !is_world(&n->draws[i])) continue;
        if (axes_of(&n->draws[i].cf[ROW_SECOND], ax)) {
            for (int r = 0; r < 3; r++) for (int c = 0; c < 3; c++) off = fmax(off, fabs(ax[r][c] - cam_axes[r][c]));
            n->draws[i].cam_second = off < 2e-3;
        }
        if (!axes_of(&n->draws[i].cf[ROW_CAM], ax)) continue;
        off = 0;
        for (int r = 0; r < 3; r++) for (int c = 0; c < 3; c++) off = fmax(off, fabs(ax[r][c] - cam_axes[r][c]));
        n->draws[i].cam_here = off < 2e-3;
    }
}
/* a draw of N's from one of N-1's in the world: the camera's rows as they would be with the camera moved, its place */
static void moved_row(const V4 *from, int r, double out[4]) {
    for (int c = 0; c < 4; c++) out[c] = cam.m[r][0] * (&from[0].x)[c] + cam.m[r][1] * (&from[1].x)[c] + cam.m[r][2] * (&from[2].x)[c];
    out[3] += cam.m[r][3];
}
static float world_distance(const FiDraw *a, const FiDraw *b) {
    double s = 0;
    for (int r = 0; r < 3; r++) { double q[4]; moved_row(&b->cf[ROW_CAM], r, q); s += fabs(a->cf[ROW_CAM + r].w - q[3]); }
    if (a->placed || b->placed) for (int r = ROW_PLACE; r < ROW_PLACE + 3; r++) s += fabsf(a->cf[r].w - b->cf[r].w);
    return isfinite(s) ? (float)s : 1e9f;
}
/* how far apart two draws alike are: in the world when both are in it and the camera's change is known (their other
   values told apart only where the places are the same), else over the vectors they set */
static float pair_distance(const FiDraw *a, const FiDraw *b) {
    const float own = cf_distance_own(a, b);
    if (!cam_ok || !a->cam_here || !b->cam_here) return own;   /* (the effects keep their places elsewhere) */
    return world_distance(a, b) + fminf(own, 4000.f * WORLD) * 1e-3f;
}
/* ---- the effects' particles ----
   The game draws its effects (flames, sparkles, dust, smoke, the light round a lamp) with Nintendo's library (nw::eft), ten vectors a
   particle from c1 on: its color; its width, height and turn; its cell of the sheet (a corner, a size); a second texture's; its place in
   the world; the way it goes; its turns about three axes; the emitter's matrix. Up to eight quads are one draw, a model is a draw of its
   own. The table is written anew every frame, one emitter's particles after the other's; one gone, the rest move up, and draws come
   and go with them. So by draws and slots, or by the nearest, a particle was paired with another: a flame new at one fire holder with one
   gone at the next, and the picture between had a flame between the two (the user's clips of 2026-12-09, and again 2026-12-30: "the
   flames in front of the castle have flames appear between the fire holders"). A rule on distances kept the worst of them as in N; it
   guessed, and where many were kept, flames, dust and sparkles stepped at the game's 60 a second beside a scenery at 120.
   The game knows which is which: each particle is an object of its own (nw::eft::Particle), and the functions that end one's values in
   the command list (sDrawParticleFunctions, sixteen of them, for quads and models, with or without a direction, turns and a matrix) are
   given it. fi_particle_hook notes there whose values these are, as a number in the last part of its place, which the game never writes
   (what older commands had left there went to the shader until now, so nothing can depend on it): the number of the particle's life,
   for its place in memory is used again by the next one. It goes through the command list with the values. Then a particle is paired with
   itself, wherever it is in the tables, once for each frame of the game's and for all the pictures between, however many; or it is new,
   and is drawn as in N. At the south gate, a flake between the two fire holders in 8 of 333 pictures at 120, now in none. (PWR_FI_NO_PARTICLES=1: paired by draws, as before; PWR_FI_NO_OWNERS=1: by their turns, as below) */
#define PART_MARK 0x50000000u   /* (a common float, whatever the number) */
static uint32_t part_commands;     /* sCommands: where the game writes the values */
static int part_owned;             /* the functions were found */
static struct { uint32_t part, emitter, random, life, number, seen; int32_t age; } part_lives[4096];
static uint32_t part_next, part_calls;
/* (PWR_FI_NO_PARTICLES=1, the pairing as before, measured against the owners: what the game had left where the mark went is put back in the
   record, for the old pairing compared that too: 2.5e26 against 1e-39 in the user's log of 2026-12-30) */
static struct { uint32_t at, word; } part_old[65536]; static uint32_t part_left[8192];
static void fi_particle_hook(CPU *c) {   /* (the game's thread) r0: the particle */
    if (!on) return;
    const uint32_t p = c->r[0], at = rd32(part_commands);
    if (p < 0x08000000u || p >= 0x38000000u || (p & 3) || at < 0x08000000u || at >= 0x38000000u || (at & 3)) return;
    const uint32_t emitter = rd32(p + 0x144), random = rd32(p + 0x150), life = rd32(p + 4); const int32_t age = (int32_t)rd32(p);
    const uint32_t h = (p >> 2) * 2654435761u >> 20;
    int s = -1, oldest = 0; part_calls++;
    for (int k = 0; k < 16; k++) {
        const uint32_t e = (h + (uint32_t)k) & 4095;
        if (part_lives[e].part == p || !part_lives[e].part) { s = (int)e; break; }
        if ((int32_t)(part_lives[e].seen - part_lives[(h + (uint32_t)oldest) & 4095].seen) < 0) oldest = k;
    }
    if (s < 0) s = (int)((h + (uint32_t)oldest) & 4095);
    if (part_lives[s].part != p || part_lives[s].emitter != emitter || part_lives[s].random != random || part_lives[s].life != life || age < part_lives[s].age) {
        part_lives[s].part = p; part_lives[s].emitter = emitter; part_lives[s].random = random; part_lives[s].life = life;
        part_lives[s].number = ++part_next;
    }
    part_lives[s].age = age; part_lives[s].seen = part_calls;
    if (parts_off > 0) {
        const uint32_t a = (at >> 2) * 2654435761u >> 16; uint32_t was = rd32(at + 0x4C);
        if ((was & 0xf0000000u) == PART_MARK) was = part_old[a].at == at ? part_old[a].word : 0;
        part_old[a].at = at; part_old[a].word = was; part_left[part_lives[s].number & 8191] = was;
    }
    wr32(at + 0x4C, PART_MARK | (part_lives[s].number & 0x0fffffffu));
}
void fi_particles_install(void) {
    extern uint32_t albw_addr(uint32_t usa);
    parts_off = getenv("PWR_FI_NO_PARTICLES") != NULL;
    if (getenv("PWR_FI_NO_OWNERS")) return;
    const uint32_t table = albw_addr(0x007161F4u); part_commands = albw_addr(0x00716238u);
    int found = 0;
    if (!table || !part_commands) return;
    for (int k = 0; k < 16; k++) {   /* (the game's own table of them: in its data from the start) */
        const uint32_t fn = rd32(table + 4u * (uint32_t)k); int again = 0;
        if (fn < 0x00100000u || fn >= 0x00800000u || !rt_has_code(fn)) continue;
        for (int j = 0; j < k; j++) again |= rd32(table + 4u * (uint32_t)j) == fn;
        found += again || rt_add_call_hook(fn, fi_particle_hook);
    }
    part_owned = found == 16;
    if (!part_owned) fprintf(stderr, "fi: %d of the 16 functions that draw the effects' particles found: %s\n", found, found ? "some are paired by their turns" : "they are paired by their turns");
}
static inline uint32_t part_mark(const V4 *rows) { uint32_t m; memcpy(&m, &rows[4].w, 4); return (m & 0xf0000000u) == PART_MARK ? m : 0; }

/* Without that (another release of the game, whose functions are not known): a particle's turns are drawn at random as it appears, and
   they stay its own as long as it lives, or two of them where it spins about the third: found again in the next frame for each of 1414
   particles that were in both at Lorule Castle's crystals. So it is paired by those and its texture; the few without (all at 0, or alike)
   with the one likest it (its turn, its size, its color, where it was going), and never two of a draw crosswise: the table keeps their
   order. */
static unsigned st_parts, st_parts_paired;   /* (fi_stats) */
static const V4 *part_rows(const FiFrame *f, const FiPart *q) { return &f->draws[q->draw].cf[PART_ROW + PART_STEP * q->slot]; }
static int is_particles(const FiDraw *d) {   /* how many; 0 for another draw */
    const uint32_t cnt = d->key[3];
    if (d->particle) return 1;
    if (!d->effect || !cnt || cnt % 6 || cnt > 48) return 0;
    if (d->cf[0].x != 0.f || d->cf[0].y != .5f || d->cf[0].z != 1.f || d->cf[0].w != 2.f) return 0;
    const int q = (int)(cnt / 6);
    for (int s = 0; s < q; s++) {
        const V4 *v = &d->cf[PART_ROW + PART_STEP * s];
        if (part_owned && !part_mark(v)) return 0;   /* (a ribbon, two vertices each place it went through: a table of its own) */
        if (!(fabsf(v[4].x) < 1e5f && fabsf(v[4].y) < 1e5f && fabsf(v[4].z) < 1e5f) || !(fabsf(v[1].x) < 1e5f && fabsf(v[1].y) < 1e5f)) return 0;
    }
    return q;
}
static void find_particles(FiFrame *n) {
    if (parts_off < 0) parts_off = getenv("PWR_FI_NO_PARTICLES") != NULL;
    n->npart = 0;
    for (int i = 0; i < n->ndraw; i++) {
        FiDraw *d = &n->draws[i];
        d->part0 = n->npart;
        const int q = is_particles(d);
        d->nparts = parts_off ? 0 : q; d->nall = q;   /* (the list all the same, for PWR_FI_OWNERS) */
        if (n->npart + q > n->cappt) {
            const int cap = n->cappt ? n->cappt * 2 : 512;
            FiPart *np = realloc(n->parts, (size_t)cap * sizeof *np); if (!np) { d->nparts = d->nall = 0; continue; }
            n->parts = np; n->cappt = cap;
        }
        for (int s = 0; s < q; s++) {
            FiPart *o = &n->parts[n->npart++]; const V4 *v = &d->cf[PART_ROW + PART_STEP * s];
            uint32_t t[3]; memcpy(t, &v[6], 12);
            o->tex = d->key[4]; o->draw = i; o->slot = s; o->from = o->next = -1; o->move[0] = o->move[1] = o->move[2] = 0.f;
            o->id = part_owned ? part_mark(v) : 0; o->owned = o->id != 0;
            if (o->owned && parts_off) memcpy(&d->cf[PART_ROW + PART_STEP * s + 4].w, &part_left[o->id & 8191], 4);
            if (!o->owned) o->id = ((t[0] * 16777619u ^ t[1]) * 16777619u ^ t[2]) * 16777619u;
        }
    }
}
/* how unlike two particles are, or -1 when the one cannot be the other a frame later */
static float part_distance(const V4 *a, const V4 *b, const FiPart *q) {
    const float x = a[4].x - b[4].x, y = a[4].y - b[4].y, z = a[4].z - b[4].z, ex = x - q->move[0], ey = y - q->move[1], ez = z - q->move[2];
    const float still = x * x + y * y + z * z, on = ex * ex + ey * ey + ez * ez;
    if (!(still < TELEPORT * TELEPORT)) return -1.f;
    uint32_t t[3], u[3]; memcpy(t, &a[6], 12); memcpy(u, &b[6], 12);
    float unlike = (float)((t[0] != u[0]) + (t[1] != u[1]) + (t[2] != u[2])) + (a[1].w != b[1].w ? 1.f : 0.f);
    unlike += 2.f * (fabsf(a[1].x - b[1].x) + fabsf(a[1].y - b[1].y)) / (fabsf(a[1].x) + fabsf(a[1].y) + fabsf(b[1].x) + fabsf(b[1].y) + 1e-6f);
    unlike += fabsf(a[0].x - b[0].x) + fabsf(a[0].y - b[0].y) + fabsf(a[0].z - b[0].z);
    return unlike < 3.f ? .5f * unlike + sqrtf(fminf(still, on)) : -1.f;
}
static void part_pair(FiFrame *n, const FiFrame *p, int i, int k) {
    FiPart *q = &n->parts[i]; const V4 *a = part_rows(n, q), *b = part_rows(p, &p->parts[k]);
    q->from = k; q->move[0] = a[4].x - b[4].x; q->move[1] = a[4].y - b[4].y; q->move[2] = a[4].z - b[4].z;
}
static void match_particles(FiFrame *n, FiFrame *p) {
    static int head[256]; static int *by; static int capb;   /* by: which of N's has it (-1 none) */
    static FiCand *cand; static size_t capc; size_t nc = 0;
    st_parts += (unsigned)n->npart;
    if (!n->npart || !p->npart) return;
    if (capb < p->npart) { int *u = realloc(by, (size_t)p->npart * sizeof *u); if (!u) return; by = u; capb = p->npart; }
    #define PART_HASH(q) (((q)->id * 2654435761u ^ (q)->tex * 40503u) >> 24)
    for (int k = 0; k < 256; k++) head[k] = -1;
    for (int k = p->npart - 1; k >= 0; k--) { FiPart *q = &p->parts[k]; const uint32_t h = PART_HASH(q); by[k] = -1; q->next = head[h]; head[h] = k; }
    for (int i = 0; i < n->npart; i++) {   /* those whose turns one of N-1's has, and no other of either */
        FiPart *q = &n->parts[i]; int one = -1, many = 0;
        if (q->owned) {   /* itself (drawn twice, the first with the first); farther than TELEPORT it was put there at once */
            int k = head[PART_HASH(q)];
            while (k >= 0 && !(p->parts[k].owned && p->parts[k].id == q->id && p->parts[k].tex == q->tex && by[k] < 0)) k = p->parts[k].next;
            if (k < 0) continue;
            const V4 *a = part_rows(n, q), *b = part_rows(p, &p->parts[k]);
            by[k] = i;
            const float x = a[4].x - b[4].x, y = a[4].y - b[4].y, z = a[4].z - b[4].z;
            if (x * x + y * y + z * z < TELEPORT * TELEPORT) q->from = k;
            continue;
        }
        for (int k = head[PART_HASH(q)]; k >= 0; k = p->parts[k].next) if (p->parts[k].id == q->id && p->parts[k].tex == q->tex) { many++; one = k; }
        if (many != 1) continue;
        if (by[one] != -1) { if (by[one] >= 0) n->parts[by[one]].from = -1; by[one] = -2; continue; }   /* (two of N's) */
        if (part_distance(part_rows(n, q), part_rows(p, &p->parts[one]), &p->parts[one]) < 0.f) continue;
        by[one] = i; q->from = one;
    }
    for (int k = 0; k < p->npart; k++) if (by[k] == -2) by[k] = -1;
    for (int i = 0; i < n->npart; i++) {   /* the others: the likest */
        const FiPart *q = &n->parts[i]; if (q->from >= 0 || q->owned) continue;
        const V4 *a = part_rows(n, q);
        for (int k = 0; k < p->npart && nc < 40000; k++) {
            if (by[k] >= 0 || p->parts[k].tex != q->tex || p->parts[k].owned) continue;
            const float d = part_distance(a, part_rows(p, &p->parts[k]), &p->parts[k]);
            if (d < 0.f) continue;
            if (nc == capc) { const size_t cap = capc ? capc * 2 : 1024; FiCand *c = realloc(cand, cap * sizeof *c); if (!c) return; cand = c; capc = cap; }
            cand[nc++] = (FiCand){ i, k, d };
        }
    }
    if (nc > 1) qsort(cand, nc, sizeof *cand, cand_order);
    for (size_t c = 0; c < nc; c++) {
        const int i = cand[c].i, k = cand[c].k; FiPart *q = &n->parts[i];
        if (q->from >= 0 || by[k] >= 0) continue;
        int cross = 0;
        const FiDraw *d = &n->draws[q->draw];
        for (int s = 0; s < d->nparts && !cross; s++) {
            const int f = n->parts[d->part0 + s].from;
            cross = f >= 0 && p->parts[f].draw == p->parts[k].draw && (s < q->slot) != (p->parts[f].slot < p->parts[k].slot);
        }
        if (cross) continue;
        q->from = k; by[k] = i;
    }
    for (int i = 0; i < n->npart; i++) if (n->parts[i].from >= 0) { part_pair(n, p, i, n->parts[i].from); st_parts_paired++; }
}
static void match_frames(FiFrame *n, FiFrame *p) {
    if (n->capm < n->ndraw) { int *m = realloc(n->match, (size_t)n->ndraw * sizeof *m); if (!m) { n->ndraw = 0; return; } n->match = m; n->capm = n->ndraw; }
    static unsigned char *used; static int capu;
    static FiCand *cand; static size_t capc;
    for (int i = 0; i < n->ndraw; i++) n->match[i] = -1;
    draw_kinds(n); find_particles(n); cam_ok = 0;
    if (!p) {   /* no camera to go back to: what this slot's older frame left there moved the draws in a first picture after a hold, the
                   hearts and the energy gauge off their place or out of the view for it (2026-12-29) */
        cam_smooth = 0; n->back_ok = 0;
        for (int i = 0; i < n->ndraw; i++) n->draws[i].cam_here = n->draws[i].cam_second = 0;
        return;
    }
    find_camera(n, p); match_particles(n, p);
    if (no_camera()) cam_ok = cam_smooth = 0;   /* (found for PWR_FI_AWAY alone) */
    if (capu < p->ndraw) {
        unsigned char *u = realloc(used, (size_t)p->ndraw);
        if (!u) return;
        used = u; capu = p->ndraw;
    }
    memset(used, 0, (size_t)p->ndraw);
    size_t nc = 0;
    int j = 0;
    for (int i = 0; i < n->ndraw; i++) {   /* each draw's candidates (the window follows the nearest's place) */
        int best = -1; float best_d = 0.f;
        for (int k = j > 32 ? j - 32 : 0; k < p->ndraw && k < j + 64; k++) {
            if (memcmp(n->draws[i].key, p->draws[k].key, sizeof n->draws[i].key)) continue;
            /* the interface's draws alike (no depth test), as many as in N-1: each with the one at its place among them. By
               their values the timer's last digit, going from 389 to 388, was nearer the middle 8 than the 9 in its own
               place, and the pictures between drew it on its way from there (2026-12-13). (PWR_FI_2D_NEAREST=1: as before) */
            static int near2d = -1; if (near2d < 0) near2d = getenv("PWR_FI_2D_NEAREST") != NULL;
            if (!near2d && !n->draws[i].depth && n->draws[i].alike == p->draws[k].alike && n->draws[i].nth != p->draws[k].nth) continue;
            const float d = pair_distance(&n->draws[i], &p->draws[k]);
            if (nc == capc) {
                size_t cap = capc ? capc * 2 : 4096;
                FiCand *c = realloc(cand, cap * sizeof *c); if (!c) return;
                cand = c; capc = cap;
            }
            cand[nc++] = (FiCand){ i, k, d };
            if (best < 0 || d < best_d) { best = k; best_d = d; if (d == 0.f) break; }
        }
        if (best >= j) j = best + 1;
    }
    qsort(cand, nc, sizeof *cand, cand_order);
    for (size_t c = 0; c < nc; c++)
        if (n->match[cand[c].i] < 0 && !used[cand[c].k]) { n->match[cand[c].i] = cand[c].k; used[cand[c].k] = 1; }
    /* A draw left without a match: one of N-1's of the same mesh (shader, vertices, texture, target) whatever its indices'
       part. The ground is drawn by pieces of a mesh, a part of its indices each, and the part changes as the camera moves
       (a piece from 8050c6e0, 66 indices in one frame, 279 in another): unmatched, it was drawn as in N while the ground
       beside it was drawn between, and as the camera turned the sea showed through the cracks along the cliffs and
       across the grass (2026-12-09, the user's clip at 2:08 and 2:25 outside Link's house; ~6 such pieces a frame).
       Nearest first, as above. (PWR_FI_MATCH_PART=0: not, as before) */
    {
        static int part = -1; if (part < 0) { const char *e = getenv("PWR_FI_MATCH_PART"); part = !(e && *e == '0'); }
        nc = 0;
        for (int i = 0; i < n->ndraw && part; i++) {
            if (n->match[i] >= 0) continue;
            const uint32_t *ki = n->draws[i].key;
            for (int k = 0; k < p->ndraw; k++) {
                const uint32_t *kk = p->draws[k].key;
                if (used[k] || ki[0] != kk[0] || ki[1] != kk[1] || ki[4] != kk[4] || ki[5] != kk[5]) continue;
                if (nc == capc) {
                    size_t cap = capc ? capc * 2 : 4096;
                    FiCand *c = realloc(cand, cap * sizeof *c); if (!c) { nc = 0; break; }
                    cand = c; capc = cap;
                }
                cand[nc++] = (FiCand){ i, k, pair_distance(&n->draws[i], &p->draws[k]) };
            }
        }
        if (nc) {
            qsort(cand, nc, sizeof *cand, cand_order);
            for (size_t c = 0; c < nc; c++)
                if (n->match[cand[c].i] < 0 && !used[cand[c].k]) { n->match[cand[c].i] = cand[c].k; used[cand[c].k] = 1; g_fi_part_count++; }
        }
    }
    /* A pair far out of line with the other pairs of its kind is none: A Link Between Worlds' castle braziers throw up
       flakes of fire, each its own draw alike to the rest, and one new at one brazier was paired with one gone at the
       other, the last left: drawn halfway between the two in the pictures between, a flame flitting across the wall
       between them (2026-12-09, the user's clip at 1:18). Its distance more than 4 times the median of the others
       alike (and over 1): drawn as in N. (PWR_FI_MATCH_FAR=1: kept, as before)
       Measured over the vectors every one of them and their matches set (their own transforms), never over what one of
       them sets alone: the first of a run of alike draws sets the camera's and the lights' vectors too, the rest only
       their own, so as the camera panned the first changed far more than the rest, was drawn as in N while the ground
       beside it was drawn between, and the sea showed through the cracks between them (2026-12-09, the user's clip at
       2:08, outside Link's house). And by their moves alone (the rows' last parts), not their turns: Link's parts alike
       (one mesh, two places) turn apart as he swings the sword, one fast, and it was drawn as in N, out of step with
       the rest of him. (PWR_FI_FAR_MODE=old: as 0.1.0i, each pair over what it set; =full: all four parts; tests) */
    {
        static int keep_far = -1, far_mode = 0;
        if (keep_far < 0) { keep_far = getenv("PWR_FI_MATCH_FAR") != NULL; const char *e = getenv("PWR_FI_FAR_MODE"); far_mode = !e ? 0 : !strcmp(e, "old") ? 2 : !strcmp(e, "full") ? 1 : 0; }
        static float *dist; static int capd2;
        if (!keep_far && n->ndraw > 1) {
            if (capd2 < n->ndraw) { float *d2 = realloc(dist, (size_t)n->ndraw * sizeof *d2); if (d2) { dist = d2; capd2 = n->ndraw; } }
            if (capd2 >= n->ndraw) {
                for (int i = 0; i < n->ndraw; i++) dist[i] = n->match[i] >= 0 ? cf_distance_own(&n->draws[i], &p->draws[n->match[i]]) : -1.f;
                float others[64]; int ko[64];
                for (int i = 0; i < n->ndraw; i++) {
                    if (n->match[i] < 0 || !(dist[i] > 1.f)) continue;
                    if (cam_ok && n->draws[i].cam_here && p->draws[n->match[i]].cam_here) {   /* in the world: told by how far it went itself */
                        const FiDraw *m = &p->draws[n->match[i]];
                        if (n->draws[i].alike > 1 && world_distance(&n->draws[i], m) > 250.f * WORLD) { g_fi_far_count++; used[n->match[i]] = 0; n->match[i] = -1; dist[i] = -1.f; }
                        continue;
                    }
                    int no = 0;
                    for (int k = 0; k < n->ndraw && no < 64; k++)
                        if (k != i && n->match[k] >= 0 && !memcmp(n->draws[i].key, n->draws[k].key, sizeof n->draws[i].key)) ko[no++] = k;
                    if (!no) continue;
                    uint32_t mask[3];
                    for (int w = 0; w < 3; w++) {
                        mask[w] = n->draws[i].own[w] & p->draws[n->match[i]].own[w];
                        for (int a = 0; a < no; a++) mask[w] &= n->draws[ko[a]].own[w] & p->draws[n->match[ko[a]]].own[w];
                    }
                    if (far_mode == 2) mask[0] = mask[1] = mask[2] = ~0u;
                    if (!(mask[0] | mask[1] | mask[2])) continue;   /* (nothing all of them set: not to be told) */
                    const float di = far_mode == 2 ? dist[i] : cf_distance_mask(&n->draws[i], &p->draws[n->match[i]], mask, far_mode == 0);
                    if (!(di > 1.f)) continue;
                    for (int a = 0; a < no; a++) others[a] = far_mode == 2 ? dist[ko[a]] : cf_distance_mask(&n->draws[ko[a]], &p->draws[n->match[ko[a]]], mask, far_mode == 0);
                    for (int a = 1; a < no; a++) { const float v = others[a]; int b = a - 1; while (b >= 0 && others[b] > v) { others[b + 1] = others[b]; b--; } others[b + 1] = v; }
                    const float median = others[(no - 1) / 2];
                    if (di > 4.f * median) {
                        static int told;
                        g_fi_far_count++;
                        if (told < 3) { told++; fprintf(stderr, "fi: a draw paired far out of line with %d alike (%.3g against %.3g over %d vectors all set): drawn as in N\n", no, di, median,
                                                        __builtin_popcount(mask[0]) + __builtin_popcount(mask[1]) + __builtin_popcount(mask[2])); }
                        used[n->match[i]] = 0; n->match[i] = -1; dist[i] = -1.f;   /* (no longer one of the pairs) */
                    }
                }
            }
        }
    }
    for (int i = 0; i < n->ndraw; i++) {   /* each draw's change since its match (the next frame's jumps are judged by it) */
        FiDraw *d = &n->draws[i];
        d->has_d = n->match[i] >= 0; d->cam_row = 0;
        if (d->has_d) {
            const V4 *a = p->draws[n->match[i]].cf;
            for (int r = 0; r < 96; r++) {
                d->dcf[r].x = d->cf[r].x - a[r].x; d->dcf[r].y = d->cf[r].y - a[r].y;
                d->dcf[r].z = d->cf[r].z - a[r].z; d->dcf[r].w = d->cf[r].w - a[r].w;
            }
            if (cam_smooth && d->cam_here) {   /* the camera's rows as it moved: within 2% of their size, and 100 of its move */
                int as = 1;
                for (int r = 0; r < 3 && as; r++) {
                    double q[4], off = 0, size = 0; moved_row(&a[ROW_CAM], r, q);
                    for (int c = 0; c < 3; c++) { off += fabs((&d->cf[ROW_CAM + r].x)[c] - q[c]); size += fabs(q[c]); }
                    as = off <= .02 * size + 1e-9 && fabs(d->cf[ROW_CAM + r].w - q[3]) < 100.0 * WORLD;
                }
                d->cam_row = as;
            }
        }
    }
    {   /* PWR_FI_DRAWLOG=<first>-<last> (with PWR_FI_TRACE=<s>): those draws' matches in N-1, the others alike there and
           their distances, and the uniforms that changed (a test) */
        static int lo = -2, hi, cnt;
        if (lo == -2) { const char *e = getenv("PWR_FI_DRAWLOG"); lo = -1; if (e) { lo = atoi(e); const char *d = strchr(e, '-'); hi = d ? atoi(d + 1) : lo; } }
        if (lo >= 0 && fi_trace(&cnt, 400)) for (int i = lo; i <= hi && i < n->ndraw; i++) {
            const FiDraw *d = &n->draws[i];
            fprintf(stderr, "fi draw %d of %d, key %x %x %x %x %x %x: ", i, n->ndraw, d->key[0], d->key[1], d->key[2], d->key[3], d->key[4], d->key[5]);
            if (n->match[i] < 0) fprintf(stderr, "unmatched");
            else fprintf(stderr, "<- %d (distance %g)", n->match[i], cf_distance(d->cf, p->draws[n->match[i]].cf));
            fprintf(stderr, "; own rows");
            for (int r = 0; r < 96;) {
                if (!(d->own[r >> 5] >> (r & 31) & 1)) { r++; continue; }
                int e = r; while (e + 1 < 96 && (d->own[(e + 1) >> 5] >> ((e + 1) & 31) & 1)) e++;
                fprintf(stderr, " c%d-%d", r, e); r = e + 1;
            }
            if (n->match[i] >= 0) {
                const FiDraw *m = &p->draws[n->match[i]];
                fprintf(stderr, "; its match's own rows");
                for (int r = 0; r < 96;) {
                    if (!(m->own[r >> 5] >> (r & 31) & 1)) { r++; continue; }
                    int e = r; while (e + 1 < 96 && (m->own[(e + 1) >> 5] >> ((e + 1) & 31) & 1)) e++;
                    fprintf(stderr, " c%d-%d", r, e); r = e + 1;
                }
            }
            fprintf(stderr, "; places:");
            for (int r = 35; r < 96; r += 9) fprintf(stderr, " c%d (%g %g %g)", r, d->cf[r].x, d->cf[r].y, d->cf[r].z);
            fprintf(stderr, "; alike in N-1:");
            for (int k = 0; k < p->ndraw; k++) if (!memcmp(d->key, p->draws[k].key, sizeof d->key)) fprintf(stderr, " %d (%g)", k, cf_distance(d->cf, p->draws[k].cf));
            if (n->match[i] >= 0) {
                const V4 *a = p->draws[n->match[i]].cf;
                for (int r = 0; r < 96; r++)
                    if (memcmp(&a[r], &d->cf[r], sizeof a[r])) fprintf(stderr, " c%d (%g %g %g %g)->(%g %g %g %g)", r, a[r].x, a[r].y, a[r].z, a[r].w, d->cf[r].x, d->cf[r].y, d->cf[r].z, d->cf[r].w);
            }
            fputc('\n', stderr);
        }
    }
    {   /* PWR_FI_SHOW=<shader hex, or ffff for all> (with PWR_FI_TRACE=<s>): that shader's draws in the first 40 frames from then on, their values (a test) */
        static long want = -1; static int cnt; if (want < 0) { const char *e = getenv("PWR_FI_SHOW"); want = e ? strtol(e, NULL, 16) : 0; }
        if (want && fi_trace(&cnt, 40)) for (int i = 0; i < n->ndraw; i++) {
            const FiDraw *d = &n->draws[i]; if (want != 0xffff && d->key[0] != (uint32_t)want) continue;
            fprintf(stderr, "fi show: frame %u draw %d <- %d vertices %08x indices %08x count %u texture %08x depth %d own %08x %08x %08x:", st_frames, i, n->match[i], d->key[1], d->key[2], d->key[3], d->key[4], d->depth, d->own[0], d->own[1], d->own[2]);
            for (int r = 0; r < 96; r++) fprintf(stderr, " c%d (%g %g %g %g)", r, d->cf[r].x, d->cf[r].y, d->cf[r].z, d->cf[r].w);
            fputc('\n', stderr);
        }
    }
    if (p) {   /* the same draws with the same uniforms: the frame before drawn again (fi_stats) */
        int same = n->ndraw == p->ndraw && n->ndraw > 0;
        for (int i = 0; same && i < n->ndraw; i++)
            same = n->match[i] >= 0 && !memcmp(n->draws[i].cf, p->draws[n->match[i]].cf, sizeof n->draws[i].cf);
        st_frames++; st_repeats += (unsigned)same;
    }
}

/* gsp.c, after a display transfer the game sent ran: the top screen's left eye (eye 0: pica.c pica_top_eye), the end of
   the frame's recording; its right eye (1), or the touch screen (out_dim's height 320): the frame's end. Behind, the game
   leaves the touch screen out of every other frame, and such a frame was never recorded: its picture was missing from the
   pictures between, the motion stopped and jumped (#6, 2026-12-12). So the recording begins after the right eye already;
   the touch screen's first draw, when it comes first, stops it (fi_draw_pre) until its picture is sent out. */
void fi_note_transfer(uint32_t out_dim, int eye) {
    if (!on || g_fi_replaying) return;
    static int old = -1; if (old < 0) old = getenv("PWR_EYES_BY_TOUCH") != NULL;   /* (A/B: pica.c) */
    const uint32_t h = out_dim >> 16;
    if (h == 400 && eye == 0 && phase == 1) {
        pthread_mutex_lock(&L);
        FiFrame *f = &frames[rec_i];
        f->whole = f->ncmd > 0 && f->ndraw > 0;
        f->ok = f->ncmd > 0 && !rec_held && !loading_now;
        const FiFrame *before = last_i >= 0 && (frames[last_i].ok || (frames[last_i].whole && !old_hold())) ? &frames[last_i] : NULL;
        after_right = 0;
        if (f->ndraw) { memcpy(last_rec, f->draws[f->ndraw - 1].cf, sizeof last_rec); last_rec_ok = 1; }
        { extern int albw_overlay_menu_shown(void); f->menu = albw_overlay_menu_shown(); }
        { extern int pica_overlay_hud_shown(void); f->hud = pica_overlay_hud_shown(); }
        { extern unsigned g_gsp_top_frames; f->seq = g_gsp_top_frames; }
        f->done = now_s();
        f->anchor = f->done;
        if (before) {   /* the time between the game's frames, smoothed (1/60 s in play) */
            const double gap = f->done - before->done;
            if (gap > 1.0 / 400 && gap < 0.1) period = period * 0.9 + gap * 0.1;
            /* A frame is done when the GPU has drawn it, a millisecond or two later or sooner with its work: the moments
               counted from that moved each frame, the pictures' steps uneven (a pan's 10.3 px came as 9.9 to 11.1 in a
               rhythm, 2026-12-06, the user's clip). They count from a steady timeline instead: one period after the frame
               before's place, drawn a tenth of the way toward the frame's own time, half the way when the frame came
               late (else the pictures reached its end before the next and repeated it); a frame a half period off
               starts the timeline again (a pause, a load) */
            const double pred = before->anchor + period, err = f->done - pred;
            f->anchor = fabs(err) < period * 0.5 ? pred + err * (err > period * 0.1 ? 0.5 : 0.1) : f->done;
        }
        match_frames(f, (FiFrame *)before);
        if (!f->ok && f->whole && before && cur_i >= 0 && frames[cur_i].ok && going_on < 2) {   /* not to be run again (fi_hold): N goes on toward it */
            match_frames(&frames[cur_i], f);
            prev_i = rec_i; going_on++; st_going++;
        } else {
            prev_i = last_i; cur_i = rec_i; going_on = 0;
        }
        last_i = rec_i;
        for (int k = 0; k < 3; k++) if (k != cur_i && k != prev_i) { rec_i = k; break; }
        hold_note("frame");
        pthread_mutex_unlock(&L);
        phase = 2;
    } else if (h == 320) {
        phase = 0; after_right = 0;
    } else if (h == 400 && eye == 1 && !old) {
        phase = 0; after_right = 1;
    }
}

/* pica.c, before each draw: kept while recording; while running N again, its uniforms moved toward N-1's */
static int draw_key(uint32_t key[6]) {
    extern uint32_t pica_regs[];
    key[0] = pica_regs[0x2BA] & 0xffff; key[1] = pica_regs[0x203]; key[2] = pica_regs[0x227];
    /* (its texture only where one is on: a shadow's volume has none, and the one left from the draw before it, which is
       another as things come into the view, kept it from its own in the frame before) */
    key[3] = pica_regs[0x228]; key[4] = (pica_regs[0x080] & 7) ? pica_regs[0x085] : 0; key[5] = pica_regs[0x11D];
    return 1;
}
/* PWR_FI_VBCHECK=<first>-<last>: those draws' index and vertex buffers hashed as recorded and again as run again, a
   difference logged (the game writing its next frame's there meanwhile; a test). PWR_FI_VBCHECK_PLACE=1: only the draws read
   where they are (not from a copy), their first 1,500 indices and 8 KB of vertices (at play's speed) */
static unsigned vb_same, vb_diff;   /* of the picture being made (told by fi_replay_end when more than a tenth and 20 changed) */
static int vb_place(void) { static int p = -1; if (p < 0) p = getenv("PWR_FI_VBCHECK_PLACE") != NULL; return p; }
static int vb_lo = -2, vb_hi;
static uint32_t vb_hash(uint32_t *ibh) {
    extern uint32_t pica_regs[];
    const uint32_t base = (pica_regs[0x200] & 0x1fffffffu) << 3, ib = pica_regs[0x227], all = pica_regs[0x228], cnt = vb_place() && all > 1500 ? 1500 : all;
    const uint32_t iva = pa_to_va(base + (ib & 0x0fffffffu));
    uint32_t h = 2166136261u, top = 0;
    *ibh = 0;
    if (!iva || cnt > 65536) return 0;
    for (uint32_t k = 0; k < cnt; k++) { const uint32_t v = (ib >> 31) ? rd16(iva + 2 * k) : rd8(iva + k); if (v > top) top = v; h = (h ^ v) * 16777619u; }
    *ibh = h;
    const uint32_t vva = pa_to_va(base + (pica_regs[0x203] & 0x0fffffffu)), stride = (pica_regs[0x205] >> 16) & 0xff;
    uint32_t hv = 2166136261u;
    if (vva && stride) for (uint32_t k = 0; k < (top + 1) * stride && k < (vb_place() ? 0x2000u : 0x40000u); k++) hv = (hv ^ rd8(vva + k)) * 16777619u;
    return hv;
}
/* A draw's vertex and index buffers in the linear heap (what the CPU writes) copied to at_pa (room bytes there): its
   loaders' and indices' offsets from at_pa in loff[] and *ioff (loaders it does not use keep theirs). The bytes taken in
   *used; 0 when there is nothing to copy, a buffer is elsewhere (VRAM), or it does not fit (over 256 KB: the course's own
   meshes, which do not change). frame_interp.c's runs again and pica.c's touch screen replays draw from such copies. */
static uint32_t copy_still_gen; static int copy_still, copy_no_room;   /* (vtx_copy) */
int pica_buffers_copy(int indexed, uint32_t at_pa, uint32_t room, uint32_t *used, uint32_t loff[12], uint32_t *ioff) {
    extern uint32_t pica_regs[];
    const uint32_t still_gen = copy_still_gen;
    copy_still_gen = 0; copy_still = copy_no_room = 0;
    *used = 0;
    const uint32_t base = (pica_regs[0x200] & 0x1fffffffu) << 3, cnt = pica_regs[0x228], ib = pica_regs[0x227];
    if (!cnt || cnt > 65536) return 0;
    uint32_t top = 0, ilen = 0;
    if (indexed) {
        const uint32_t ipa = base + (ib & 0x0fffffffu), iva = pa_to_va(ipa);
        ilen = cnt << (ib >> 31);
        if (!iva || ipa < 0x20000000u || ipa + ilen > 0x28000000u) return 0;
        for (uint32_t k = 0; k < cnt; k++) { const uint32_t v = (ib >> 31) ? rd16(iva + 2 * k) : rd8(iva + k); if (v > top) top = v; }
    } else top = pica_regs[0x22A] + cnt - 1;
    uint32_t lpa[12], llen[12], total = (ilen + 15) & ~15u;
    for (int l = 0; l < 12; l++) {
        const uint32_t ch = pica_regs[0x205 + 3 * l], stride = (ch >> 16) & 0xff;
        lpa[l] = llen[l] = 0;
        if (!(ch >> 28) || !stride) continue;
        lpa[l] = base + (pica_regs[0x203 + 3 * l] & 0x0fffffffu); llen[l] = (top + 1) * stride;
        if (lpa[l] < 0x20000000u || lpa[l] + llen[l] > 0x28000000u) return 0;
        total += (llen[l] + 15) & ~15u;
    }
    if (total > 0x40000u) return 0;
    if (still_gen) {   /* (none of its pages written by the game since then: no copy) */
        int w = ilen && rt_mem_game_written_since(pa_to_va(base + (ib & 0x0fffffffu)), pa_to_va(base + (ib & 0x0fffffffu)) + ilen, still_gen);
        for (int l = 0; l < 12 && !w; l++) w = llen[l] && rt_mem_game_written_since(pa_to_va(lpa[l]), pa_to_va(lpa[l]) + llen[l], still_gen);
        if (!w) { copy_still = 1; return 0; }
    }
    if (total > room) { copy_no_room = 1; return 0; }
    const uint32_t at_va = pa_to_va(at_pa);
    if (!at_va) return 0;
    uint32_t pos = 0;
    *ioff = 0;
    if (indexed) { memcpy(g_mem + at_va, g_mem + pa_to_va(base + (ib & 0x0fffffffu)), ilen); pos = (ilen + 15) & ~15u; }
    for (int l = 0; l < 12; l++) {
        loff[l] = pica_regs[0x203 + 3 * l] & 0x0fffffffu;
        if (!llen[l]) continue;
        memcpy(g_mem + at_va + pos, g_mem + pa_to_va(lpa[l]), llen[l]);
        loff[l] = pos; pos += (llen[l] + 15) & ~15u;
    }
    *used = total;
    return 1;
}
/* A draw's vertex and index buffers in the linear heap, copied into the frame's area (FI_VTX_PA): a run again draws from
   the copy. The game builds its next frame's effects in the same buffers while a frame is run again (13,476 of 30,500
   such draws of 1-1's effects found theirs changed, 2026-12-06), so the pictures between drew the effects from the next
   frame's vertices, part written, with this frame's uniforms. Buffers in VRAM, and draws over 256 KB (the course's own
   meshes, which do not change), are read where they are.
   So are those the game has not written for VTX_STILL frames (it tells of its writes: runtime.c). They took the area (512 KB a
   frame) first, and the draws after them, those of the effects among them, found it full: of the draws without a copy 4 of 100 on
   the road and 1 at Lorule Castle were drawn from changed buffers. (2026-12-30; PWR_FI_COPY_ALL=1: all copied, as before) */
#define VTX_STILL 8
static uint32_t still_gens[VTX_STILL]; static unsigned still_n;   /* the writes' generation at each of the last frames' starts */
static unsigned st_vstill;
static unsigned st_moved;   /* pictures drawn from a newer pair of frames than they were asked for (fi_replay_begin) */
static void vtx_frame(void) { still_gens[still_n++ % VTX_STILL] = rt_mem_gen(); }
static int vtx_copy(FiFrame *f, int slot, FiDraw *d, int indexed) {
    d->vbase = 0;
    static int off_ = -1; if (off_ < 0) off_ = getenv("PWR_FI_NO_VCOPY") != NULL;
    if (off_) return 0;
    const uint32_t at = FI_VTX_PA + (uint32_t)slot * FI_VTX_AREA + f->vused;
    uint32_t used;
    static int all_ = -1; if (all_ < 0) all_ = getenv("PWR_FI_COPY_ALL") != NULL;
    copy_still_gen = all_ || still_n < VTX_STILL ? 0 : still_gens[still_n % VTX_STILL];
    if (!pica_buffers_copy(indexed, at, FI_VTX_AREA - f->vused, &used, d->voff, &d->ioff)) {
        st_vfull += copy_no_room; st_vstill += copy_still;
        return 0;
    }
    f->vused += used;
    d->vbase = at;
    st_vcopy += used; st_vcopies++;
    return 1;
}
static const char *er_what;   /* (PWR_FI_ERR) */
static const V4 *part_before(const FiFrame *n, const FiFrame *p, int i, int s);
static unsigned st_stood, st_stood_pics, stood_seen = ~0u;
static uint32_t vsaved[14]; static int vredirected;   /* a run again's draw: its buffer registers as the list set them */
const uint32_t *fi_draw_buffers(void) { return vredirected ? vsaved : NULL; }   /* (0x200, 0x227, 0x203 + 3 l; NULL: the draw's own registers hold them) */
/* PWR_FI_WHY=<s>[,<pictures>] (a test): from that time on the test clock, every draw of that many pictures (2) with its
   key, its depth, stencil and write bits, its match and what was done with it */
static void fi_why(const FiFrame *n, const FiFrame *p, int i, const char *what) {
    er_what = what;
    static double from = -2, t0; static int left = 2; static unsigned pic, shown;
    if (from == -2) { const char *e = getenv("PWR_FI_WHY"), *c = e ? strchr(e, ',') : NULL; from = e ? atof(e) : -1; if (c) left = atoi(c + 1); t0 = now_s(); }
    if (from < 0 || left <= 0) return;
    extern double albw_test_clock(double t0); extern uint32_t pica_regs[];
    if (albw_test_clock(t0) < from) return;
    if (pic != g_fi_pictures) { if (shown) left--; if (left <= 0) return; pic = g_fi_pictures; shown = 1; fprintf(stderr, "fi why: picture %u at %.3f, %d draws (the frame before %d); the camera %s, %d of %d agree, back by %.1f %.1f %.1f\n", pic, fi_t, n->ndraw, p->ndraw, n->back_ok ? "known" : "not known", n->votes, n->voters, n->back.m[0][3], n->back.m[1][3], n->back.m[2][3]); }
    const FiDraw *d = &n->draws[i]; const int m = n->match[i];
    fprintf(stderr, "fi why %d: key %x %x %x %x %x, 107 %04x 105 %08x, match %d (%.4g): %s\n", i, d->key[0], d->key[1], d->key[2], d->key[3], d->key[4], pica_regs[0x107] & 0xffff, pica_regs[0x105],
            m, m >= 0 && m < p->ndraw ? cf_distance_own(d, &p->draws[m]) : -1.f, what);
}
/* PWR_FI_ERR=<from s>,<seconds> (a test): for that long, a dozen vertices of every draw of the pictures between are put through the
   vertex shader with the frame before's values, with this frame's and with the picture's: how far the draw is from where it would be on
   its way between the two frames, and how far it goes in one, in pixels of a 2160-line view of the 3DS's framing; a table by
   shader, texture and what was done with it, the worst first. The draws without a pair are measured against the camera alone. */
static struct { uint32_t shader, tex, n, held[3], far; const char *what; double err, worst, move, x, y; uint32_t quads; } er_t[1024]; static int er_n;
static uint32_t er_held[3]; static int er_on; static unsigned er_pics, er_seen = ~0u, er_draws;
static double er_sum, er_from = -2, er_to; static int er_indexed;
static struct { uint32_t shader, tex, n; int row; V4 a, b; } er_h[512]; static int er_hn;   /* the vectors held, by shader, texture and row, each with its last example */
static void er_hold(const FiDraw *d, int r, const V4 *a, const V4 *b) {
    er_held[r >> 5] |= 1u << (r & 31);
    int e = 0; while (e < er_hn && !(er_h[e].shader == d->key[0] && er_h[e].tex == d->key[4] && er_h[e].row == r)) e++;
    if (e == er_hn) { if (er_hn == 512) return; er_hn++; er_h[e].shader = d->key[0]; er_h[e].tex = d->key[4]; er_h[e].row = r; }
    er_h[e].n++; er_h[e].a = *a; er_h[e].b = *b;
}
static void er_vertex(const uint32_t *idx, int n, V4 *out) { extern void pica_vertex_at(uint32_t index, V4 *pos); for (int i = 0; i < n; i++) pica_vertex_at(idx[i], &out[i]); }
static int er_moment(void) {
    static double t0; static int said;
    if (er_from == -2) { const char *e = getenv("PWR_FI_ERR"), *c = e ? strchr(e, ',') : NULL; er_from = e ? atof(e) : -1; er_to = er_from + (c ? atof(c + 1) : 2); t0 = now_s(); }
    if (er_from < 0) return 0;
    extern double albw_test_clock(double t0);
    const double t = albw_test_clock(t0);
    if (t < er_from || said) return 0;
    if (t < er_to) return 1;
    said = 1;
    for (int a = 0; a < er_n; a++) for (int b = a + 1; b < er_n; b++) if (er_t[b].err > er_t[a].err) { typeof(er_t[0]) x = er_t[a]; er_t[a] = er_t[b]; er_t[b] = x; }
    fprintf(stderr, "fi err: %u pictures, %u draws measured, %.0f pixels off in all, %.1f a picture\n", er_pics, er_draws, er_sum, er_pics ? er_sum / er_pics : 0.0);
    for (int a = 0; a < er_n && a < 160; a++)
        fprintf(stderr, "fi err: shader %x texture %x: %.2f a picture (%.1f draws, %.2f px each, the worst %.1f, moving %.2f a frame), up to %u quads, near %.0f %.0f, held %08x %08x %08x: %s\n", er_t[a].shader, er_t[a].tex, er_t[a].err / er_pics,
                (double)er_t[a].n / er_pics, er_t[a].err / er_t[a].n, er_t[a].worst, er_t[a].move / er_t[a].n, er_t[a].quads, er_t[a].x / er_t[a].n, er_t[a].y / er_t[a].n, er_t[a].held[0], er_t[a].held[1], er_t[a].held[2], er_t[a].what);
    for (int a = 0; a < er_hn; a++) fprintf(stderr, "fi held: shader %x texture %x c%d, %u times: (%g %g %g %g) -> (%g %g %g %g)\n", er_h[a].shader, er_h[a].tex, er_h[a].row, er_h[a].n, er_h[a].a.x, er_h[a].a.y, er_h[a].a.z, er_h[a].a.w, er_h[a].b.x, er_h[a].b.y, er_h[a].b.z, er_h[a].b.w);
    return 0;
}
static void camera_rows(const FiFrame *n, const V4 now[3], V4 out[3]);
static void fi_err(const FiFrame *n, const FiFrame *p, int i, int indexed) {
    extern uint32_t pica_regs[];
    if (i >= n->ndraw || !er_what) return;
    const FiDraw *d = &n->draws[i]; const int m = n->match[i] >= 0 && n->match[i] < p->ndraw ? n->match[i] : -1;
    const uint32_t base = (pica_regs[0x200] & 0x1fffffffu) << 3, ib = pica_regs[0x227], cnt = pica_regs[0x228];
    const uint32_t iva = indexed ? pa_to_va(base + (ib & 0x0fffffffu)) : 0;
    if (!cnt || cnt > 65536 || (indexed && !iva)) return;
    uint32_t idx[12]; int ni = 0;
    for (int k = 0; k < 12; k++) { const uint32_t at = (uint32_t)((uint64_t)cnt * (uint32_t)k / 12); idx[ni++] = !indexed ? pica_regs[0x22A] + at : (ib >> 31) ? rd16(iva + 2 * at) : rd8(iva + at); }
    V4 now[96], A[12], B[12], C[12]; memcpy(now, pica_vs_cf, sizeof now);
    er_vertex(idx, ni, C);
    memcpy(pica_vs_cf, d->cf, sizeof now); er_vertex(idx, ni, B);
    if (d->nall && n->back_ok) {   /* the effects: each particle against itself (nall: with PWR_FI_NO_PARTICLES=1 too) */
        const double t = fi_t; fi_t = 0; V4 r[3];
        if (d->cam_here) { camera_rows(n, &d->cf[ROW_CAM], r); memcpy(&pica_vs_cf[ROW_CAM], r, sizeof r); }
        if (d->cam_second) { camera_rows(n, &d->cf[ROW_SECOND], r); memcpy(&pica_vs_cf[ROW_SECOND], r, sizeof r); }
        fi_t = t;
        for (int s = 0; s < d->nall; s++) { const V4 *b = part_before(n, p, i, s); if (b) memcpy(&pica_vs_cf[PART_ROW + PART_STEP * s], b, PART_STEP * sizeof *b); }
        er_vertex(idx, ni, A);
    } else if (m >= 0) {
        const FiDraw *e = &p->draws[m]; uint32_t keep[14]; int moved = 0;
        if (d->vbase && e->vbase && d->key[3] == e->key[3]) {   /* (its vertices of that frame: made by the processor, some of them) */
            keep[0] = pica_regs[0x200]; keep[1] = pica_regs[0x227]; for (int l = 0; l < 12; l++) keep[2 + l] = pica_regs[0x203 + 3 * l];
            pica_regs[0x200] = (keep[0] & ~0x1fffffffu) | (e->vbase >> 3); if (indexed) pica_regs[0x227] = (keep[1] & 0xf0000000u) | e->ioff;
            for (int l = 0; l < 12; l++) pica_regs[0x203 + 3 * l] = (keep[2 + l] & 0xf0000000u) | e->voff[l];
            moved = 1;
        }
        memcpy(pica_vs_cf, e->cf, sizeof now); er_vertex(idx, ni, A);
        if (moved) { pica_regs[0x200] = keep[0]; pica_regs[0x227] = keep[1]; for (int l = 0; l < 12; l++) pica_regs[0x203 + 3 * l] = keep[2 + l]; }
    } else {   /* no pair: as if it had stood there in the frame before */
        const double t = fi_t; fi_t = 0;
        if (n->back_ok && d->cam_here) { V4 r[3]; camera_rows(n, &d->cf[ROW_CAM], r); memcpy(&pica_vs_cf[ROW_CAM], r, sizeof r); }
        if (n->back_ok && d->cam_second) { V4 r[3]; camera_rows(n, &d->cf[ROW_SECOND], r); memcpy(&pica_vs_cf[ROW_SECOND], r, sizeof r); }
        fi_t = t; er_vertex(idx, ni, A);
    }
    memcpy(pica_vs_cf, now, sizeof now);
    double err = 0, move = 0, mx = 0, my = 0; int seen = 0;
    for (int k = 0; k < ni; k++) {
        if (!(A[k].w > 1e-4f) || !(B[k].w > 1e-4f) || !(C[k].w > 1e-4f)) continue;
        const double ax = -A[k].y / A[k].w * 1800, ay = A[k].x / A[k].w * 1080, bx = -B[k].y / B[k].w * 1800, by = B[k].x / B[k].w * 1080, cx = -C[k].y / C[k].w * 1800, cy = C[k].x / C[k].w * 1080;
        if (!isfinite(ax + ay + bx + by + cx + cy) || fabs(bx) > 2600 || fabs(by) > 1100) continue;   /* (out of the view) */
        const double ex = ax + (bx - ax) * fi_t, ey = ay + (by - ay) * fi_t;
        err += hypot(cx - ex, cy - ey); move += hypot(bx - ax, by - ay); mx += bx; my += by; seen++;
    }
    if (!seen) return;
    err /= seen; move /= seen; mx /= seen; my /= seen;
    if (er_seen != g_fi_pictures) { er_seen = g_fi_pictures; er_pics++; }
    er_draws++; er_sum += err;
    static int far_n;
    if (err > 20 && d->nall && far_n < 60) {   /* (a particle far off: what of it changed) */
        far_n++;
        fprintf(stderr, "fi err far: draw %d texture %x, %.1f px at %.2f, moving %.1f:", i, d->key[4], err, fi_t, move);
        for (int s = 0; s < d->nall && s < 3; s++) {
            const V4 *b = &d->cf[PART_ROW + PART_STEP * s], *a = part_before(n, p, i, s);
            if (!a) { fprintf(stderr, " [%d new]", s); continue; }
            float mat = 0; for (int r = 7; r < 10; r++) mat += fabsf(a[r].x - b[r].x) + fabsf(a[r].y - b[r].y) + fabsf(a[r].z - b[r].z);
            fprintf(stderr, " [%d moved %.1f %.1f %.1f, size %.2f %.2f to %.2f %.2f, turned %.2f, turns %.2f %.2f %.2f, way %.2f %.2f %.2f to %.2f %.2f %.2f, matrix %.2f by %.1f %.1f %.1f]", s,
                    b[4].x - a[4].x, b[4].y - a[4].y, b[4].z - a[4].z, a[1].x, a[1].y, b[1].x, b[1].y, b[1].w - a[1].w, b[6].x - a[6].x, b[6].y - a[6].y, b[6].z - a[6].z,
                    a[5].x, a[5].y, a[5].z, b[5].x, b[5].y, b[5].z, mat, b[7].w - a[7].w, b[8].w - a[8].w, b[9].w - a[9].w);
        }
        fputc('\n', stderr);
    }
    int e = 0; while (e < er_n && !(er_t[e].shader == d->key[0] && er_t[e].tex == d->key[4] && er_t[e].what == er_what)) e++;
    if (e == er_n) { if (er_n == 1024) return; er_n++; er_t[e].shader = d->key[0]; er_t[e].tex = d->key[4]; er_t[e].what = er_what; }
    er_t[e].n++; er_t[e].err += err; er_t[e].worst = fmax(er_t[e].worst, err); er_t[e].move += move; er_t[e].x += mx; er_t[e].y += my;
    if (cnt / 6 > er_t[e].quads) er_t[e].quads = cnt / 6;
    if (err > .05) for (int w = 0; w < 3; w++) er_t[e].held[w] |= er_held[w];
}
/* A draw of the world drawn as in N (new in the view, a batch of objects, a place it was put in at once): everything of it
   but the camera. As in N with the camera too, it stood still on the screen while the world moved past, and jumped when
   the next frame came: the flowers coming into the view as the camera turns, 75 pixels of 1280 at 120 FPS (3DNewLand #9). As if it
   had stood there in the frame before: its camera rows from there to N's. */
/* where draw i of a world that stands still is in this picture: its camera rows from a frame back to N's */
static void camera_rows(const FiFrame *n, const V4 now[3], V4 out[3]) {
    const double k = 1.0 - fi_t;
    for (int r = 0; r < 3; r++) for (int c = 0; c < 4; c++) {
        double q = n->back.m[r][0] * (&now[0].x)[c] + n->back.m[r][1] * (&now[1].x)[c] + n->back.m[r][2] * (&now[2].x)[c];
        if (c == 3) q += n->back.m[r][3];
        (&out[r].x)[c] = (float)((&now[r].x)[c] + (q - (&now[r].x)[c]) * k);
    }
}
/* PWR_FI_AWAY=1 (a test): the world's draws of the pictures between that are more than 25, 100 and 400 from where they
   would be standing still, the camera moving as it does (their own motion a frame is under 25, most of them) */
static unsigned aw_draws, aw_n[3], aw_pics, aw_pic_seen = ~0u, aw_bad, aw_bad_seen = ~0u;
static void fi_away(int i) {
    static int want = -1; if (want < 0) want = getenv("PWR_FI_AWAY") != NULL;
    if (!want || cur_i < 0) return;
    const FiFrame *n = &frames[cur_i];
    if (i >= n->ndraw || !n->back_ok || !(n->draws[i].cam_here | n->draws[i].cam_second)) return;
    V4 stand[3]; double off = 0;
    if (n->draws[i].cam_second) { camera_rows(n, &n->draws[i].cf[ROW_SECOND], stand); for (int r = 0; r < 3; r++) off += fabs(stand[r].w - pica_vs_cf[ROW_SECOND + r].w); }
    if (n->draws[i].cam_here) {
        double o = 0;
        camera_rows(n, &n->draws[i].cf[ROW_CAM], stand); for (int r = 0; r < 3; r++) o += fabs(stand[r].w - pica_vs_cf[ROW_CAM + r].w);
        off = fmax(off, o);
    }
    if (n->draws[i].cam_here && n->draws[i].placed) for (int r = ROW_PLACE; r < ROW_PLACE + 3; r++) off += fabs(n->draws[i].cf[r].w - pica_vs_cf[r].w);
    if (aw_pic_seen != g_fi_pictures) { aw_pic_seen = g_fi_pictures; aw_pics++; }
    off /= WORLD;   /* (as Super Mario 3D Land's units) */
    aw_draws++; aw_n[0] += off > 25; aw_n[1] += off > 100; aw_n[2] += off > 400;
    if (off > 25 && aw_bad_seen != g_fi_pictures) { aw_bad_seen = g_fi_pictures; aw_bad++; }
    static int lg = -1, told; if (lg < 0) { const char *e = getenv("PWR_FI_AWAY"); lg = e ? atoi(e) : 0; }
    if (lg > 1 && off > 25 && told++ < lg) fprintf(stderr, "fi away: picture %u at %.2f draw %d, key %x %x %x %x %x, %.0f (match %d)\n", g_fi_pictures, fi_t, i, n->draws[i].key[0], n->draws[i].key[1],
                                                   n->draws[i].key[2], n->draws[i].key[3], n->draws[i].key[4], off, n->match[i]);
    if (lg > 1 && off > 25 && told < lg) for (int r = 0; r < 3; r++) fprintf(stderr, "fi away:   row %d N %.6g %.6g %.6g %.2f, N-1 (its match) %.2f, stands %.2f, drawn %.2f; place N %.1f drawn %.1f\n", r, n->draws[i].cf[3 + r].x, n->draws[i].cf[3 + r].y, n->draws[i].cf[3 + r].z, n->draws[i].cf[3 + r].w, prev_i >= 0 && n->match[i] >= 0 ? frames[prev_i].draws[n->match[i]].cf[3 + r].w : 0.f, stand[r].w, pica_vs_cf[3 + r].w, n->draws[i].cf[25 + r].w, pica_vs_cf[25 + r].w);
}
static void camera_only(const FiFrame *n, int i) {
    if (!n->back_ok || !(n->draws[i].cam_here | n->draws[i].cam_second) || no_camera()) return;
    V4 now[3];
    if (n->draws[i].cam_here) { for (int r = 0; r < 3; r++) { row_save(ROW_CAM + r); now[r] = saved_cf[ROW_CAM + r]; } camera_rows(n, now, &pica_vs_cf[ROW_CAM]); }
    if (n->draws[i].cam_second) { for (int r = 0; r < 3; r++) { row_save(ROW_SECOND + r); now[r] = saved_cf[ROW_SECOND + r]; } camera_rows(n, now, &pica_vs_cf[ROW_SECOND]); }
}
/* A draw of one of the game's models in a picture between: its matrices (c25 on, three vectors each: its place, or its bones) each on
   the way from the frame before's, whatever the vectors next to them did. A model is given as many as it has bones, and after them lies
   what older draws left: other models' bones, the particles' tables. Taken with those for one run of changed vectors, most of which
   jumped, a one bone model's place was held as in N while the camera moved, and the picture between drew it a whole step ahead of the
   scenery round it, back in step in the next: twice, to the eye. The shadows of the grass and the soldiers, Link's hat, hands and sword
   and the soldiers' arms went so, most pictures in which any of the sparkles moved (2026-12-30, at the castle: 16 to 51 pixels of 2160 lines).
   And a model's bones were taken for a table that had moved along (fi_draw_pre) when two of them went alike.
   Only a model put elsewhere at once (over 2.5 of the world's units in a frame, 250 to 300 pixels, and not the frame before) is as in N,
   with the camera; so is all of it after a cut. (PWR_FI_OLD_RUNS=1: as before) */
static int blend_bones(const FiFrame *n, const FiFrame *p, int i, int *held) {
    const float way = going_on ? -1.f : 1.f;   /* (p after n: its own move since is the other way) */
    const FiDraw *d = &n->draws[i], *e = &p->draws[n->match[i]];
    const V4 *a = e->cf, *b = d->cf;
    const float k = (float)(1.0 - fi_t);
    int blended = 0;
    for (int m = 0; m + 3 <= d->bones; m += 3) {
        const V4 *x = &a[ROW_PLACE + m], *y = &b[ROW_PLACE + m];
        if (same16(&x[0], &y[0]) && same16(&x[1], &y[1]) && same16(&x[2], &y[2])) continue;
        const float mx = y[0].w - x[0].w, my = y[1].w - x[1].w, mz = y[2].w - x[2].w, far = mx * mx + my * my + mz * mz;
        int jump = m >= e->bones || !isfinite(far);
        if (!jump && far > TELEPORT * TELEPORT) {   /* (a bone's own is its turn's too, about the model's middle) */
            jump = 1;
            if (e->has_d) {
                const V4 *g = &e->dcf[ROW_PLACE + m];
                const float ex = mx - g[0].w * way, ey = my - g[1].w * way, ez = mz - g[2].w * way;
                jump = !(ex * ex + ey * ey + ez * ez < .25f * far);
            }
        }
        if (jump) {
            *held += 3;
            if (er_on) for (int r = 0; r < 3; r++) er_hold(d, ROW_PLACE + m + r, &x[r], &y[r]);
            if (!m) return -1;   /* (its first: the whole of it) */
            continue;
        }
        for (int r = 0; r < 3; r++) {
            const int c = ROW_PLACE + m + r; V4 *o = &pica_vs_cf[c];
            row_save(c);
            o->x = y[r].x + (x[r].x - y[r].x) * k; o->y = y[r].y + (x[r].y - y[r].y) * k; o->z = y[r].z + (x[r].z - y[r].z) * k; o->w = y[r].w + (x[r].w - y[r].w) * k;
        }
        blended += 3;
    }
    return blended;
}
static inline int small4(const V4 *v) { return fabsf(v->x) < 1e4f && fabsf(v->y) < 1e4f && fabsf(v->z) < 1e4f && fabsf(v->w) < 1e4f; }   /* (a number, not what an older draw left) */
/* a draw of the effects in a picture between: the camera where it is then, each particle between its two places. A sheet's cell is never
   blended unless it slides (under a tenth of a cell), a turn past 70 degrees is as in N, and so is a new particle. a: the values of the frame
   before of each (fi_err wants them too), NULL for a new one */
static const V4 *part_before(const FiFrame *n, const FiFrame *p, int i, int s) {
    const FiPart *q = &n->parts[n->draws[i].part0 + s];
    return q->from >= 0 && q->from < p->npart ? part_rows(p, &p->parts[q->from]) : NULL;
}
static void draw_particles(const FiFrame *n, const FiFrame *p, int i) {
    const float k = (float)(1.0 - fi_t);
    const FiDraw *d = &n->draws[i];
    if (n->back_ok) camera_only(n, i);
    else {   /* the camera's move not known: its rows on the way from those the first of them was drawn with, unless they are far */
        int from = -1; for (int s = 0; s < d->nparts && from < 0; s++) from = n->parts[d->part0 + s].from;
        if (from >= 0 && from < p->npart) {
            const V4 *a = &p->draws[p->parts[from].draw].cf[ROW_SECOND], *b = &d->cf[ROW_SECOND];
            float turn = 0.f, far = 0.f;
            for (int r = 0; r < 3; r++) { turn += fabsf(a[r].x - b[r].x) + fabsf(a[r].y - b[r].y) + fabsf(a[r].z - b[r].z); far += fabsf(a[r].w - b[r].w); }
            if (!(turn < .5f) || !(far < 600.f * WORLD)) return;
            for (int r = 0; r < 3; r++) { V4 *o = &pica_vs_cf[ROW_SECOND + r]; row_save(ROW_SECOND + r);
                o->x = b[r].x + (a[r].x - b[r].x) * k; o->y = b[r].y + (a[r].y - b[r].y) * k; o->z = b[r].z + (a[r].z - b[r].z) * k; o->w = b[r].w + (a[r].w - b[r].w) * k; }
        }
    }
    for (int s = 0; s < d->nparts; s++) {
        const int r0 = PART_ROW + PART_STEP * s;
        const V4 *a = part_before(n, p, i, s), *b = &d->cf[r0]; V4 *o = &pica_vs_cf[r0];
        if (!a) continue;
        #define BETWEEN(r, c) o[r].c = b[r].c + (a[r].c - b[r].c) * k
        #define BETWEEN4(r) do { row_save(r0 + (r)); BETWEEN(r, x); BETWEEN(r, y); BETWEEN(r, z); BETWEEN(r, w); } while (0)
        if (!same16(&a[0], &b[0]) && small4(&a[0]) && small4(&b[0])) BETWEEN4(0);
        if (!same16(&a[1], &b[1])) {
            row_save(r0 + 1); BETWEEN(1, x); BETWEEN(1, y);
            const float turn = remainderf(a[1].w - b[1].w, 6.28318531f);
            if (fabsf(turn) < 1.2f) o[1].w = b[1].w + turn * k;
        }
        for (int r = 2; r < 4; r++) if (!same16(&a[r], &b[r]) && small4(&a[r]) && small4(&b[r]) && a[r].z == b[r].z && a[r].w == b[r].w && fabsf(a[r].x - b[r].x) < .1f && fabsf(a[r].y - b[r].y) < .1f
                                      && (r == 3 || (fabsf(a[r].x - b[r].x) < .1f * fabsf(b[r].z) && fabsf(a[r].y - b[r].y) < .1f * fabsf(b[r].w)))) BETWEEN4(r);
        row_save(r0 + 4); BETWEEN(4, x); BETWEEN(4, y); BETWEEN(4, z);
        if (small4(&a[5]) && small4(&b[5])) {   /* the way it goes, for those drawn along it */
            const float dot = a[5].x * b[5].x + a[5].y * b[5].y + a[5].z * b[5].z, la = a[5].x * a[5].x + a[5].y * a[5].y + a[5].z * a[5].z, lb = b[5].x * b[5].x + b[5].y * b[5].y + b[5].z * b[5].z;
            if (dot > 0.f && dot * dot > .5f * la * lb && la < 4.f * lb && lb < 4.f * la) { row_save(r0 + 5); BETWEEN(5, x); BETWEEN(5, y); BETWEEN(5, z); }
        }
        if (!same16(&a[6], &b[6]) && small4(&a[6]) && small4(&b[6])) {   /* its turns about three axes */
            const float tx = remainderf(a[6].x - b[6].x, 6.28318531f), ty = remainderf(a[6].y - b[6].y, 6.28318531f), tz = remainderf(a[6].z - b[6].z, 6.28318531f);
            if (fabsf(tx) < 1.2f && fabsf(ty) < 1.2f && fabsf(tz) < 1.2f) { row_save(r0 + 6); o[6].x = b[6].x + tx * k; o[6].y = b[6].y + ty * k; o[6].z = b[6].z + tz * k; }
        }
        if (!(same16(&a[7], &b[7]) && same16(&a[8], &b[8]) && same16(&a[9], &b[9])) && small4(&a[7]) && small4(&b[7]) && small4(&a[8]) && small4(&b[8]) && small4(&a[9]) && small4(&b[9]) &&
            fabsf(a[7].w - b[7].w) + fabsf(a[8].w - b[8].w) + fabsf(a[9].w - b[9].w) < TELEPORT) { BETWEEN4(7); BETWEEN4(8); BETWEEN4(9); }
    }
    st_draws++; st_blended++; rp_draws++; rp_blended++;
}
void fi_draw_pre(int indexed) {
    saved_rows[0] = saved_rows[1] = saved_rows[2] = 0;
    if (vb_lo == -2) { const char *e = getenv("PWR_FI_VBCHECK"); vb_lo = -1; if (e) { vb_lo = atoi(e); const char *d = strchr(e, '-'); vb_hi = d ? atoi(d + 1) : vb_lo; } }
    if (!on) return;
    /* The touch screen's draws drawn again into the top screen (pica.c: its menus, a world map's touch screen, the
       course's HUD) are a frame of the game's already: never recorded, counted or blended. Matched by their place in the
       frame, the pictures between blended them with the frame before's: the world map's little Mario, whose pose is its
       texture's offset, came out in pieces of two poses at 120 FPS (2026-12-06, the user's clip: "he is going CRAZY"). */
    if (pica_overlay_replaying()) return;
    if (!g_fi_replaying) {
        if (phase != 1) return;
        if (after_right) {   /* the touch screen's first draw (its viewport, 240 x 320): it is not the next frame yet */
            extern int pica_touch_viewport(void);
            if (pica_touch_viewport()) { phase = 2; return; }
        }
        FiFrame *f = &frames[rec_i];
        if (f->ndraw == f->capd) {
            int cap = f->capd ? f->capd * 2 : 512;
            FiDraw *p = realloc(f->draws, (size_t)cap * sizeof *p); if (!p) return;
            f->draws = p; f->capd = cap;
        }
        FiDraw *d = &f->draws[f->ndraw++];
        draw_key(d->key);
        {   /* its color and depth buffers */
            extern uint32_t pica_regs[];
            const uint32_t dims = pica_regs[0x11E], w = dims & 0x7ff, h = ((dims >> 12) & 0x3ff) + 1;
            const uint32_t cb = pa_to_va((pica_regs[0x11D] & 0x0fffffffu) << 3), db = pa_to_va((pica_regs[0x11C] & 0x0fffffffu) << 3);
            if (cb) made_add(f, cb, cb + w * h * 4);
            if (db) made_add(f, db, db + w * h * 4);
        }
        memcpy(d->cf, pica_vs_cf, sizeof d->cf);
        { extern uint32_t pica_regs[]; d->depth = (int)(pica_regs[0x107] & 1); }
        { extern void pica_vs_reads(uint32_t reads[3], uint32_t table[3]); pica_vs_reads(d->reads, d->table); }
        {   extern uint32_t pica_cf_set[3];
            static int lg = -1; if (lg < 0) lg = getenv("PWR_FI_SETLOG") != NULL;
            static int cnt; if (lg && fi_trace(&cnt, 100)) fprintf(stderr, "fi set: draw %d shader %x texture %x: %08x %08x %08x\n", f->ndraw - 1, d->key[0], d->key[4], pica_cf_set[0], pica_cf_set[1], pica_cf_set[2]);
            /* The bones a model was given: the vectors set side by side from c25 on, or the ones of the model before it, when it was given
               none (its next material). Those after them are what older draws left there, which its vertices do not name. */
            static int given;
            if (pica_cf_set[0] >> ROW_PLACE & 1) { given = 0; while (ROW_PLACE + given < BONES_END && pica_cf_set[(ROW_PLACE + given) >> 5] >> ((ROW_PLACE + given) & 31) & 1) given++; }
            d->effect = d->table[0] == ~0u << PART_ROW;
            d->particle = !(d->table[0] | d->table[1] | d->table[2]) && (d->reads[0] >> (PART_ROW + 4) & 1) && (pica_cf_set[0] >> (PART_ROW + 4) & 1) && part_owned && part_mark(&d->cf[PART_ROW]);
            d->mesh = d->table[0] == ~0u << ROW_PLACE && given >= 3;
            d->bones = given;
            pica_cf_set[0] = pica_cf_set[1] = pica_cf_set[2] = 0;
        }
        d->has_d = d->cam_row = 0;
        d->own[0] = d->own[1] = d->own[2] = ~0u;
        d->ibh = d->vbh = 0;
        vtx_copy(f, rec_i, d, indexed);
        if (vb_lo >= 0 && f->ndraw - 1 >= vb_lo && f->ndraw - 1 <= vb_hi && !(vb_place() && d->vbase)) d->vbh = vb_hash(&d->ibh);
        {   /* (the frame's first draw: against the last one recorded before it, the frame before's; what the effects of
               that frame left in its table counted as the first draw's own, and a mesh was taken for a batch) */
            const V4 *q = f->ndraw >= 2 ? f->draws[f->ndraw - 2].cf : last_rec_ok ? last_rec : NULL;
            if (q) for (int r = 0; r < 96; r++) if (same16(&q[r], &d->cf[r])) d->own[r >> 5] &= ~(1u << (r & 31));
        }
        return;
    }
    const int i = replay_draw++;
    if (cur_i < 0 || prev_i < 0) return;
    er_what = NULL; er_on = er_moment(); er_held[0] = er_held[1] = er_held[2] = 0; er_indexed = indexed;
    const FiFrame *n = &frames[cur_i], *p = &frames[prev_i];
    {   /* PWR_FI_ALIGNLOG=1 (a test): a run again's draw that is not the one recorded at its place (the first a picture) */
        static int al = -1; if (al < 0) al = getenv("PWR_FI_ALIGNLOG") != NULL;
        static unsigned told, pic_seen = ~0u; extern volatile unsigned g_fi_pictures;
        static int more;   /* (the next draws after one logged) */
        uint32_t k[6]; if (al) draw_key(k);
        if (al && more > 0) {
            more--;
            fprintf(stderr, "fi align:   then draw %d run again is %x %x %x %x %x; recorded there %x %x %x %x %x%s\n", i, k[0], k[1], k[2], k[3], k[4],
                    i < n->ndraw ? n->draws[i].key[0] : 0, i < n->ndraw ? n->draws[i].key[1] : 0, i < n->ndraw ? n->draws[i].key[2] : 0,
                    i < n->ndraw ? n->draws[i].key[3] : 0, i < n->ndraw ? n->draws[i].key[4] : 0, pica_overlay_replaying() ? " (overlay)" : "");
        }
        if (al && i < n->ndraw && memcmp(k, n->draws[i].key, 4 * sizeof k[0]) && pic_seen != g_fi_pictures && told < 60) {
            pic_seen = g_fi_pictures; told++;
            fprintf(stderr, "fi align: picture %u draw %d of %d run again is %x %x %x %x %x %x; recorded there %x %x %x %x %x %x",
                    g_fi_pictures, i, n->ndraw, k[0], k[1], k[2], k[3], k[4], k[5], n->draws[i].key[0], n->draws[i].key[1], n->draws[i].key[2],
                    n->draws[i].key[3], n->draws[i].key[4], n->draws[i].key[5]);
            for (int d = -2; d <= 2; d++) if (d && i + d >= 0 && i + d < n->ndraw && !memcmp(k, n->draws[i + d].key, 4 * sizeof k[0])) fprintf(stderr, " (= recorded %+d)", d);
            fputc('\n', stderr);
            more = 6;
        }
    }
    if (i < n->ndraw && n->draws[i].vbase) {   /* its buffers from the copy (vtx_copy) */
        extern uint32_t pica_regs[];
        const FiDraw *d = &n->draws[i];
        vsaved[0] = pica_regs[0x200]; vsaved[1] = pica_regs[0x227];
        for (int l = 0; l < 12; l++) vsaved[2 + l] = pica_regs[0x203 + 3 * l];
        pica_regs[0x200] = (vsaved[0] & ~0x1fffffffu) | (d->vbase >> 3);
        if (indexed) pica_regs[0x227] = (vsaved[1] & 0xf0000000u) | d->ioff;
        for (int l = 0; l < 12; l++) pica_regs[0x203 + 3 * l] = (vsaved[2 + l] & 0xf0000000u) | d->voff[l];
        vredirected = 1;
    } else if (n->kept) {   /* the areas' models are in VRAM: from the copy as well (without, the ground was the new area's bytes with the old one's indices) */
        extern uint32_t pica_regs[];
        const uint32_t base = (pica_regs[0x200] & 0x1fffffffu) << 3;
        #define KEPT_OFF(v) (base + ((v) & 0x0fffffffu) - 0x18000000u < 0x600000u ? ((v) & 0xf0000000u) | (((v) + (FI_KEEP_PA - 0x18000000u)) & 0x0fffffffu) : (v))
        vsaved[0] = pica_regs[0x200]; vsaved[1] = pica_regs[0x227];
        for (int l = 0; l < 12; l++) vsaved[2 + l] = pica_regs[0x203 + 3 * l];
        if (indexed) pica_regs[0x227] = KEPT_OFF(vsaved[1]);
        for (int l = 0; l < 12; l++) pica_regs[0x203 + 3 * l] = KEPT_OFF(vsaved[2 + l]);
        #undef KEPT_OFF
        vredirected = 1;
    }
    if (vb_lo >= 0 && i >= vb_lo && i <= vb_hi && i < n->ndraw && !(vb_place() && n->draws[i].vbase)) {
        uint32_t ibh, vbh = vb_hash(&ibh);
        static int cnt;
        if ((ibh != n->draws[i].ibh || vbh != n->draws[i].vbh) && fi_trace(&cnt, 400)) {
            extern uint32_t pica_regs[];
            const uint32_t base = (vsaved[0] & 0x1fffffffu) << 3;   /* (as the list set them: before the copy's) */
            fprintf(stderr, "fi buffers: draw %d (key %x %x %x %x) run again with %s%s changed since its frame was recorded (vertices at %08x, indices at %08x, %s)\n",
                    i, n->draws[i].key[0], n->draws[i].key[1], n->draws[i].key[2], n->draws[i].key[3], ibh != n->draws[i].ibh ? "its indices" : "",
                    vbh != n->draws[i].vbh ? (ibh != n->draws[i].ibh ? " and vertices" : "its vertices") : "",
                    vredirected ? base + (vsaved[2] & 0x0fffffffu) : ((pica_regs[0x200] & 0x1fffffffu) << 3) + (pica_regs[0x203] & 0x0fffffffu),
                    vredirected ? base + (vsaved[1] & 0x0fffffffu) : ((pica_regs[0x200] & 0x1fffffffu) << 3) + (pica_regs[0x227] & 0x0fffffffu),
                    n->draws[i].vbase ? "copied" : "not copied");
        }
        if (ibh != n->draws[i].ibh || vbh != n->draws[i].vbh) vb_diff++; else vb_same++;
        static unsigned same, diff; if (ibh != n->draws[i].ibh || vbh != n->draws[i].vbh) diff++; else same++;
        if ((same + diff) % 500 == 0) fprintf(stderr, "fi buffers: %u draws run again with their buffers as recorded, %u changed\n", same, diff);
    }
    {   /* PWR_FI_HOLD=<first>-<last>, PWR_FI_HOLD_TEX=<hex>,...: those draws (by place, by texture) as in N in the runs
           again (a test: which draw's blending makes an artifact) */
        static int hlo = -2, hhi;
        if (hlo == -2) { const char *e = getenv("PWR_FI_HOLD"); hlo = -1; if (e) { hlo = atoi(e); const char *d = strchr(e, '-'); hhi = d ? atoi(d + 1) : hlo; } }
        if (hlo >= 0 && i >= hlo && i <= hhi) return;
        static int hk = -1; static uint32_t hkeys[8]; static int nhk;
        if (hk < 0) { hk = 0; const char *e = getenv("PWR_FI_HOLD_TEX"); while (e && *e && nhk < 8) { hkeys[nhk++] = (uint32_t)strtoul(e, (char **)&e, 16); if (*e == ',') e++; else break; } hk = nhk > 0; }
        if (hk && i < n->ndraw) for (int k = 0; k < nhk; k++) if (n->draws[i].key[4] == hkeys[k]) return;
        static int hs = -1; static uint32_t hsh[8]; static int nhs;   /* PWR_FI_HOLD_SHADER=<hex>,...: by shader (a test) */
        if (hs < 0) { hs = 0; const char *e = getenv("PWR_FI_HOLD_SHADER"); while (e && *e && nhs < 8) { hsh[nhs++] = (uint32_t)strtoul(e, (char **)&e, 16); if (*e == ',') e++; else break; } hs = nhs > 0; }
        if (hs && i < n->ndraw) for (int k = 0; k < nhs; k++) if (n->draws[i].key[0] == hsh[k]) return;
    }
    if (i < n->ndraw && n->draws[i].nparts && !no_camera()) {
        if (cam_ok && !cam_smooth) { st_draws++; st_jumps++; rp_draws++; rp_jumped++; fi_why(n, p, i, "particles after a cut, as in N"); return; }
        fi_why(n, p, i, "particles"); draw_particles(n, p, i); return;
    }
    if (i >= n->ndraw || n->match[i] < 0 || n->match[i] >= p->ndraw) {
        if (i < n->ndraw && !rp_unmatched++) memcpy(rp_key, n->draws[i].key, sizeof rp_key);   /* (PWR_FI_TRACE) */
        if (i < n->ndraw) { fi_why(n, p, i, n->back_ok && (n->draws[i].cam_here | n->draws[i].cam_second) ? "no match, the camera alone" : "no match"); camera_only(n, i); }
        return;
    }
    static int old_runs = -1; if (old_runs < 0) old_runs = getenv("PWR_FI_OLD_RUNS") != NULL;
    const FiDraw *di = &n->draws[i];
    const int mesh = !old_runs && di->mesh && p->draws[n->match[i]].mesh && (di->depth || di->cam_here || di->cam_second);
    /* A batch of objects drawn as in N: its own table of them (a place each, x, y and z beyond 1 with w 0, then their
       size and matrix), sorted again every frame as they come and go. 1-1's butterflies are such batches, by kind (the
       texture): a slot blended with the one of N-1 held another butterfly, and the pictures between drew a butterfly
       twice, a butterfly apart in two poses (2026-12-06, the user's clip: "they are impossible to see"). Most frames one
       vector of the table jumped and held the batch already; it keeps the game's 30 a second, as on the 3DS.
       (PWR_FI_BATCHES=1: blended as other draws) */
    {
        static int with = -1; if (with < 0) with = getenv("PWR_FI_BATCHES") == NULL;
        const int batches = with && !mesh;
        const uint32_t *own = n->draws[i].own;
        int places = 0;
        for (int w = 0; w < 3 && batches; w++) for (uint32_t m = own[w]; m; m &= m - 1) {
            const V4 *v = &pica_vs_cf[w * 32 + __builtin_ctz(m)];
            places += v->w == 0.f && fabsf(v->x) > 10.f && fabsf(v->y) > 10.f && fabsf(v->z) > 10.f;
        }
        /* (a batch: two triangles an object, about as many objects as places; a mesh with one place among its vectors and
           hundreds of triangles, and small constant vectors such as (3, 4, 5), are not) */
        const uint32_t objects = n->draws[i].key[3] % 6 == 0 ? n->draws[i].key[3] / 6 : 0;
        if (places >= 1 && objects >= 1 && (uint32_t)places * 2 >= objects) {
            static int bl = -1, cnt; if (bl < 0) bl = getenv("PWR_FI_BATCHLOG") != NULL;   /* (PWR_FI_BATCHLOG=1 with PWR_FI_TRACE: which) */
            if (bl && fi_trace(&cnt, 3000)) {
                fprintf(stderr, "fi batch: draw %d (%d places), key %x %x %x %x %x %x:", i, places, n->draws[i].key[0],
                        n->draws[i].key[1], n->draws[i].key[2], n->draws[i].key[3], n->draws[i].key[4], n->draws[i].key[5]);
                for (int r = 0; r < 96; r++) {
                    const V4 *v = &pica_vs_cf[r];
                    if ((own[r >> 5] >> (r & 31) & 1) && v->w == 0.f && fabsf(v->x) > 10.f && fabsf(v->y) > 10.f && fabsf(v->z) > 10.f)
                        fprintf(stderr, " c%d (%g %g %g)", r, v->x, v->y, v->z);
                }
                fputc('\n', stderr);
            }
            st_draws++; st_jumps++; st_batches++; rp_draws++; rp_jumped++;
            fi_why(n, p, i, n->back_ok && (n->draws[i].cam_here | n->draws[i].cam_second) ? "a batch, the camera alone" : "a batch, as in N"); camera_only(n, i);
            return;
        }
    }
    {   /* Effects drawn as quads, two or more in one draw, without depth writes, with many vectors changed since N-1 (a
           matrix a quad): A Link Between Worlds' sparkles, whose table of matrices moves along as they come and go and
           whose sheet frames step. Blended, the pictures between drew sparkles where neither frame had one, a picture each
           (the flicker over Lorule Castle's crystals at 120 FPS, 2026-12-09). As in N: the game's 60 a second, as on the
           3DS. Characters write depth and are blended as before. (PWR_FI_BLEND_EFFECTS=1: blended) */
        static int eff_blend = -1; if (eff_blend < 0) eff_blend = getenv("PWR_FI_BLEND_EFFECTS") != NULL;
        extern uint32_t pica_regs[];
        const uint32_t cnt = n->draws[i].key[3], quads = cnt % 6 == 0 ? cnt / 6 : 0;
        if (!eff_blend && !mesh && quads >= 2 && quads <= 64 && !(pica_regs[0x107] & (1u << 12)) && !(pica_regs[0x105] & 1)) {   /* (not with a stencil) */
            const V4 *a0 = p->draws[n->match[i]].cf;
            uint32_t changed = 0;
            for (int r = 0; r < 96; r++) changed += !same16(&a0[r], &pica_vs_cf[r]);
            if (changed >= 3 * quads + 8) {   /* (a table of them: a surface of a few quads, water, its camera and scroll changed, is blended) */
                static int bl = -1, cnt_l; if (bl < 0) bl = getenv("PWR_FI_BATCHLOG") != NULL;
                if (bl && fi_trace(&cnt_l, 3000)) fprintf(stderr, "fi effect: draw %d (%u quads, %u vectors changed), key %x %x %x %x %x\n", i, quads, changed,
                                                          n->draws[i].key[0], n->draws[i].key[1], n->draws[i].key[2], n->draws[i].key[3], n->draws[i].key[4]);
                st_draws++; st_jumps++; st_batches++; rp_draws++; rp_jumped++;
                fi_why(n, p, i, n->back_ok && (n->draws[i].cam_here | n->draws[i].cam_second) ? "effect quads, the camera alone" : "effect quads, as in N"); camera_only(n, i);
                return;
            }
        }
    }
    {   /* The interface (no depth test: the HUD, the dialogs, the menus, full-view passes) as in N, the game's 60 a
           second as on the 3DS, the world and its camera blended: blended, A Link Between Worlds' interface drew a piece
           as in neither frame now and then (its energy gauge as a bare bar without its frame, a heart off its place,
           about one picture a second at 120 FPS at Lorule Castle, 2026-12-09; held, none in its pictures).
           (PWR_FI_BLEND_2D=1: blended, as before) */
        static int b2d = -1; if (b2d < 0) b2d = getenv("PWR_FI_BLEND_2D") != NULL;
        extern uint32_t pica_regs[];
        static int l2d = -1, n2d; if (l2d < 0) l2d = getenv("PWR_FI_LOG_2D") != NULL;   /* (a test: 2D draws blended, what changes) */
        if (l2d && !(pica_regs[0x107] & 1) && fi_trace(&n2d, 3000)) {
            const V4 *a0 = p->draws[n->match[i]].cf; int any = 0;
            for (int r = 0; r < 96; r++) if (memcmp(&a0[r], &pica_vs_cf[r], sizeof a0[r])) {
                if (!any++) fprintf(stderr, "fi 2d: picture %u draw %d <- %d key %x %x %x %x %x t %.2f:", g_fi_pictures, i, n->match[i], n->draws[i].key[0], n->draws[i].key[1],
                                    n->draws[i].key[2], n->draws[i].key[3], n->draws[i].key[4], fi_t);
                fprintf(stderr, " c%d (%g %g %g %g)->(%g %g %g %g)", r, a0[r].x, a0[r].y, a0[r].z, a0[r].w, pica_vs_cf[r].x, pica_vs_cf[r].y, pica_vs_cf[r].z, pica_vs_cf[r].w);
            }
            if (any) fputc('\n', stderr);
        }
        if (!b2d && !mesh && !(pica_regs[0x107] & 1)) { fi_why(n, p, i, "no depth test, as in N"); st_draws++; st_jumps++; rp_draws++; rp_jumped++; return; }
    }
    {   /* The circle closing on Mario as he loses a life and the black round it (pica_sw.c pica_iris_draw): as in N, both.
           Blended, the circle and the black's square hole about it parted in the pictures between, a rounded square of
           the course left lit as they closed (2026-12-07, 120 FPS); the game's 30 a second, as on the 3DS. */
        extern int pica_iris_draw(void);
        if (pica_iris_draw()) { st_draws++; st_jumps++; rp_draws++; rp_jumped++; return; }
    }
    const V4 *a = p->draws[n->match[i]].cf, *b = pica_vs_cf;   /* (b: N's own, as the run again set them) */
    const V4 *dp = p->draws[n->match[i]].has_d ? p->draws[n->match[i]].dcf : NULL;   /* N-1's change from N-2 */
    /* each vector of four blended, unless it jumps (a camera cut, a teleport, a texture's scroll wrapping, a counter): a
       change of more than 40% of its size (plus 1) between the two frames keeps N's, unless it changed about as much
       the frame before (by no more than that 40% apart): steady motion, as a camera following Mario sideways moves its
       place by 14 a frame, which beside 0 (1-1 past its first bridge: 30 to 16) was a jump, so the camera was held and
       the whole picture moved at 30 Hz, the blocks' shadows and the crate seeming to jitter (2026-12-06, the user's
       clip). A jump keeps N's for the whole run of changed vectors around it too: a matrix's rows (and a skeleton's
       bones, side by side) are never part blended, part not; a vector changed alone (a counter) is a run of its own */
    const float k = (float)(1.0 - fi_t), way = going_on ? -1.f : 1.f;   /* (way: N-1 after N, going_on: its move since is the other way) */
    int blended = 0, jumped = 0;
    if (mesh) {
        if (cam_ok && !cam_smooth) { st_draws++; st_jumps++; rp_draws++; rp_jumped++; fi_why(n, p, i, "a cut, as in N"); return; }
        const int moved = blend_bones(n, p, i, &jumped);
        if (moved < 0) { st_draws++; st_jumps++; rp_draws++; rp_jumped++; fi_why(n, p, i, "put elsewhere, the camera alone"); camera_only(n, i); return; }
        blended = moved;
    }
    for (int r0 = 0; r0 < 96;) {
        if (mesh && r0 == ROW_PLACE) { r0 = BONES_END; continue; }   /* (blend_bones) */
        if (same16(&a[r0], &b[r0])) { r0++; continue; }   /* (most) */
        if (!old_runs && !(di->reads[r0 >> 5] >> (r0 & 31) & 1)) { r0++; continue; }   /* (its shader does not read it: another draw's) */
        float d0 = 0.f;
        for (int c = 0; c < 4; c++) d0 = maxf(d0, fabsf((&a[r0].x)[c] - (&b[r0].x)[c]));
        if (d0 == 0.f) { r0++; continue; }
        int r1 = r0, jumps = 0, broken = 0;   /* the run [r0, r1): changed vectors side by side */
        for (; r1 < 96; r1++) {
            if (!old_runs && (!(di->reads[r1 >> 5] >> (r1 & 31) & 1) || (mesh && r1 != r0 && (r1 == ROW_CAM || r1 == ROW_CAM + 3 || r1 == ROW_PLACE || r1 == ROW_SECOND || r1 == ROW_SECOND + 3)))) break;
            const float *x = &a[r1].x, *y = &b[r1].x;
            float d = 0.f, m = 0.f, e = 0.f, pd = 0.f;   /* e: how far its change is from the change the frame before (pd) */
            for (int c = 0; c < 4; c++) { d = maxf(d, fabsf(x[c] - y[c])); m = maxf(maxf(m, fabsf(x[c])), fabsf(y[c])); }
            if (d == 0.f) break;
            if (!isfinite(d)) broken = 1;
            if (dp) for (int c = 0; c < 4; c++) { e = maxf(e, fabsf((y[c] - x[c]) - (&dp[r1].x)[c] * way)); pd = maxf(pd, fabsf((&dp[r1].x)[c])); }
            /* (steady: within 40% of its size of the change before, or within half the larger change: a frame the game took
               longer over moves the camera further, 14 then 28) */
            const int steady = dp && (e <= 0.4f * (m + 1.f) || e <= 0.5f * maxf(d, pd));
            const int camera = (n->draws[i].cam_row && r1 >= ROW_CAM && r1 < ROW_CAM + 3) || (n->back_ok && n->draws[i].cam_second && r1 >= ROW_SECOND && r1 < ROW_SECOND + 3);
            if (!isfinite(d) || (d > 0.4f * (m + 1.f) && !steady && !camera)) {
                jumps++;
                static int hist = -1; static unsigned counts[96], seen; if (hist < 0) hist = getenv("PWR_FI_JUMPS") != NULL;
                if (hist) { counts[r1]++; if (++seen % 2000 == 0) { fprintf(stderr, "fi jumps by register:"); for (int q = 0; q < 96; q++) if (counts[q]) fprintf(stderr, " c%d=%u", q, counts[q]); fprintf(stderr, "\n"); } }
            }
        }
        /* a jump keeps the run as in N. In the world (depth-tested draws) when most of its changed vectors jump (a camera
           cut, a teleport: everything; a counter alone: its run of one); a few among many (one row of each of a
           skeleton's bones as it walks, at the game's 30 frames a second) are blended with the rest: kept, they held
           Mario's whole skeleton at 30 Hz while the camera following him moved at 120, and he jittered back and forth on
           the world map (2026-12-05). In 2D (no depth test) any jump: the interface's text is glyphs placed by vectors
           that change whole with a character (the world map's star medal slots: a ring to a medal, blended, was an
           empty slot for three pictures) */
        extern uint32_t pica_regs[];
        int jump = broken || ((mesh || (pica_regs[0x107] & 1)) ? jumps * 2 > r1 - r0 : jumps > 0);
        /* A table that moved along (a run of six or more changed vectors that matches N-1 far better a few vectors over):
           A Link Between Worlds' sparkles keep a matrix per sparkle, three vectors each, and as one goes the others move
           up; blended in place, each was drawn halfway to its neighbor, a sparkle where there is none for a picture (the
           flicker at Lorule Castle's crystals, 2026-12-09). Kept as in N, as a batch. (PWR_FI_BLEND_SHIFTED=1: blended) */
        if (!jump && !mesh && r1 - r0 >= 6) {
            static int sh_blend = -1; if (sh_blend < 0) sh_blend = getenv("PWR_FI_BLEND_SHIFTED") != NULL;
            float din = 0.f; for (int r = r0; r < r1; r++) for (int c = 0; c < 4; c++) din += fabsf((&a[r].x)[c] - (&b[r].x)[c]);
            for (int sft = -12; sft <= 12 && !sh_blend && !jump; sft++) {
                if (!sft || r0 + sft < 0 || r1 + sft > 96) continue;
                float dd = 0.f;
                for (int r = r0; r < r1 && dd < din * 0.25f; r++) for (int c = 0; c < 4; c++) dd += fabsf((&a[r + sft].x)[c] - (&b[r].x)[c]);
                if (dd < din * 0.25f) { jump = 1; st_shifted++; }
            }
        }
        {   static int rl = -1, n; if (rl < 0) rl = getenv("PWR_FI_RUNLOG") != NULL;   /* PWR_FI_RUNLOG=1 (with PWR_FI_TRACE): the runs with a jump */
            if (rl && jumps && fi_trace(&n, 3000)) {
                fprintf(stderr, "fi run: picture %u t %.2f draw %d c%d-%d: %d changed, %d jump, depth %d, kept %d:", g_fi_pictures, fi_t, i, r0, r1 - 1, r1 - r0, jumps, (int)(pica_regs[0x107] & 1), jump);
                for (int r = r0; r < r1; r++) fprintf(stderr, " c%d (%g %g %g %g)->(%g %g %g %g)", r, a[r].x, a[r].y, a[r].z, a[r].w, b[r].x, b[r].y, b[r].z, b[r].w);
                {   /* (the same run elsewhere in N-1: the nearest at another offset) */
                    int bs = 0; float bd = 1e30f;
                    for (int s = -r0; r1 + s <= 96; s++) {
                        if (!s) continue;
                        float dd = 0.f;
                        for (int r = r0; r < r1; r++) for (int c = 0; c < 4; c++) dd += fabsf((&a[r + s].x)[c] - (&b[r].x)[c]);
                        if (dd < bd) { bd = dd; bs = s; }
                    }
                    float d0 = 0.f; for (int r = r0; r < r1; r++) for (int c = 0; c < 4; c++) d0 += fabsf((&a[r].x)[c] - (&b[r].x)[c]);
                    fprintf(stderr, " | in place %g, best elsewhere %+d: %g", d0, bs, bd);
                }
                fputc('\n', stderr);
            } }
        if (jump && er_on) for (int r = r0; r < r1; r++) er_hold(&n->draws[i], r, &a[r], &b[r]);
        if (jump) { jumped += r1 - r0; if ((r0 <= ROW_CAM && r1 > ROW_CAM + 2) || (r0 <= ROW_SECOND && r1 > ROW_SECOND + 2)) camera_only(n, i); }
        else for (int r = r0; r < r1; r++) {
            const float *x = &a[r].x, *y = &b[r].x; float *o = &pica_vs_cf[r].x;
            /* A vector of steps (each value an exact 64th, under 16, in both frames: a sprite sheet's frame offset, an
               index) is never blended: A Link Between Worlds' sparkles step through their sheet by quarters (c3 0.25 ->
               0.5), and blended, the picture between drew 0.375, half of one frame and half of the next, a sparkle that is
               in neither: one picture each, a flicker over the scene at 120 FPS (2026-12-09, Lorule Castle's crystals).
               Motion and colors almost never land on such values in two frames running. (PWR_FI_BLEND_STEPS=1: blended) */
            static int steps_blend = -1; if (steps_blend < 0) steps_blend = getenv("PWR_FI_BLEND_STEPS") != NULL;
            /* Never the camera's rows and a mesh's place in the world. A camera without a turn has a row of 1, 0, 0 and its
               distance, which the rules below took for a texture's place while the distance was under 16, and that is so
               in the whole view: this game's world is drawn a hundredth the size of Super Mario 3D Land's,
               where it was found (its #85).
               The mesh then went sideways as in N, at the game's own rate, whenever the camera's speed changed.
               (PWR_FI_CAMERA_STEPS=1: as before) */
            static int cam_steps = -1; if (cam_steps < 0) cam_steps = getenv("PWR_FI_CAMERA_STEPS") != NULL;
            const FiDraw *dn = &n->draws[i];
            const int in_world = n->back_ok && ((dn->cam_here && ((r >= ROW_CAM && r < ROW_CAM + 3) || (dn->placed && r >= ROW_PLACE && r < ROW_PLACE + 3))) ||
                                                (dn->cam_second && r >= ROW_SECOND && r < ROW_SECOND + 3));
            const int position = in_world && !cam_steps;
            int steps = !steps_blend && !position;
            for (int c = 0; c < 4 && steps; c++) {
                const float p = x[c] * 64.f, q = y[c] * 64.f;
                steps = fabsf(x[c]) < 16.f && fabsf(y[c]) < 16.f && p == rintf(p) && q == rintf(q);
            }
            /* A texture's place moved at once (a row of its matrix, 1 or 0 and an offset, the offset alone changed): not
               blended unless it moved as much the frame before, a scroll. The timer's and the counters' digits are one
               sheet, a tenth of it each: going from 390 to 389, the pictures between drew the last digit rolling from the
               0 to the 9 through the edges of both (2026-12-13). (PWR_FI_BLEND_STEPS=1: blended) */
            if (!steps && !steps_blend && !position && x[0] == y[0] && x[1] == y[1] && x[2] == y[2] && (x[0] == 1.f || x[1] == 1.f || x[2] == 1.f) && x[0] + x[1] + x[2] == 1.f) {
                const float moved = y[3] - x[3], before = dp ? dp[r].w * way : 0.f;
                steps = fabsf(y[3]) < 16.f && fabsf(moved) > .03f && fabsf(moved - before) > .01f;
            }
            /* the interface's: a piece's part of its picture (two corners, exact 256ths): the digits, one sheet */
            if (!steps && !steps_blend && !mesh && !n->draws[i].depth) {
                int part = 1;
                for (int c = 0; c < 4 && part; c++) { const float p = x[c] * 256.f, q = y[c] * 256.f; part = fabsf(x[c]) <= 2.f && fabsf(y[c]) <= 2.f && p == rintf(p) && q == rintf(q); }
                steps = part;
            }
            if (steps && in_world) { st_stood++; if (stood_seen != g_fi_pictures) { stood_seen = g_fi_pictures; st_stood_pics++; } }   /* (only with PWR_FI_CAMERA_STEPS=1) */
            if (steps) { if (er_on) er_hold(&n->draws[i], r, &a[r], &b[r]); jumped++; continue; }
            row_save(r);
            for (int c = 0; c < 4; c++) o[c] = y[c] + (x[c] - y[c]) * k;
            blended++;
        }
        r0 = r1;
    }
    st_draws++;
    if (jumped) st_jumps++;
    if (blended) st_blended++;
    rp_draws++; rp_blended += blended != 0; rp_jumped += jumped != 0;
    fi_why(n, p, i, blended && jumped ? "part blended, part as in N" : jumped ? "a jump, as in N" : blended ? "blended" : "the same");
}
/* PWR_FI_PATH=<index count, hex> (a test): where the first draw with that many is, in each picture, and when that picture was
   asked for: something that stands still tells how evenly the camera moves. PWR_FI_PATH=1: the big ones' counts instead;
   PWR_FI_PATH=<x>,<y>,<z>: the first draw of a mesh whose place in the world that is (an area's land: some of it is always in the view) */
static double path_at;
static void fi_path(void) {
    static long want = -1; static unsigned pic = ~0u; static int listed; static float at[3];
    if (want < 0) { const char *e = getenv("PWR_FI_PATH"); want = !e ? 0 : sscanf(e, "%f,%f,%f", &at[0], &at[1], &at[2]) == 3 ? 2 : strtol(e, NULL, 16); }
    if (!want || pica_overlay_replaying()) return;
    uint32_t key[6]; draw_key(key);
    if (want == 1) { static uint32_t known[256]; int k = 0; while (k < listed && known[k] != key[1]) k++; if (key[3] >= 0x300 && k == listed && k < 256) { known[listed++] = key[1]; fprintf(stderr, "fi big: %x vertices %08x texture %08x at %.0f %.0f %.0f\n", key[3], key[1], key[4], pica_vs_cf[25].w, pica_vs_cf[26].w, pica_vs_cf[27].w); } return; }
    if ((want == 2 ? key[3] < 0x60 || fabsf(pica_vs_cf[25].w - at[0]) + fabsf(pica_vs_cf[26].w - at[1]) + fabsf(pica_vs_cf[27].w - at[2]) > 1.f : key[3] != (uint32_t)want) || pic == g_fi_pictures * 2 + !g_fi_replaying) return;
    pic = g_fi_pictures * 2 + !g_fi_replaying;
    fprintf(stderr, "fi path: %s %u asked %.5f t %.3f at %.3f %.3f %.3f in the world %.3f %.3f %.3f\n", g_fi_replaying ? "picture" : "frame", g_fi_pictures, path_at, g_fi_replaying ? fi_t : 1.0, pica_vs_cf[3].w, pica_vs_cf[4].w, pica_vs_cf[5].w,
            pica_vs_cf[25].w, pica_vs_cf[26].w, pica_vs_cf[27].w);
}
/* PWR_FI_OWNERS=1 (a test): each particle of the pictures between against itself in the two frames: how many were drawn on the way from
   another's place, and how many away from where they belong (by more than 2 pixels of a 2160-line view, .016 of the world's units) and
   from both of their own places (by more than a tenth of a unit, 13 pixels); in the stats' lines */
static struct { unsigned parts, fresh, other, off, away, pics, bad_pics, seen, bad_seen; double sum, worst; } ow = { .seen = ~0u, .bad_seen = ~0u };
static void fi_owners(const FiFrame *n, const FiFrame *p, int i) {
    static int want = -1; if (want < 0) want = getenv("PWR_FI_OWNERS") != NULL;
    if (!want || i >= n->ndraw) return;
    const FiDraw *d = &n->draws[i]; const int m = n->match[i] >= 0 && n->match[i] < p->ndraw ? n->match[i] : -1;
    const float k = (float)(1.0 - fi_t);
    const int q = d->nall;
    if (q && ow.seen != g_fi_pictures) { ow.seen = g_fi_pictures; ow.pics++; }
    for (int s = 0; s < q; s++) {
        const int r = PART_ROW + PART_STEP * s; const FiPart *me = &n->parts[d->part0 + s]; const uint32_t own = me->id;
        if (!me->owned) continue;
        const V4 *b = part_before(n, p, i, s), *now = &d->cf[r + 4], *at = &pica_vs_cf[r + 4];
        const uint32_t from = d->nparts ? (b ? p->parts[n->parts[d->part0 + s].from].id : own) : m < 0 ? own : s < p->draws[m].nall ? p->parts[p->draws[m].part0 + s].id : 0;
        #define FAR(u, v) sqrtf(((u)->x - (v)->x) * ((u)->x - (v)->x) + ((u)->y - (v)->y) * ((u)->y - (v)->y) + ((u)->z - (v)->z) * ((u)->z - (v)->z))
        const float went = FAR(at, now);
        V4 due = *now; if (b) { due.x += (b[4].x - now->x) * k; due.y += (b[4].y - now->y) * k; due.z += (b[4].z - now->z) * k; }
        const float off = FAR(at, &due), away = b ? fminf(went, FAR(at, &b[4])) : went;
        ow.parts++; ow.fresh += b == NULL; ow.other += went > 1e-4f && from != own;
        if (off > .016f) { ow.off++; ow.sum += off; ow.worst = fmax(ow.worst, off); }
        if (away > .1f && off > .016f) { ow.away++; if (ow.bad_seen != g_fi_pictures) { ow.bad_seen = g_fi_pictures; ow.bad_pics++; } }
    }
}
void fi_draw_post(void) {
    fi_path();
    if (g_fi_replaying && replay_draw && cur_i >= 0 && prev_i >= 0) fi_owners(&frames[cur_i], &frames[prev_i], replay_draw - 1);
    if (g_fi_replaying && replay_draw) fi_away(replay_draw - 1);
    if (er_on && g_fi_replaying && replay_draw && cur_i >= 0 && prev_i >= 0) fi_err(&frames[cur_i], &frames[prev_i], replay_draw - 1, er_indexed);
    er_what = NULL;
    for (int w = 0; w < 3; w++) { for (uint32_t m = saved_rows[w]; m; m &= m - 1) { const int r = w * 32 + __builtin_ctz(m); pica_vs_cf[r] = saved_cf[r]; } saved_rows[w] = 0; }
    if (vredirected) {
        extern uint32_t pica_regs[];
        pica_regs[0x200] = vsaved[0]; pica_regs[0x227] = vsaved[1];
        for (int l = 0; l < 12; l++) pica_regs[0x203 + 3 * l] = vsaved[2 + l];
        vredirected = 0;
    }
}

/* pica.c, while running N again: a buffer address register (color, depth, a texture's) moved into the shadow VRAM */
uint32_t fi_remap_reg(uint32_t id, uint32_t value) {
    if (!g_fi_replaying) return value;
    switch (id) {
    case 0x11C: case 0x11D: case 0x085: case 0x086: case 0x087: case 0x088: case 0x089: case 0x08A: case 0x095: case 0x09D: {
        const uint32_t pa = (value & 0x0fffffffu) << 3;
        if (pa < 0x18000000u || pa >= 0x18600000u) return value;
        if (id != 0x11C && id != 0x11D && (cur_i < 0 || !made_has(&frames[cur_i], pa - 0x18000000u + 0x1F000000u))) return value;   /* a texture the frame did not make */
        return (value & 0xf0000000u) | (((pa + FI_SHADOW) >> 3) & 0x0fffffffu);
    }
    default: return value;
    }
}
uint32_t fi_remap_va(uint32_t va) {   /* an output of a GX command */
    return g_fi_replaying && va >= 0x1F000000u && va < 0x1F600000u ? va + FI_SHADOW : va;
}
uint32_t fi_remap_src(uint32_t va) {   /* an input: moved only when the frame makes it */
    return g_fi_replaying && va >= 0x1F000000u && va < 0x1F600000u && cur_i >= 0 && made_has(&frames[cur_i], va) ? va + FI_SHADOW : va;
}

/* state.c, as another state goes into the game (the GX worker is quiet): the frames kept are of the game before, and the
   pictures after a load were made from them until a new frame was whole (2026-12-31; found in 3DNewLand) */
void fi_forget(void) {
    pthread_mutex_lock(&L);
    phase = 0; cur_i = prev_i = last_i = -1; rec_i = 0; rec_held = 0; going_on = 0;
    for (int k = 0; k < 3; k++) frames[k].kept = 0;
    pthread_mutex_unlock(&L);
}
/* the moment of a time on the way from N-1 to N, N done at `done`, its place on the steady timeline `anchor` (fi_moment) */
static double moment_at(double at, double done, double anchor) {
    static int raw = -1; if (raw < 0) raw = getenv("PWR_FI_RAW_TIMES") != NULL;
    return (at - (raw || anchor > at ? done : anchor)) / period;
}
static FiAsked last_asked;   /* (main.c's thread alone: fi_moment, then gsp_fi_request) */
FiAsked fi_asked_for(void) { return last_asked; }
/* gsp.c gsp_fi_replay asks for the frame to run again and its moment.
   The moment is worked out anew when another frame has become N since it was asked for: the GX thread was still at that frame's
   last commands. The moment of the pair before on the new pair was a picture a whole step of the game's ahead, and the next one
   was back in its place: walking at 90 to 240 FPS, 1 to 6 of 100 pictures, now none (2026-12-31; PWR_FI_OLD_PAIR=1: as before, a test) */
int fi_replay_begin(double t, FiAsked asked, const uint8_t **arena, const FiCmd **cmds, int *ncmd, const SBuf **start) {
    pthread_mutex_lock(&L);
    if (!on || cur_i < 0 || !frames[cur_i].ok) { pthread_mutex_unlock(&L); return 0; }
    const FiFrame *n = &frames[cur_i];
    *arena = n->arena; *cmds = n->cmds; *ncmd = n->ncmd; *start = &n->start;
    replay_f = n; replay_jump = 0;
    static int old_pair = -1; if (old_pair < 0) old_pair = getenv("PWR_FI_OLD_PAIR") != NULL;
    const FiFrame *last = &frames[going_on ? prev_i : cur_i];
    if (asked.at > 0 && last->done != asked.done) { st_moved++; if (!old_pair) t = moment_at(asked.at, last->done, last->anchor); }
    fi_t = t < 0 ? 0 : t > 1 ? 1 : t;
    if (going_on) fi_t = 1 - (going_on - 1 + fi_t) / going_on;   /* (from N on toward the frame after it) */
    if (prev_i < 0) fi_t = 1;
    replay_draw = 0;
    hold_note("picture");
    g_fi_replaying = 1;
    st_begin = now_s(); st_t += fi_t;
    return 1;   /* (L held until fi_replay_end: the frames stay put) */
}
void fi_replay_end(void) {
    if (vb_lo >= 0) {
        if (vb_diff > 20 && vb_diff * 10 > vb_same + vb_diff)
            fprintf(stderr, "fi buffers: picture %u at %.2f: %u of %u draws with other bytes than recorded\n", g_fi_pictures, fi_t, vb_diff, vb_same + vb_diff);
        vb_same = vb_diff = 0;
    }
    {   /* PWR_FI_TRACE=1: each picture's moment, its draws blended and those with a jump (the first 400) */
        static int n;
        if (fi_trace(&n, 400)) {
            fprintf(stderr, "fi: picture %u at %.3f: %d of %d draws run again, %d blended, %d with a jump", g_fi_pictures, fi_t, rp_draws, replay_draw, rp_blended, rp_jumped);
            if (rp_unmatched) fprintf(stderr, "; %d unmatched, the first: shader %x, vertices %08x, indices %08x, count %u, texture %08x, target %08x",
                                      rp_unmatched, rp_key[0], rp_key[1], rp_key[2], rp_key[3], rp_key[4], rp_key[5]);
            fputc('\n', stderr);
        }
        rp_draws = rp_blended = rp_jumped = rp_unmatched = 0;
    }
    st_ms += (now_s() - st_begin) * 1e3; st_pictures++;
    g_fi_replaying = 0;
    g_fi_pictures++;
    last_picture_t = now_s();
    pthread_mutex_unlock(&L);
}

/* main.c, at each tick: where the picture is between N-1 and N now (by the time between the game's frames, from the
   frame's place on the steady timeline; its own time when that is still ahead): 0..1, -1 none.
   PWR_FI_RAW_TIMES=1: from the frame's own time (as before, a test)
   shown: the time the picture stands for on the clock of now_s: the one it is due at, all pictures the same while after it, never when
   this happens to be asked. The caller's work before that (the input, the cheats, the camera) takes another time each time, up to 1.2 ms
   at 144 and 3.6 at 240 pictures a second, and the steps between the pictures were as uneven: at 240 over a tenth off in 52 of 100, now
   in none. The pictures may be any time apart, and that time may change with each: a moment depends on its time alone, never on how many
   pictures a frame has, and never goes back behind the one before it. (2026-12-30; PWR_FI_ASKED_TIMES=1: from when it is asked, as before) */
static int behind(void);
double fi_moment(double shown) {
    pthread_mutex_lock(&L);
    const int ok = cur_i >= 0 && frames[cur_i].ok;
    const FiFrame *last = &frames[ok ? (going_on ? prev_i : cur_i) : 0];
    const double own = ok ? last->done : -1, anchor = ok ? last->anchor : -1;
    const unsigned seq = ok ? last->seq : 0;
    pthread_mutex_unlock(&L);
    if (own < 0) return -1;
    static int asked = -1; if (asked < 0) asked = getenv("PWR_FI_ASKED_TIMES") != NULL;
    static double last_at; const double now = now_s();
    double at = asked || !(shown > now - .05) || shown > now + .05 ? now : shown;   /* (long past: a stall) */
    if (at < last_at && last_at - at < .05) at = last_at;
    last_at = at;
    path_at = at;
    const double t = moment_at(at, own, anchor);
    last_asked = (FiAsked){ at, own };
    {   /* PWR_FI_TRACE=1: each moment asked, the frame's age and the period (the first 400) */
        static int n;
        if (fi_trace(&n, 400)) { fprintf(stderr, "fi: moment %.3f (frame %.1f ms old, period %.1f ms, frame %u, at %.5f, asked %.2f ms after it was due)\n", t, t * period * 1e3, period * 1e3, seq, at, (now - shown) * 1e3); }
    }
    if (behind()) return -1;   /* (none: the game's own frame) */
    return t < 0 ? 0 : t > 1 ? 1 : t;
}
/* main.c, with no fixed rate: a moment worth a picture, or -1: after the end of the way from N-1 to N, once the picture there
   is made, there is nothing new till the game's next frame; and less than 1/1000 s on is no other picture either */
double fi_moment_new(double t) {
    static unsigned of; static double was = -1;
    if (t < 0) return t;
    pthread_mutex_lock(&L); const unsigned seq = last_i >= 0 ? frames[last_i].seq : 0; pthread_mutex_unlock(&L);
    if (seq == of && was >= 0 && (t <= was || (t < 1 && (t - was) * period < 0.001))) return -1;
    of = seq; was = t;
    return t;
}
/* pica.c, while running frame N again: whether the game's own frame N had the touch screen's menu drawn into it (a fade
   after the file select has none: the menu put into its pictures anyway blinked over it, 2026-12-05) */
int fi_frame_menu(void) { return cur_i >= 0 && frames[cur_i].menu; }
int fi_frame_hud(void) { return cur_i >= 0 && frames[cur_i].hud; }
/* the last frame recorded is behind the game's: it showed frames this did not record (a fade after the file select draws
   no touch screen, whose transfer starts a recording), and pictures from that frame went over them (the file select
   again, blinking through the fade; 2026-12-05). Its own frames are shown then. Recorded, a frame is the one shown or the
   next (shown at its swap). */
static int behind(void) {
    extern unsigned g_gsp_top_frames;
    return cur_i < 0 || g_gsp_top_frames - frames[going_on ? prev_i : cur_i].seq > 1;
}
int fi_has_picture(void) { return on && g_fi_pictures > 0 && last_picture_t > 0 && now_s() - last_picture_t < 0.25 && !behind(); }

/* main.c's stats: the pictures made since the last call, their draws blended, their time on the GX worker */
void fi_stats(unsigned requests, unsigned missed, unsigned missed_begun, unsigned missed_behind) {
    if (!on) return;
    pthread_mutex_lock(&L);
    if (st_pictures)
        fprintf(stderr, "[perf] frame interpolation: %u pictures (%u asked, %u not in time: %u begun by half the tick, %u behind the picture before), %.1f%% of their matched draws blended (%u jumps, %u batches of objects as in N, %u tables moved along), "
                        "%.2f ms each on the GX thread, moments %.2f on average; %u of the game's %u frames drew the one before again\n", st_pictures, requests, missed, missed_begun, missed_behind,
                st_draws ? 100.0 * st_blended / st_draws : 0.0, st_jumps, st_batches, st_shifted, st_ms / st_pictures, st_t / st_pictures, st_repeats, st_frames);
    else fprintf(stderr, "[perf] frame interpolation: no pictures (%u asked)\n", requests);
    if (st_vcopies) fprintf(stderr, "[perf] frame interpolation: %u draws' buffers copied for the runs again, %.0f KB a frame%s\n", st_vcopies,
                            st_frames ? st_vcopy / 1024.0 / st_frames : 0.0, st_vfull ? " (the area filled in some)" : "");
    if (st_holds | st_going) fprintf(stderr, "[perf] frame interpolation: %u areas came in over the frames before, gone on from over %u frames\n", st_holds, st_going);
    st_holds = st_going = 0;
    if (st_moved) fprintf(stderr, "[perf] frame interpolation: %u pictures drawn from a newer frame of the game's than they were asked for\n", st_moved);
    if (st_vstill) fprintf(stderr, "[perf] frame interpolation: %u draws' buffers not copied, the game leaves them as they are; %u found no room\n", st_vstill, st_vfull);
    if (st_jruns) fprintf(stderr, "[perf] frame interpolation: %u jumps to other command buffers run again from their copies, %u of them changed by the game by then (0 without PWR_FI_JUMPDIFF=1)\n",
                          st_jruns, st_jdiff);
    if (st_stood) fprintf(stderr, "[perf] frame interpolation: %u places in the world taken for steps, in %u pictures\n", st_stood, st_stood_pics);
    st_stood = st_stood_pics = 0;
    if (aw_pics) {
        fprintf(stderr, "[perf] frame interpolation: %u pictures, %u with a draw away from its place; of %u draws of the world %u over 25, %u over 100, %u over 400\n", aw_pics, aw_bad, aw_draws, aw_n[0], aw_n[1], aw_n[2]);
        aw_pics = aw_bad = aw_draws = aw_n[0] = aw_n[1] = aw_n[2] = 0;
    }
    if (st_cam + st_nocam) { fprintf(stderr, "[perf] frame interpolation: the camera's move found in %u of %u frames\n", st_cam, st_cam + st_nocam); st_cam = st_nocam = 0; }
    if (ow.pics) {
        fprintf(stderr, "[perf] frame interpolation: owners: %u pictures with %u particles (%u new): %u drawn on the way from another's place, %u over 2 pixels off theirs (%.0f on average, the worst %.0f), %u away from both of their own places, in %u pictures\n",
                ow.pics, ow.parts, ow.fresh, ow.other, ow.off, ow.off ? ow.sum / ow.off * 130 : 0.0, ow.worst * 130, ow.away, ow.bad_pics);
        memset(&ow, 0, sizeof ow); ow.seen = ow.bad_seen = ~0u;
    }
    if (st_parts) { fprintf(stderr, "[perf] frame interpolation: %u of %u particles found in the frame before\n", st_parts_paired, st_parts); st_parts = st_parts_paired = 0; }
    if (g_fi_far_count) { fprintf(stderr, "[perf] frame interpolation: %u draws paired far out of line with their alike, drawn as in N\n", g_fi_far_count); g_fi_far_count = 0; }
    if (g_fi_part_count) { fprintf(stderr, "[perf] frame interpolation: %u draws matched with another part of their mesh in the frame before\n", g_fi_part_count); g_fi_part_count = 0; }
    st_jruns = st_jdiff = 0;
    st_pictures = st_draws = st_blended = st_jumps = st_batches = st_frames = st_repeats = st_shifted = 0; st_vcopy = st_vcopies = st_vfull = st_vstill = st_moved = 0; st_ms = st_t = 0;
    pthread_mutex_unlock(&L);
}
