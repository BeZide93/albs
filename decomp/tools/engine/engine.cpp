// Runs one ARM11 function of the 3DS (the game's or ours) on a made-up memory and reports everything it did.
//
// The made-up world needs no types. Every word that no module holds has a value worked out from its address and the
// run's seed, so both versions see the same world however they walk it. When the game's version uses a word as a
// pointer (or as an index, or calls it) and the made-up value can't be one, the word it came from gets a value that
// can, and the run starts over: the world learns its shape from the game's own code.
//
// Chance rarely meets a test like `mode == 0x181`. So steer() also remembers where each compared value came from, gives
// that word the value the test looks for, and keeps the worlds that reach something new.
#include <chrono>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
#include <immintrin.h>

typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64;
typedef int8_t s8; typedef int16_t s16; typedef int32_t s32; typedef int64_t s64;

enum { OK, BUDGET, BAD_ADDRESS, BAD_INSTRUCTION, BAD_CALL, UNSET_STACK, DEPTH };
enum : u32 {
    PAGE = 0x1000,
    HEAP = 0x10000000, HEAP_SIZE = 0x01000000,   // where made-up pointers lead
    STUBS = 0x0C000000, STUBS_SIZE = 0x01000000, // where made-up function pointers lead
    STACK = 0x0E000000, STACK_SIZE = 0x40000,
    PROGRAM = 0x00100000, OURS = 0x00800000, CODE_END = 0x00A00000,
    TLS = 0x0B000000, TLS_SIZE = 0x1000, CONFIG = 0x1FF80000,      // what the system tells every program
    SP0 = STACK + STACK_SIZE - 0x1000,
    STOP = 0x0F000000,
    NONE = 0xFFFFFFFF, JUNK = 0xFFFFFFFE,        // from nowhere; what a register holds that nobody set
    EFFECT = 0xC8000000,                         // + 4 * a call + 0 to 3: the address of a word that the call changes
    FROM_CALL = 0xE0000000, FROM_FCALL = 0xE8000000, FROM_ARG = 0xD0000000, FROM_FARG = 0xD0000100,
    NATIVE = 0x0D000000                          // the compiler's helpers, done here instead of in ARM code
};

struct Page { u8* data; u8* written; bool image; };
struct Call { u32 target, args[4], junk, f[16], fjunk, shape; };
struct Io { u32 addr, size, value; };
struct Write { u32 addr, value, old, real; };       // real: a float instruction stored it
struct Passed { u32 at; u32 key; bool guess; };      // guess: what was called, and so how much it fills, isn't known

static u8* gImage[1 << 20];
// Behind a page's bytes: a bit for each of its words that a module's file covers. The variables behind that are made up.
static bool inImage(u32 a) { const u8* p = gImage[a >> 12]; return p && p[PAGE + (a & 0xFFF) / 32] >> ((a & 0xFFF) / 4 & 7) & 1; }
static Page gPage[1 << 20];
static std::vector<u32> gTouched;
static std::vector<Call> gCalls;
static std::vector<Io> gIo;
static std::vector<Write> gWrites;
static std::vector<Passed> gPassed;
static std::vector<u8> gGave;                     // per call of the game's run: which registers held addresses in the stack
static std::unordered_map<u32, u32> gFix; // word address (or FROM_...) -> value
static u32 gSp = SP0;                           // where the stack starts
static u8 gStackSet[STACK_SIZE];                 // per byte: 1 written, 2 made up
static bool gSaved[STACK_SIZE / 4];              // per word: a register that a function saved at its start
static u32 gStackLow = STACK;                   // the lowest one used since the last reset
static bool gUnset;                             // the run read stack, or worked with a register, that nothing had set
static bool gUnsetResult;                       // the same for the result
static std::unordered_map<u32, u8> gWords;      // how many words of arguments functions take
static u32 gStackFrom[STACK_SIZE / 4];
static std::unordered_map<u32, u32> gKeeps;      // which of r0-r3, s0-s15 a function never touches: the game's compiler counts on it
struct Held { u32 lr, sp, r[8], from[8], s[16], sfrom[16]; };
static std::vector<Held> gHeld;                  // what the checked function has in registers that its callees save
static std::unordered_set<u32> gReturnsThis;    // constructors and destructors: the ABI has them return their object
static std::unordered_map<u32, u8> gKind;       // functions whose result is narrower than a word: 1 bool, 2 u8, 3 s8, 4 u16, 5 s16
static std::unordered_set<u32> gStarts;         // where functions start: made-up pointers can only lead there
struct Outputs { u8 from[8], to[8]; };
static std::unordered_map<u32, Outputs> gOutputs;  // which bytes behind its arguments a function writes
static u8 gStubKind;                            // the same as gKind, for calls through made-up pointers
static bool gStubCalled;
static u32 gArg[8], gArgs;                // the made-up pointers among the arguments
static u32 gSeed, gStatus, gBadAddr, gBadPc, gFixAt, gFixValue;
static bool gLearning, gMock;
static u32 gLo, gHi, gSelfLo, gSelfHi;
struct Guard { u32 lo, hi, word; };
static std::vector<Guard> gGuards;              // code that fills a function's own static table at the first call, and the word that tells
static bool gQuiet;                             // it is running: what it writes isn't recorded with the other writes
static std::vector<Write> gQuietWrites;
static u32 gEnd;                                // a function that never returns: a run is over when it gets there
static bool gEnded;                             // it got there
static std::vector<std::pair<u32, u32>> gSetUps;  // what the game's code called meanwhile, and for which object
static u32 gQuietEnd;                           // where ours goes on after such a call
static u32 TEXT_END = 0x00693000;               // where the game's code ends (see program)
static const u32 SHAPE = 0x0B000FF0;            // ours writes here what the next call through a pointer passes: see shapes in check.py
static u32 gShape;
static u32 gSkipped;                            // a function that does nothing when it is called
struct Back { u32 lr, sp; };
static std::vector<Back> gBools;                // running functions that return a bool
static u32 gOther;                             // other values for all of that, to see what depends on it
static bool gNan;                               // a float that is no number was compared: the game compares their words, and never has one
static bool gOdd;                               // one returned something else than 0 and 1
struct OnStack { u32 word[8]; };
static std::vector<OnStack> gOnStack;           // the arguments of each call that go by the stack; 0x5AFE0004 is none
static std::vector<OnStack> gBelow;             // what the code itself had set of the first words on the stack at each call, meant for it or not
static u8* gCover;
static u32 gDivisions[2];                       // the functions that divide
static bool gVariables;                         // in every fourth group of worlds, variables have other values than at the start
static std::unordered_set<u32> gWritable;       // words of the modules' data that the game changes
static bool gTrack;
static std::unordered_set<u32> gReal;           // words that a float instruction stored
static std::unordered_map<u32, u32> gFloats;    // which of s0-s15 functions take
static std::unordered_map<u32, u32> gNative;    // functions of the game that are helpers of its compiler: what they do
static u32 gFloatArgs[16], gFloatMask;
static bool gRedo;                              // a made-up word that is a float got a likely value: run again
static std::vector<u8> gFeat;                   // per instruction of the function: 1 when it ran, 2 when its condition kept it from running
static u32 gNew;                                // how much of that the last run added
static u32 gObjects;                            // the arguments that are objects, by bit: never NULL; 16 bits further: the ones to leave alone
static u32 gCompared;                           // the constant of the last comparison: how many cases a switch has
static u32 gStride;                             // when set, objects this far apart are alike: lists whose items are all in one state

static u32 mix(u32 a, u32 b)
{
    u64 h = (u64(a) * 0x9E3779B97F4A7C15ull) ^ (u64(b) * 0xC2B2AE3D27D4EB4Full);
    h ^= h >> 29; h *= 0xBF58476D1CE4E5B9ull; h ^= h >> 32;
    return u32(h);
}

static u32 bitsOf(float f) { u32 v; memcpy(&v, &f, 4); return v; }
static float floatOf(u32 v) { float f; memcpy(&f, &v, 4); return f; }

static u32 floatFor(u32 key)
{
    u32 h = mix(key ^ 0xF10A7000, gSeed), v = mix(key ^ 0x0F10A700, gSeed);
    if (gSeed / 2 % 4 == 3 && h % 8 < 7) return h >> 8 & 1 ? 0x3F800000 : 0;
    float sign = v >> 31 ? -1.f : 1.f;
    switch (h % 12) {
    case 0: case 1: return 0;
    case 2: return 0x3F800000;
    case 3: return bitsOf(sign);
    case 4: return bitsOf(sign * .5f);
    case 5: case 6: return bitsOf(sign * float(v % 4096) / 4096.f);
    case 7: case 8: return bitsOf(sign * float(v % 65536) / 256.f);
    case 9: return bitsOf(sign * float(v % 64));
    case 10: return bitsOf(float(v % 1024) / 4.f);
    default: return bitsOf(sign * float(v % 1000000) / 16.f);
    }
}

// Whether a word can be a number that the game works with.
static bool likely(u32 v) { u32 e = v >> 23 & 255; return !(v << 1) || (e > 100 && e < 152); }

// A made-up value: often small, sometimes a pointer, a fixed-point number, two halfwords or anything.
static u32 madeUp(u32 key)
{
    u32 h = mix(key, gSeed), v = mix(key ^ 0x5A5A5A5A, gSeed);
    if (gSeed / 2 % 4 == 3 && h % 8 < 7)
        return h >> 8 & 1;              // every fourth world has little variety, so that things are equal
    switch (h % 16) {
    case 0: case 1: return 0;
    case 2: case 3: return 1;
    case 4: case 5: return v % 9;
    case 6: return u32(-s32(v % 9));
    case 9: if (gArgs) return gArg[v % gArgs];   // objects that know each other
        [[fallthrough]];
    case 7: case 8: return HEAP + (v & (HEAP_SIZE - 1) & ~15u);
    case 10: case 11: case 12: return floatFor(key);
    case 13: return (v % 5) | (v >> 8) % 5 << 8 | (v >> 16) % 5 << 16 | (v >> 24) % 5 << 24;
    case 14: return u32(s32(v) >> (v & 31));
    default: return v;
    }
}

// The address that stands for all that are alike.
static u32 alike(u32 a) { return gStride && a >= HEAP && a < HEAP + HEAP_SIZE + 0x100000 ? HEAP + (a - HEAP) % gStride : a; }

static bool valid(u32 a)
{
    return (a >= PROGRAM && a < CODE_END) || (a >= HEAP && a < HEAP + HEAP_SIZE + 0x100000) || (a >= STACK && a < STACK + STACK_SIZE) ||
           (a >= TLS && a < TLS + TLS_SIZE) || (a >= CONFIG && a < CONFIG + 0x2000);
}

static u32 gData = ~0u;                         // where the variables start

static bool guards(u32 a)
{
    for (auto& g : gGuards) if (g.word == a) return true;
    return false;
}

#define MAX_PAGES 0x10000                       // 256 MB: a run that goes through all of memory doesn't end
static void stop(u32 status, u32 addr);
static Page& page(u32 a)
{
    u32 n = a >> 12;
    Page& p = gPage[n];
    if (p.data)
        return p;
    p.data = (u8*)malloc(PAGE);
    p.written = (u8*)calloc(PAGE / 4, 1);
    gTouched.push_back(n);
    if (gTouched.size() > MAX_PAGES) stop(BUDGET, a);
    u32 base = n << 12;
    for (u32 i = 0; i < PAGE; i += 4) {
        u32 v;
        if (inImage(base + i)) {
            memcpy(p.data + i, gImage[n] + i, 4);
            memcpy(&v, p.data + i, 4);
            bool other = gVariables && gSeed / 8 % 4 == 1 && !guards(base + i);
            if ((gFix.empty() && !other) || (base + i < gData || v) && !gWritable.count(base + i)) continue;
            auto f = gFix.find(base + i);
            v = f != gFix.end() ? f->second : madeUp(base + i);
            if (f != gFix.end() || other && gWritable.count(base + i)) memcpy(p.data + i, &v, 4);
            continue;
        }
        if (base >= STACK && base < STACK + STACK_SIZE)
            v = 0;
        else if (guards(base + i))
            v = 0;              // not set up yet: the game looks at bit 0, clang at the whole byte
        else {
            u32 key = alike(base + i);
            auto f = gFix.empty() ? gFix.end() : gFix.find(key);
            v = f != gFix.end() ? f->second : madeUp(key);
        }
        memcpy(p.data + i, &v, 4);
    }
    return p;
}

struct Cpu {
    u32 r[16];
    u32 from[16];          // where a register's value was loaded from, to know what to correct
    u32 where[16];         // the address of the last word that was loaded into it, whatever it held
    bool n, z, c, v, q, t;
    u32 depth;
    u32 s[32], sfrom[32];  // the float registers, two for a double
    bool fn, fz, fc, fv;   // their comparison's result
    u32 ge;
};
static Cpu C;

static void stop(u32 status, u32 addr)
{
    if (!gStatus) { gStatus = status; gBadAddr = addr; gBadPc = C.r[15]; }
}

static u32 alike(u32 a);
static bool valid(u32 a);
static Page& page(u32 a);
static std::unordered_map<u32, u32> gHeapFrom;   // where the words came from that the run has put into objects
static std::unordered_map<u32, u32> gWhen;       // words that the run has written: how many calls it had made by then

// The function itself put something else there, and called functions since: one of them is meant to have set it.
static bool setByCall(int reg)
{
    if (!gMock || C.from[reg] != NONE) return false;
    u32 a = C.where[reg];
    auto when = gWhen.find(a);
    if (when == gWhen.end() || when->second >= gCalls.size() || !valid(a) || *(u32*)(page(a).data + (a & 0xFFF)) != C.r[reg]) return false;
    u32 k = gCalls.size();
    for (u32 i = when->second; i < gCalls.size() && k == gCalls.size(); i++)
        for (u32 p : gCalls[i].args) if (p >= HEAP && p <= a && a - p < 0x2000) { k = i; break; }
    if (k == gCalls.size() || k >= 1 << 20) return false;
    u32 key = EFFECT + k * 4, n = 0;
    for (; n < 4 && gFix.count(key + n); n++) if (gFix[key + n] == a) return false;
    if (n == 4) return false;
    gFix[key + n] = a;
    gFixAt = alike(a);
    gFixValue = HEAP + (mix(gFixAt ^ 0x4321, gSeed) & (HEAP_SIZE - 1) & ~15u);
    gFix.erase(gFixAt);
    return true;
}

// Comparisons of a made-up word that didn't find it equal: a search that has to find something needs one that does.
struct Unequal { u32 from, by, at, bits; };      // the word, what to add; or which bits (behind at) are to be what
struct Part { u32 at, value, bits; };
static Part gPart[16];                           // where a byte or half word in a register came from
static Unequal gUnequal[16];
static u32 gUnequals;

static std::unordered_set<u32> gForced;         // the words that were made equal: only once each

static void unequal(u32 from, u32 by, u32 at = 0, u32 bits = 32)
{
    if (gUnequals && gUnequal[(gUnequals - 1) % 16].from == from && gUnequal[(gUnequals - 1) % 16].by == by) return;
    gUnequal[gUnequals++ % 16] = { from, by, at, bits };
}

static std::unordered_map<u32, u32> gLess;       // differences of two words, and where the second one came from

static void wantPointer(int rn, int rm)
{
    if (gLearning && rm < 0 && setByCall(rn)) return;
    // Correct the base if it isn't a pointer, else the index.
    int reg = rn;
    bool index = false;
    if (rm >= 0 && valid(C.r[rn]) && C.r[rn] >= PROGRAM) { reg = rm; index = true; }
    else if (rm >= 0 && C.from[rn] >= JUNK && C.from[rm] < JUNK) reg = rm;          // the index comes first
    u32 at = C.from[reg];
    if (gLearning && !index && (at >= JUNK || gFix.count(at))) {                    // the place in a list's node less where the node is in its object
        auto l = gLess.find(C.r[reg]);
        if (l != gLess.end() && !gFix.count(l->second)) {
            gFixAt = l->second;
            gFixValue = mix(l->second, gSeed) % 8 * 4;
            return;
        }
    }
    if (!gLearning || at >= JUNK)
        return;
    gFixAt = at;
    gFixValue = index ? mix(at, gSeed) % 4 : HEAP + (mix(at ^ 0x1234, gSeed) & (HEAP_SIZE - 1) & ~15u);
}

// A made-up base that isn't aligned for the access: nobody passes such pointers.
static bool crooked(int rn, u32 size)
{
    if (!gLearning || rn < 0 || !(C.r[rn] & (size - 1)) || C.r[rn] < PROGRAM || C.from[rn] >= JUNK || gFix.count(C.from[rn])) return false;
    gFixAt = C.from[rn];
    gFixValue = HEAP + (mix(gFixAt ^ 0x1234, gSeed) & (HEAP_SIZE - 1) & ~15u);
    return true;
}

static bool isStack(u32 a) { return a >= STACK && a < STACK + STACK_SIZE; }

// An index that leads out of a table on the stack: the game never has such a number.
static void indexed(u32 a, int rn, int rm)
{
    if (gLearning && rn >= 0 && rm >= 0 && isStack(C.r[rn]) && (!isStack(a) || a >= gSp || gSaved[(a - STACK) / 4])) gOdd = true;
}

static u32 gOverwrite;          // how many bytes a callee fills of what the code itself put behind an address it hands out
struct UnsetRead { u32 at, calls; };
static std::vector<UnsetRead> gUnsetReads;      // stack that was read and that the code itself never wrote, after how many calls
struct RawArgument { u32 call, word, value; };
static std::vector<RawArgument> gRawArguments;  // addresses in the stack among the first words on the stack at a call
static bool gJunkIsFine;        // the game's own code hands on stack that nothing has set, each time

static u32 read(u32 a, u32 size, int rn = -1, int rm = -1)
{
    indexed(a, rn, rm);
    if (crooked(rn, size)) { stop(BAD_ADDRESS, a); return 0; }
    if (a & (size - 1)) {
        u32 v = 0;
        for (u32 i = 0; i < size; i++) v |= read(a + i, 1, rn, rm) << i * 8;
        return v;
    }
    if (!valid(a)) {
        if (rn >= 0) wantPointer(rn, rm);
        stop(BAD_ADDRESS, a);
        return 0;
    }
    Page& p = page(a);
    u32 other = 0;
    if (isStack(a)) {
        if (a < gStackLow) gStackLow = a & ~3u;
        for (u32 b = a; b < a + size; b++) {
            if (gStackSet[b - STACK] != 1 && gUnsetReads.size() < 4096) gUnsetReads.push_back({ b, u32(gCalls.size()) });
            if (gStackSet[b - STACK]) continue;
            // Never written: a callee that only got logged may have been meant to fill it.
            const Passed* best = nullptr;
            for (auto& q : gPassed)
                if (q.at <= b && b - q.at < 0x100 && (!best || q.at >= best->at)) best = &q;
            if (best) {
                gUnset |= best->guess && b - best->at >= 4;
                u32 o = b - best->at, key = best->key ^ (o & ~3u) * 0x10001;
                auto f = gFix.empty() ? gFix.end() : gFix.find(key);
                p.data[b & 0xFFF] = u8((f != gFix.end() ? f->second : madeUp(key)) >> (o & 3) * 8);
                gStackSet[b - STACK] = 2;
                gStackFrom[(b - STACK) / 4] = best->at & 3 || key >= JUNK ? NONE : key;     // it may be meant as a pointer
            } else {
                gUnset = true;
                if (gOther) other = mix(a & ~3u, gOther) >> (a & 3) * 8;
                if (gMock && gLearning && !gJunkIsFine) stop(UNSET_STACK, a);       // clang may load what it won't use: in ours it's no mistake yet
                break;
            }
        }
    }
    u32 v = 0;
    memcpy(&v, p.data + (a & 0xFFF), size);
    if (other) { v ^= other; if (size < 4) v &= (1u << size * 8) - 1; }
    return v;
}

static void write(u32 a, u32 size, u32 v, int rn = -1, int rm = -1, u32 from = NONE)
{
    if (a == SHAPE) { gShape = v; return; }
    indexed(a, rn, rm);
    if (crooked(rn, size)) { stop(BAD_ADDRESS, a); return; }
    if (a & (size - 1)) { for (u32 i = 0; i < size; i++) write(a + i, 1, v >> i * 8 & 0xFF, rn, rm); return; }
    if (!valid(a)) {
        if (rn >= 0) wantPointer(rn, rm);
        stop(BAD_ADDRESS, a);
        return;
    }
    Page& p = page(a);
    if (isStack(a)) {
        if (a < gStackLow) gStackLow = a & ~3u;
        memset(gStackSet + (a - STACK), 1, size);
        gSaved[(a - STACK) / 4] = false;
        gStackFrom[(a - STACK) / 4] = size == 4 ? from : NONE;
    } else if (gLearning && size == 4) {
        if (gMock) gWhen[a] = gCalls.size();
        if (from < JUNK) gHeapFrom[a] = from;
        else if (!gHeapFrom.empty()) gHeapFrom.erase(a);
    } else if (!gHeapFrom.empty())
        gHeapFrom.erase(a & ~3u);
    if (!isStack(a) && p.written[(a & 0xFFF) / 4] != 1 && !(gQuiet && p.written[(a & 0xFFF) / 4])) {
        p.written[(a & 0xFFF) / 4] = gQuiet ? 2 : 1;
        u32 old;
        memcpy(&old, p.data + (a & 0xFFC), 4);
        (gQuiet ? gQuietWrites : gWrites).push_back({ a & ~3u, 0, old, 0 });
    }
    if (!gReal.empty()) gReal.erase(a & ~3u);
    memcpy(p.data + (a & 0xFFF), &v, size);
}

static u32 ror(u32 v, u32 n) { n &= 31; return n ? v >> n | v << (32 - n) : v; }

static u32 loadWord(u32 a, int rn, int rm) { return read(a, 4, rn, rm); }

static u32 sourceOf(u32 a)      // what a word loaded from this address came from
{
    a &= ~3u;
    if (isStack(a)) return gStackFrom[(a - STACK) / 4];
    if (inImage(a)) return gWritable.count(a) || a >= gData && !*(u32*)(page(a).data + (a & 0xFFF)) ? a : NONE;
    if (valid(a) && page(a).written[(a & 0xFFF) / 4]) {
        auto f = gHeapFrom.find(a);
        return f == gHeapFrom.end() ? NONE : f->second;
    }
    if (guards(a)) return NONE;
    return alike(a);
}

// A word that is read as a float. A made-up one that can't be one gets a likely value, and the world is run again.
static u32 readFloat(u32 a, int rn)
{
    u32 v = read(a, 4, rn);
    if (gStatus || !gLearning || likely(v) || a & 3) return v;
    u32 src = sourceOf(a);
    if (src >= JUNK || gFix.count(src)) return v;
    v = gFix[src] = floatFor(src);
    if (!isStack(a)) memcpy(page(a).data + (a & 0xFFF), &v, 4);
    gRedo = true;
    return v;
}

static void setNZ(u32 v) { C.n = v >> 31; C.z = v == 0; }

static u32 addc(u32 a, u32 b, u32 c, bool s)
{
    u64 r = u64(a) + b + c;
    if (s) { setNZ(u32(r)); C.c = r >> 32; C.v = (~(a ^ b) & (a ^ u32(r))) >> 31; }
    return u32(r);
}

static bool cond(u32 c)
{
    switch (c) {
    case 0: return C.z; case 1: return !C.z; case 2: return C.c; case 3: return !C.c;
    case 4: return C.n; case 5: return !C.n; case 6: return C.v; case 7: return !C.v;
    case 8: return C.c && !C.z; case 9: return !C.c || C.z; case 10: return C.n == C.v; case 11: return C.n != C.v;
    case 12: return !C.z && C.n == C.v; case 13: return C.z || C.n != C.v;
    }
    return true;
}

static u32 shift(u32 type, u32 v, u32 n, bool imm, bool& co)
{
    if (imm && n == 0) {
        if (type == 0) return v;
        if (type == 3) { u32 r = v >> 1 | u32(co) << 31; co = v & 1; return r; }
        n = 32;
    }
    if (n == 0) return v;
    switch (type) {
    case 0: co = n <= 32 ? v >> (32 - n) & 1 : 0; return n < 32 ? v << n : 0;
    case 1: co = n <= 32 ? v >> (n - 1) & 1 : 0; return n < 32 ? v >> n : 0;
    case 2: if (n >= 32) { co = v >> 31; return u32(s32(v) >> 31); } co = v >> (n - 1) & 1; return u32(s32(v) >> n);
    default: v = ror(v, n); co = v >> 31; return v;
    }
}

// Go to an address: inside code, back to the caller, or a call that is only logged.
struct Behind { u32 word[32], set[4]; };            // what an argument that points to the stack points to, and which bytes the code set
static std::vector<Behind> gBehind;             // eight for each call: r0 to r3 and the first four on the stack

static Behind behind(u32 at)
{
    Behind b = {};
    if (!isStack(at) || !isStack(at + 15)) return b;
    for (u32 i = 0; i < 128 && isStack(at + i); i++) {
        ((u8*)b.word)[i] = page(at + i).data[at + i & 0xFFF];
        b.set[i / 32] |= u32(gStackSet[at + i - STACK] == 1) << i % 32;
    }
    return b;
}

static void answer(u32 target, u32 lr)
{
    u32 k = u32(gCalls.size());
    u32 junk = 0;
    for (int i = 0; i < 4; i++) junk |= u32(C.from[i] == JUNK) << i;
    Call call = { target, { C.r[0], C.r[1], C.r[2], C.r[3] }, junk, {}, 0, 0 };
    for (int i = 0; i < 16; i++) { call.f[i] = C.s[i]; call.fjunk |= u32(C.sfrom[i] == JUNK) << i; }
    call.shape = gShape;
    gShape = 0;
    gCalls.push_back(call);
    u32 wasR[4], wasFrom[4], wasS[16], wasSFrom[16];
    memcpy(wasR, C.r, 16); memcpy(wasFrom, C.from, 16); memcpy(wasS, C.s, 64); memcpy(wasSFrom, C.sfrom, 64);
    auto keeps = gKeeps.find(target & ~1u);
    auto words = gWords.find(target & ~1u);
    OnStack more;
    for (u32 i = 0; i < 8; i++) {
        u32 a = C.r[13] + 4 * i;
        bool there = words != gWords.end() && i + 4 < words->second && isStack(a + 3) && gStackSet[a - STACK];
        more.word[i] = there ? *(u32*)(page(a).data + (a & 0xFFF)) : 0x5AFE0004;
    }
    gOnStack.push_back(more);
    OnStack below;
    for (u32 i = 0; i < 8; i++) {
        u32 a = C.r[13] + 4 * i;
        below.word[i] = isStack(a + 3) && gStackSet[a - STACK] == 1 ? *(u32*)(page(a).data + (a & 0xFFF)) : 0x5AFE0004;
    }
    gBelow.push_back(below);
    for (u32 i = 0; i < 8; i++) {
        u32 a = C.r[13] + 4 * i;
        if (!isStack(a + 3) || gStackSet[a - STACK] != 1) continue;
        u32 v = *(u32*)(page(a).data + (a & 0xFFF));
        if (isStack(v) && v > a) gRawArguments.push_back({ k, i, v });
    }
    for (int i = 0; i < 4; i++) gBehind.push_back(behind(C.r[i]));
    for (int i = 0; i < 4; i++) gBehind.push_back(behind(more.word[i]));
    auto outputs = gOutputs.find(target & ~1u);
    u8 gave = 0;
    for (int i = 0; i < 4; i++) gave |= (isStack(C.r[i]) && C.from[i] != JUNK) << i;
    if (gLearning) {
        gGave.resize(k + 1);
        gGave[k] = gave;
    }
    // Nobody knows how many arguments the function takes: what only ours has in a register is left over.
    u8 left = words == gWords.end() && !gLearning && k < gGave.size() ? gave & ~gGave[k] : 0;
    for (int i = 0; i < 8; i++) {
        u32 at = i < 4 ? C.r[i] : more.word[i - 4];
        if (i < 4 && left >> i & 1) continue;
        if (outputs != gOutputs.end() && outputs->second.from[i] == 255) continue;      // it only reads there
        if (isStack(at) && (i >= 4 || C.from[i] != JUNK) && (words == gWords.end() || i < words->second)) {
            // What an earlier call had put there may be something else now, and so is what the function is known to write.
            u32 end = std::min(at + 0x100, STACK + STACK_SIZE), from = 1, to = 0;
            if (outputs != gOutputs.end()) from = at + outputs->second.from[i], to = at + outputs->second.to[i];
            for (auto& q : gPassed)
                if (q.at > at) end = std::min(end, q.at);
            for (u32 b = at; b < end; b++)
                if (gStackSet[b - STACK] == 2) gStackSet[b - STACK] = 0;
            for (u32 b = from; b < to && b < STACK + STACK_SIZE; b++) gStackSet[b - STACK] = 0;
            for (u32 b = at; b < at + gOverwrite && b < STACK + STACK_SIZE; b++) gStackSet[b - STACK] = 0;
            if (from < to)
                gPassed.erase(std::remove_if(gPassed.begin(), gPassed.end(), [&](const Passed& q) { return q.at > at && q.at < to; }), gPassed.end());
            gPassed.push_back({ at, mix(k * 8 + i, 0x77777777), !gMock });
        }
    }
    for (int i = gReturnsThis.count(target & ~1u); i < 2; i++) {
        u32 key = FROM_CALL | k * 2 + i;
        auto f = gFix.find(key);
        C.r[i] = f != gFix.end() ? f->second : madeUp(key);
        C.from[i] = key;
    }
    bool stub = target >= STUBS && target < STUBS + STUBS_SIZE;
    gStubCalled |= stub;
    auto kind = gKind.find(target & ~1u);
    u32 what = stub ? gStubKind : kind != gKind.end() ? kind->second : 0;
    if (what != 6 && !gReturnsThis.count(target & ~1u)) C.from[1] = JUNK;       // no second word of a result
    switch (what) {
    case 1: C.r[0] = C.r[0] >> 4 ? C.r[0] >> 4 & 1 : C.r[0] & 1; break;
    case 2: C.r[0] = u8(C.r[0]); break;
    case 3: C.r[0] = u32(s8(C.r[0])); break;
    case 4: C.r[0] = u16(C.r[0]); break;
    case 5: C.r[0] = u32(s16(C.r[0])); break;
    }
    // What a call may destroy holds made-up values: code that relies on them would differ.
    for (int i = 2; i < 4; i++) { C.r[i] = (mix(k, 0xDEAD0000 + i) ^ gOther) | 1; C.from[i] = JUNK; }
    C.r[12] = (mix(k, 0xDEAD000C) ^ gOther) | 1; C.from[12] = JUNK;
    for (u32 i = 0; i < 16; i++) {
        u32 key = FROM_FCALL | k * 4 + i;
        auto f = i < 4 ? gFix.find(key) : gFix.end();
        C.s[i] = i >= 4 ? 0x5AFE2000 + i ^ gOther : f != gFix.end() ? f->second : floatFor(key);
        C.sfrom[i] = i < 4 ? key : JUNK;
    }
    for (u32 i = 0; gMock && i < 4; i++) {
        auto e = gFix.find(EFFECT + k * 4 + i);
        if (e == gFix.end()) break;
        u32 a = e->second, key = alike(a);
        auto f = gFix.find(key);
        u32 v = f != gFix.end() ? f->second : madeUp(key);
        Page& p = page(a);
        memcpy(p.data + (a & 0xFFF), &v, 4);
        p.written[(a & 0xFFF) / 4] = 0;
        if (gLearning) gWhen.erase(a), gHeapFrom.erase(a);
    }
    if (what == 7) {                                                            // a double
        double d = floatOf(C.s[0]);
        memcpy(C.s, &d, 8);
        C.sfrom[0] = C.sfrom[1] = NONE;
    }
    if (keeps != gKeeps.end()) {
        for (int i = 0; i < 4; i++) if (keeps->second >> i & 1) C.r[i] = wasR[i], C.from[i] = wasFrom[i];
        for (int i = 0; i < 16; i++) if (keeps->second >> (4 + i) & 1) C.s[i] = wasS[i], C.sfrom[i] = wasSFrom[i];
    }
    if (lr >= STUBS && lr < STUBS + STUBS_SIZE) { C.r[15] = STOP; gEnded = true; return; }      // it left for another program
    C.r[15] = lr & ~1u;
    C.t = lr & 1;
}

// The compiler's own helpers (division, floats) always run: clang calls them at other times.
static std::vector<std::pair<u32, u32>> gHelpers;
static bool isHelper(u32 a)
{
    for (auto& r : gHelpers) if (a >= r.first && a < r.second) return true;
    return false;
}

// What the compiler's helpers do. Their arguments are in the integer registers.
enum { N_NOTHING, N_IDIV, N_IDIVMOD, N_UDIV, N_UDIVMOD, N_LDIVMOD, N_ULDIVMOD, N_COPY, N_CLEAR, N_SET_EABI, N_SET, N_D2LZ, N_D2ULZ, N_F2LZ, N_F2ULZ,
       N_L2D, N_UL2D, N_L2F, N_UL2F, N_LSL, N_LSR, N_ASR, N_ZERO, N_DIVMOD_Q, N_UDIVMOD_Q };

static void native(u32 what)
{
    u32 a = C.r[0], b = C.r[1], n = C.r[2];
    u64 x = u64(b) << 32 | a, y = u64(C.r[3]) << 32 | n;
    auto two = [](u64 v) { C.r[0] = u32(v); C.r[1] = u32(v >> 32); C.from[0] = C.from[1] = NONE; };
    double d; memcpy(&d, &x, 8);
    float f = floatOf(a);
    auto toLong = [](double v, bool sign) -> u64 {
        if (v != v) return 0;
        if (sign) return v >= 9223372036854775808.0 ? ~0ull >> 1 : v < -9223372036854775808.0 ? 1ull << 63 : u64(s64(v));
        return v >= 18446744073709551616.0 ? ~0ull : v <= -1 ? 0 : v >= 9223372036854775808.0 ? u64(s64(v - 9223372036854775808.0)) + (1ull << 63) : u64(s64(v));
    };
    if ((what >= N_IDIV && what <= N_UDIVMOD && !b) || (what >= N_LDIVMOD && what <= N_ULDIVMOD && !y)) gOdd = true;    // the game never divides by 0
    switch (what) {
    case N_IDIV: C.r[0] = b ? u32(s64(s32(a)) / s32(b)) : 0; C.from[0] = NONE; break;
    case N_IDIVMOD: two(b ? u64(u32(s64(s32(a)) / s32(b))) | u64(u32(s64(s32(a)) % s32(b))) << 32 : u64(a) << 32); break;
    case N_UDIV: C.r[0] = b ? a / b : 0; C.from[0] = NONE; break;
    case N_UDIVMOD: two(b ? u64(a / b) | u64(a % b) << 32 : u64(a) << 32); break;
    case N_LDIVMOD: case N_ULDIVMOD: {
        u64 q = 0, r = x;
        if (y && what == N_ULDIVMOD) q = x / y, r = x % y;
        else if (y == ~0ull) q = 0 - x, r = 0;
        else if (y) q = u64(s64(x) / s64(y)), r = u64(s64(x) % s64(y));
        two(q); C.r[2] = u32(r); C.r[3] = u32(r >> 32); C.from[2] = C.from[3] = NONE;
        return;
    }
    case N_COPY: case N_CLEAR: case N_SET_EABI: case N_SET: {
        u32 size = what == N_CLEAR || what == N_SET_EABI ? b : n, value = what == N_SET_EABI ? n : what == N_SET ? b : 0;
        if (size > 0x40000) { if (gLearning) gOdd = true; stop(BUDGET, size); return; }
        bool down = what == N_COPY && a > b && a < b + size;                    // memmove
        for (u32 k = 0; k < size && !gStatus;) {
            u32 i = down ? size - 1 - k : k, step = !down && !((a + i) & 3) && (what != N_COPY || !((b + i) & 3)) && size - i >= 4 ? 4 : 1;
            u32 v = what == N_COPY ? read(b + i, step, 1) : (value & 0xFF) * 0x01010101;
            u32 from = what == N_COPY && step == 4 ? sourceOf(b + i) : NONE;
            bool real = what == N_COPY && gReal.count(b + i & ~3u);
            if (!gStatus) write(a + i, step, step == 4 ? v : v & 0xFF, 0, -1, from);
            if (real && step == 4) gReal.insert(a + i);
            k += step;
        }
        break;
    }
    case N_D2LZ: two(toLong(d, true)); break;
    case N_D2ULZ: two(toLong(d, false)); break;
    case N_F2LZ: two(toLong(f, true)); break;
    case N_F2ULZ: two(toLong(f, false)); break;
    case N_L2D: d = double(s64(x)); memcpy(&x, &d, 8); two(x); break;
    case N_UL2D: d = double(x); memcpy(&x, &d, 8); two(x); break;
    case N_L2F: C.r[0] = bitsOf(float(s64(x))); C.from[0] = NONE; break;
    case N_UL2F: C.r[0] = bitsOf(float(x)); C.from[0] = NONE; break;
    case N_LSL: two(n > 63 ? 0 : x << n); break;
    case N_LSR: two(n > 63 ? 0 : x >> n); break;
    case N_ASR: two(u64(s64(x) >> std::min(n, 63u))); break;
    case N_ZERO: C.r[0] = 0; C.from[0] = NONE; break;
    }
    // What a helper may destroy can't be relied on.
    for (int i : { 2, 3, 12 }) { C.r[i] = 0x5AFE3000 + i ^ gOther; C.from[i] = JUNK; }
    if (what == N_IDIV || what == N_UDIV) { C.r[1] = 0x5AFE3001 ^ gOther; C.from[1] = JUNK; }
}

static std::vector<std::pair<u32, u32>> gOpen;       // helpers that run even when calls are only logged: what they call gets logged

static bool isOpen(u32 a)
{
    for (auto& r : gOpen)
        if (a == r.first || (a > r.first && a < r.second && C.r[15] >= r.first && C.r[15] < r.second + 8)) return true;
    return false;
}

static bool isCode(u32 a) { return (a >= PROGRAM && a < TEXT_END) || (a >= OURS && a < CODE_END); }

static void jump(u32 a, bool call, int reg)   // C.r[14] is set already for calls
{
    if ((a & ~1u) == STOP) { C.r[15] = STOP; return; }
    u32 at = a & ~1u;
    if (call && gSkipped && at == gSkipped) { C.r[15] = C.r[14] & ~1u; C.t = C.r[14] & 1; return; }
    if (at == gEnd && at) { answer(at, STOP); C.r[0] = 0x5AFE0004; gEnded = true; return; }
    if (call && gQuiet && gLearning && C.r[14] > gLo && C.r[14] <= gHi) gSetUps.push_back({ at, C.r[0] });
    if (call && !gLearning && !gQuiet)
        for (auto& s : gSetUps)
            if (s.first == at && s.second == C.r[0]) { gQuiet = true; gQuietEnd = C.r[14] & ~1u; }
    u32 helper = ~0u;
    if (at >= NATIVE && at < NATIVE + 0x100) helper = (at - NATIVE) / 4;
    else if (auto n = gNative.find(at); n != gNative.end()) helper = n->second;
    if (helper != ~0u && (call || reg != 14)) { u32 lr = C.r[14]; native(helper); C.r[15] = lr & ~1u; C.t = lr & 1; return; }
    bool inside = gQuiet || isOpen(at) || isHelper(at) || isHelper(C.r[15]) || (at >= gLo && at < gHi) || (at >= gSelfLo && at < gSelfHi);
    if (at >= STUBS && at < STUBS + STUBS_SIZE) { answer(at, C.r[14]); return; }
    bool lost = reg >= 0 && reg < 14 && gLearning && C.from[reg] < JUNK;      // a made-up pointer
    if (lost || !isCode(at) || !inImage(at)) {
        if (reg >= 0 && gLearning && C.from[reg] < JUNK) {
            gFixAt = C.from[reg];
            gFixValue = STUBS + (C.from[reg] & 0xFFC) + (mix(C.from[reg] & ~0xFFFu, gSeed) & 0xFF) * 0x1000;
        }
        else if (gMock && isCode(at) && (call || reg != 14)) { answer(at | (a & 1), C.r[14]); return; }     // an overlay that isn't loaded
        stop(BAD_CALL, a);
        return;
    }
    if (gMock && !inside) {
        // A call, or a jump to another function at the end of this one.
        bool ret = !call && reg == 14;
        if (!ret) { answer(at | (a & 1), C.r[14]); return; }
    }
    if (call && gLearning && C.r[14] > gLo && C.r[14] <= gHi) {
        auto words = gWords.find(at);
        for (u32 i = 0; words != gWords.end() && i < words->second && i < 4; i++) gUnset |= C.from[i] == JUNK;
        auto floats = gFloats.find(at);
        for (u32 i = 0; floats != gFloats.end() && i < 16; i++) gUnset |= floats->second >> i & 1 && C.sfrom[i] == JUNK;
    }
    if (call && gLearning && !C.r[1] && (at == gDivisions[0] || at == gDivisions[1])) gOdd = true;     // the game never divides by 0
    if (call && gBools.size() < 100) {
        auto kind = gKind.find(at);
        if (kind != gKind.end() && kind->second == 1) gBools.push_back({ C.r[14] & ~1u, C.r[13] });
    }
    if (call && !(at >= gLo && at < gHi) && !(at >= gSelfLo && at < gSelfHi) && !(at >= OURS && at < CODE_END)) {
        u32 back = C.r[14] & ~1u;
        if ((back > gLo && back <= gHi) || (back > gSelfLo && back <= gSelfHi)) {       // what it saves, or stores by mistake, is the same for both
            Held h = { back, C.r[13] };
            for (int i = 0; i < 8; i++) { h.r[i] = C.r[4 + i]; h.from[i] = C.from[4 + i]; C.r[4 + i] = 0x5AFE0004 + i; C.from[4 + i] = JUNK; }
            for (int i = 0; i < 16; i++) { h.s[i] = C.s[16 + i]; h.sfrom[i] = C.sfrom[16 + i]; C.s[16 + i] = 0x5AFE1010 + i; C.sfrom[16 + i] = JUNK; }
            gHeld.push_back(h);
        }
    }
    C.t = a & 1;
    C.r[15] = at;
}

// ---- floats: rounded towards zero, small ones are 0, one kind of NaN, as the 3DS runs its programs
static u32 real(float f) { return f != f ? 0x7FC00000 : bitsOf(f); }
static double doubleAt(u32 i) { double d; memcpy(&d, C.s + i, 8); return d; }
static void putDouble(u32 i, double d)
{
    u64 v = 0x7FF8000000000000ull;
    if (d == d) memcpy(&v, &d, 8);
    C.s[i] = u32(v); C.s[i + 1] = u32(v >> 32); C.sfrom[i] = C.sfrom[i + 1] = NONE;
}
static void compared(double a, double b)
{
    if (a != a || b != b) gNan = true;
    C.fn = a < b; C.fz = a == b; C.fc = !(a < b); C.fv = a != a || b != b;
}
static u32 toInt(double v, bool sign)
{
    if (v != v) return 0;
    if (sign) return v >= 2147483647.0 ? 0x7FFFFFFF : v <= -2147483648.0 ? 0x80000000 : u32(s32(v));
    return v >= 4294967295.0 ? ~0u : v <= 0 ? 0 : u32(s64(v));
}
static float flushed(float f) { u32 v = bitsOf(f); return v & 0x7F800000 ? f : floatOf(v & 0x80000000); }

static void writeFloat(u32 a, u32 v, int rn, u32 from) { write(a, 4, v, rn, -1, from); if (!gStatus) gReal.insert(a & ~3u); }

static void vfp(u32 op, u32 pc)
{
    u32 k = op >> 25 & 7, rn = op >> 16 & 15, rd = op >> 12 & 15, rm = op & 15;
    bool twice = op >> 8 & 1;
    u32 d = twice ? rd * 2 : rd * 2 | (op >> 22 & 1), n = twice ? rn * 2 : rn * 2 | (op >> 7 & 1), m = twice ? rm * 2 : rm * 2 | (op >> 5 & 1);
    C.r[15] = pc + 4;
    if (k == 6) {
        u32 base = rn == 15 ? pc + 8 : C.r[rn], imm = (op & 0xFF) * 4;
        bool up = op >> 23 & 1, pre = op >> 24 & 1, wb = op >> 21 & 1, load = op >> 20 & 1;
        if (!pre && !up) {                              // two registers at once
            if ((op & 0x0FE00000) != 0x0C400000) { stop(BAD_INSTRUCTION, op); return; }
            if (load) { C.r[rd] = C.s[m]; C.r[rn] = C.s[m + 1]; C.from[rd] = C.sfrom[m]; C.from[rn] = C.sfrom[m + 1]; }
            else { C.s[m] = C.r[rd]; C.s[m + 1] = C.r[rn]; C.sfrom[m] = C.from[rd]; C.sfrom[m + 1] = C.from[rn]; }
            return;
        }
        u32 count = pre && !wb ? 1 + twice : (op & 0xFF) & ~u32(twice), a = pre && !wb ? (up ? base + imm : base - imm) : up ? base : base - imm;
        for (u32 i = 0; i < count && d + i < 32; i++, a += 4) {
            if (load) {
                u32 v = twice ? read(a, 4, rn) : readFloat(a, rn);
                C.s[d + i] = v; C.sfrom[d + i] = gStatus || rn == 15 ? NONE : sourceOf(a);
            } else {
                writeFloat(a, C.s[d + i], rn, C.sfrom[d + i]);
                if (rn == 13 && wb && isStack(a)) gSaved[(a - STACK) / 4] = true;
            }
        }
        if (wb) C.r[rn] = up ? base + imm : base - imm;
        return;
    }
    if (op & 0x10) {                                    // between the registers
        u32 what = op >> 21 & 7;
        bool load = op >> 20 & 1;
        if (what == 7) {
            if (load && rn == 1) {
                if (rd == 15) { C.n = C.fn; C.z = C.fz; C.c = C.fc; C.v = C.fv; }
                else { C.r[rd] = 0x03C00000 | u32(C.fn) << 31 | u32(C.fz) << 30 | u32(C.fc) << 29 | u32(C.fv) << 28; C.from[rd] = NONE; }
            } else if (load) { C.r[rd] = 0; C.from[rd] = NONE; }
            else gIo.push_back({ 0xCA000000 | rn, 4, C.r[rd] });
            return;
        }
        if (what > 1 || (what && !twice)) { stop(BAD_INSTRUCTION, op); return; }
        n += what;
        if (load) { C.r[rd] = C.s[n]; C.from[rd] = C.sfrom[n]; } else { C.s[n] = C.r[rd]; C.sfrom[n] = C.from[rd]; }
        return;
    }
    u32 what = (op >> 20 & 8) | (op >> 19 & 6) | (op >> 6 & 1);     // bits 23, 21, 20, 6
    if (what != 15) {
        if (what > 8) { stop(BAD_INSTRUCTION, op); return; }
        if (twice) {
            double a = doubleAt(n), b = doubleAt(m), c = doubleAt(d), p = a * b;
            putDouble(d, what == 0 ? c + p : what == 1 ? c - p : what == 2 ? p - c : what == 3 ? -p - c : what == 4 ? p : what == 5 ? -p : what == 6 ? a + b : what == 7 ? a - b : a / b);
            return;
        }
        float a = floatOf(C.s[n]), b = floatOf(C.s[m]), c = floatOf(C.s[d]), p = floatOf(real(a * b));
        C.s[d] = real(what == 0 ? c + p : what == 1 ? c - p : what == 2 ? p - c : what == 3 ? -p - c : what == 4 ? p : what == 5 ? -p : what == 6 ? a + b : what == 7 ? a - b : a / b);
        if (gLearning && (C.s[d] & 0x7FFFFFFF) > 0x7F800000) gOdd = true;       // no number: the game never has one (it often compares floats as whole numbers)
        C.sfrom[d] = NONE;
        return;
    }
    bool top = op >> 7 & 1;
    u32 sm = rm * 2 | (op >> 5 & 1), sd = rd * 2 | (op >> 22 & 1);  // the side that is no double
    switch (rn) {
    case 0:
        if (!top) { for (u32 i = 0; i <= twice; i++) C.s[d + i] = C.s[m + i], C.sfrom[d + i] = C.sfrom[m + i]; }
        else { if (twice) C.s[d] = C.s[m]; C.s[d + twice] = C.s[m + twice] & 0x7FFFFFFF; C.sfrom[d] = C.sfrom[d + twice] = NONE; }
        return;
    case 1:
        if (!top) { if (twice) C.s[d] = C.s[m]; C.s[d + twice] = C.s[m + twice] ^ 0x80000000; C.sfrom[d] = C.sfrom[d + twice] = NONE; }
        else if (twice) putDouble(d, _mm_cvtsd_f64(_mm_sqrt_pd(_mm_set1_pd(doubleAt(m)))));
        else { C.s[d] = real(_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(floatOf(C.s[m]))))); C.sfrom[d] = NONE; }
        return;
    case 4: case 5:
        if (twice) compared(doubleAt(d), rn == 5 ? 0 : doubleAt(m));
        else compared(flushed(floatOf(C.s[d])), rn == 5 ? 0 : flushed(floatOf(C.s[m])));
        return;
    case 7:
        if (!top) break;
        if (twice) { C.s[sd] = real(float(doubleAt(m))); C.sfrom[sd] = NONE; }
        else putDouble(rd * 2, double(flushed(floatOf(C.s[m]))));
        return;
    case 8:
        if (twice) putDouble(d, top ? double(s32(C.s[sm])) : double(C.s[sm]));
        else { C.s[d] = bitsOf(top ? float(s32(C.s[sm])) : float(C.s[sm])); C.sfrom[d] = NONE; }
        return;
    case 12: case 13:
        C.s[sd] = toInt(twice ? doubleAt(m) : double(floatOf(C.s[m])), rn == 13);
        C.sfrom[sd] = NONE;
        return;
    }
    stop(BAD_INSTRUCTION, op);
}

// The instructions for parts of a register that came with ARMv6.
static void media(u32 op)
{
    u32 one = op >> 20 & 31, two = op >> 5 & 7, rn = op >> 16 & 15, rd = op >> 12 & 15, rs = op >> 8 & 15, rm = op & 15;
    u32 a = C.r[rn], b = C.r[rm], r = 0;
    if (one < 8) {
        u32 how = one & 3;
        bool sign = !(one & 4), bytes = two == 4 || two == 7;
        if (!how || two == 5 || two == 6) { stop(BAD_INSTRUCTION, op); return; }
        u32 width = bytes ? 8 : 16, mask = bytes ? 0xFF : 0xFFFF, ge = 0;
        for (u32 i = 0; i < 32 / width; i++) {
            u32 j = two == 1 || two == 2 ? 1 - i : i;
            bool minus = two == 3 || two == 7 || (two == 1 && !i) || (two == 2 && i);
            s32 x = a >> i * width & mask, y = b >> j * width & mask;
            if (sign) { x = bytes ? s8(x) : s16(x); y = bytes ? s8(y) : s16(y); }
            s32 v = minus ? x - y : x + y, lo = sign ? -s32(mask + 1) / 2 : 0, hi = sign ? s32(mask) / 2 : s32(mask);
            bool g = sign || minus ? v >= 0 : v > s32(mask);
            if (g) ge |= (bytes ? 1 : 3) << (bytes ? i : i * 2);
            if (how == 2) v = std::min(std::max(v, lo), hi);
            if (how == 3) v >>= 1;
            r |= (u32(v) & mask) << i * width;
        }
        if (how == 1) C.ge = ge;
        C.r[rd] = r; C.from[rd] = NONE;
        return;
    }
    if (one < 16) {
        u32 imm = op >> 7 & 31, rot = ror(b, (op >> 10 & 3) * 8), add = rn == 15 ? 0 : a;
        if (two == 3) {
            switch (one) {
            case 8: r = ((u32(s8(rot)) & 0xFFFF) + (add & 0xFFFF) & 0xFFFF) | (u32(s8(rot >> 16)) + (add >> 16)) << 16; break;
            case 10: r = u32(s32(s8(rot))) + add; break;
            case 11: r = u32(s32(s16(rot))) + add; break;
            case 12: r = ((rot & 0xFF) + (add & 0xFFFF) & 0xFFFF) | ((rot >> 16 & 0xFF) + (add >> 16)) << 16; break;
            case 14: r = (rot & 0xFF) + add; break;
            case 15: r = (rot & 0xFFFF) + add; break;
            default: stop(BAD_INSTRUCTION, op); return;
            }
        } else if (one == 8 && !(two & 1))
            r = two & 2 ? (a & 0xFFFF0000) | (u32(s32(b) >> (imm ? imm : 31)) & 0xFFFF) : (a & 0xFFFF) | (b << imm & 0xFFFF0000);
        else if (one == 8 && two == 5) { for (int i = 0; i < 4; i++) r |= (C.ge >> i & 1 ? a : b) & 0xFFu << i * 8; }
        else if (one == 11 && two == 1) r = __builtin_bswap32(b);
        else if (one == 11 && two == 5) r = (b & 0x00FF00FF) << 8 | (b >> 8 & 0x00FF00FF);
        else if (one == 15 && two == 5) r = u32(s32(s16(__builtin_bswap16(u16(b)))));
        else if ((one == 10 || one == 14) && two == 1) {
            s32 hi = one == 10 ? (1 << (rn & 15)) - 1 : (1 << (rn & 15)) - 1, lo = one == 10 ? -(1 << (rn & 15)) : 0;
            r = (u32(std::min(std::max(s32(s16(b)), lo), hi)) & 0xFFFF) | u32(std::min(std::max(s32(s16(b >> 16)), lo), hi)) << 16;
        } else if (one >= 10 && !(two & 1)) {               // ssat, usat
            bool sign = one < 14;
            s64 v = two & 2 ? s32(b) >> (imm ? imm : 31) : s32(b << imm), bits = op >> 16 & 31;
            s64 hi = (s64(1) << bits) - 1, lo = sign ? -(s64(1) << bits) : 0;
            r = u32(std::min(std::max(v, lo), hi)); C.q |= v < lo || v > hi;
        } else { stop(BAD_INSTRUCTION, op); return; }
        C.r[rd] = r; C.from[rd] = NONE;
        return;
    }
    u32 c = C.r[rs];
    if (one == 16 || one == 20) {
        u32 y = two & 1 ? ror(c, 16) : c;
        s64 p = s64(s16(b)) * s16(y), q = s64(s16(b >> 16)) * s16(y >> 16), v = two & 2 ? p - q : p + q;
        if (one == 16) C.r[rn] = u32(v) + (rd == 15 ? 0 : C.r[rd]);
        else { u64 t = (u64(a) << 32 | C.r[rd]) + u64(v); C.r[rd] = u32(t); C.r[rn] = u32(t >> 32); C.from[rd] = NONE; }
    } else if (one == 21) {
        s64 p = s64(s32(b)) * s32(c), v = rd == 15 ? p : two & 4 ? s64(u64(C.r[rd]) << 32) - p : s64(u64(C.r[rd]) << 32) + p;
        C.r[rn] = u32(u64(v + (two & 1 ? 0x80000000ll : 0)) >> 32);
    } else if (one == 24 && !two) {
        for (int i = 0; i < 4; i++) r += u32(std::abs(s32(b >> i * 8 & 0xFF) - s32(c >> i * 8 & 0xFF)));
        C.r[rn] = r + (rd == 15 ? 0 : C.r[rd]);
    } else { stop(BAD_INSTRUCTION, op); return; }
    C.from[rn] = NONE;
}

static void arm(u32 op)
{
    u32 pc = C.r[15];
    C.r[15] = pc + 8;
    u32 cc = op >> 28;
    #define NEXT() do { if (C.r[15] == pc + 8) C.r[15] = pc + 4; } while (0)
    if (cc == 15) {
        if ((op & 0xFE000000) == 0xFA000000) {
            u32 t = pc + 8 + (s32(op << 8) >> 6) + (op >> 23 & 2);
            C.r[14] = pc + 4;
            jump(t | 1, true, -1);
            return;
        }
        if ((op & 0xFD70F000) == 0xF550F000 || op == 0xF57FF01F) { C.r[15] = pc + 4; return; }        // pld, clrex
        stop(BAD_INSTRUCTION, op);
        return;
    }
    if (cc != 14 && !cond(cc)) { C.r[15] = pc + 4; return; }
    u32 k = op >> 25 & 7, rn = op >> 16 & 15, rd = op >> 12 & 15, rs = op >> 8 & 15, rm = op & 15;
    if (k == 5) {
        u32 t = pc + 8 + (s32(op << 8) >> 6);
        if (op & 1 << 24) { C.r[14] = pc + 4; jump(t, true, -1); }
        else jump(t, false, -1);
        return;
    }
    if ((k == 6 || (k == 7 && !(op & 1 << 24))) && (op & 0xE00) == 0xA00) { vfp(op, pc); return; }
    if (k == 3 && op & 0x10) { media(op); NEXT(); return; }
    if (k == 0 && (op & 0x0FFFFFD0) == 0x012FFF10) {
        u32 t = C.r[rm];
        if (op & 0x20) C.r[14] = pc + 4;
        jump(t, op & 0x20 || (rm != 14 && C.r[14] == pc + 4), rm);
        return;
    }
    if (k == 0 && (op & 0x90) == 0x90) {
        if (!(op & 0x60)) {
            u32 which = op >> 20 & 15;
            if (op & 1 << 24 && which >= 8) {           // STREX, LDREX: nothing comes between
                u32 a = C.r[rn], size = which < 10 ? 4 : which < 12 ? 8 : which < 14 ? 1 : 2;
                if (which & 1) {
                    u32 v = read(a, std::min(size, 4u), rn);
                    C.from[rd] = size == 4 && !gStatus ? sourceOf(a) : NONE;
                    C.r[rd] = v;
                    if (size == 8) { C.r[rd + 1] = read(a + 4, 4, rn); C.from[rd + 1] = NONE; }
                } else {
                    write(a, std::min(size, 4u), size == 1 ? u8(C.r[rm]) : size == 2 ? u16(C.r[rm]) : C.r[rm], rn, -1, C.from[rm]);
                    if (size == 8) write(a + 4, 4, C.r[rm + 1], rn, -1, C.from[rm + 1]);
                    C.r[rd] = 0; C.from[rd] = NONE;
                }
            } else if (which == 4 && !(op & 1 << 24)) { // UMAAL
                u64 r = u64(C.r[rm]) * C.r[rs] + C.r[rd] + C.r[rn];
                C.r[rd] = u32(r); C.r[rn] = u32(r >> 32); C.from[rd] = C.from[rn] = NONE;
            } else if (op & 1 << 24) {                  // SWP
                u32 a = C.r[rn], size = op & 1 << 22 ? 1 : 4;
                u32 v = size == 4 ? loadWord(a, rn, -1) : read(a, 1, rn);
                write(a, size, C.r[rm], rn);
                C.r[rd] = v; C.from[rd] = NONE;
            } else {
                u32 a = C.r[rm], b = C.r[rs];
                if (op & 1 << 23) {
                    u64 r = op & 1 << 22 ? u64(s64(s32(a)) * s32(b)) : u64(a) * b;
                    if (op & 1 << 21) r += u64(C.r[rn]) << 32 | C.r[rd];
                    C.r[rd] = u32(r); C.r[rn] = u32(r >> 32);
                    C.from[rd] = C.from[rn] = NONE;
                    if (op & 1 << 20) { C.n = r >> 63; C.z = r == 0; }
                } else {
                    u32 r = a * b + (op & 1 << 21 ? C.r[rd] : 0);
                    C.r[rn] = r; C.from[rn] = NONE;
                    if (op & 1 << 20) setNZ(r);
                }
            }
            NEXT();
            return;
        }
        u32 off = op & 1 << 22 ? (op >> 4 & 0xF0) | (op & 15) : C.r[rm];
        int ri = op & 1 << 22 ? -1 : int(rm);
        u32 base = C.r[rn], end = op & 1 << 23 ? base + off : base - off, a = op & 1 << 24 ? end : base;
        u32 sh = op >> 5 & 3;
        if (op & 1 << 20) {
            u32 v = sh == 1 ? read(a, 2, rn, ri) : sh == 2 ? u32(s32(s8(read(a, 1, rn, ri)))) : u32(s32(s16(read(a, 2, rn, ri))));
            if (!(op & 1 << 24) || op & 1 << 21) C.r[rn] = end;
            C.r[rd] = v;
            C.from[rd] = NONE;
            gPart[rd] = { a, v, sh == 1 ? 16u : 0u };
        } else if (sh == 1) {
            write(a, 2, C.r[rd], rn, ri);
            if (!(op & 1 << 24) || op & 1 << 21) C.r[rn] = end;
        } else if (sh == 2) {                           // LDRD
            u32 lo = read(a, 4, rn, ri), hi = read(a + 4, 4, rn, ri);
            u32 fl = sourceOf(a), fh = sourceOf(a + 4);
            if (!(op & 1 << 24) || op & 1 << 21) C.r[rn] = end;
            C.r[rd] = lo; C.r[rd + 1] = hi; C.from[rd] = fl; C.from[rd + 1] = fh;
        } else {
            write(a, 4, C.r[rd], rn, ri, C.from[rd]); write(a + 4, 4, C.r[rd + 1], rn, ri, C.from[rd + 1]);
            if (!(op & 1 << 24) || op & 1 << 21) C.r[rn] = end;
        }
        NEXT();
        return;
    }
    if (k == 0 && (op & 0x01900000) == 0x01000000) {    // MRS, MSR, CLZ, saturating and halfword multiplies
        u32 o = op >> 21 & 3;
        s32 a = s32(C.r[rm]), b = s32(C.r[rs]);
        if ((op & 0xF0) == 0) {
            if (o & 1) { u32 v = C.r[rm]; if (op & 1 << 16) gIo.push_back({ 0xC8000000, 4, v & 0xFF }); if (op & 1 << 19) { C.n = v >> 31; C.z = v >> 30 & 1; C.c = v >> 29 & 1; C.v = v >> 28 & 1; C.q = v >> 27 & 1; } }
            else { C.r[rd] = u32(C.n) << 31 | u32(C.z) << 30 | u32(C.c) << 29 | u32(C.v) << 28 | u32(C.q) << 27 | (madeUp(0xC8000000) & 0xC0) | 0x1F; C.from[rd] = NONE; }
        } else if ((op & 0xF0) == 0x10 && o == 3) {
            C.r[rd] = a ? __builtin_clz(u32(a)) : 32; C.from[rd] = NONE;
        } else if ((op & 0xF0) == 0x50) {
            auto sat = [](s64 v) { if (v > 0x7FFFFFFF) { C.q = true; return s64(0x7FFFFFFF); } if (v < -0x80000000ll) { C.q = true; return -0x80000000ll; } return v; };
            s64 y = s32(C.r[rn]);
            if (o & 2) y = sat(y * 2);
            C.r[rd] = u32(sat(o & 1 ? a - y : a + y)); C.from[rd] = NONE;
        } else if ((op & 0x90) == 0x80) {
            s32 y = op & 0x40 ? b >> 16 : s16(b);
            s32 x = op & 0x20 ? a >> 16 : s16(a);
            if (o == 1) {
                u32 r = u32(s64(a) * y >> 16);
                if (!(op & 0x20)) r += C.r[rd];
                C.r[rn] = r;
            } else if (o == 2) {
                u64 r = (u64(C.r[rn]) << 32 | C.r[rd]) + u64(s64(x) * y);
                C.r[rd] = u32(r); C.r[rn] = u32(r >> 32); C.from[rd] = NONE;
            } else
                C.r[rn] = u32(x * y) + (o == 0 ? C.r[rd] : 0);
            C.from[rn] = NONE;
        } else
            stop(BAD_INSTRUCTION, op);
        NEXT();
        return;
    }
    if (k == 1 && (op & 0x01B00000) == 0x01200000) {     // MSR immediate
        if (op & 1 << 16) gIo.push_back({ 0xC8000000, 4, op & 0xFF });
        NEXT();
        return;
    }
    if (k <= 1) {
        bool co = C.c;
        u32 b;
        int only = -1;                                  // the register the result is a plain copy or offset of
        if (k == 1) {
            u32 rot = (op >> 8 & 15) * 2;
            b = ror(op & 0xFF, rot);
            if (rot) co = b >> 31;
        } else if (op & 0x10) {
            u32 v = rm == 15 ? pc + 12 : C.r[rm];
            b = shift(op >> 5 & 3, v, C.r[rs] & 0xFF, false, co);
        } else {
            b = shift(op >> 5 & 3, C.r[rm], op >> 7 & 31, true, co);
        }
        u32 a = rn == 15 && k == 0 && op & 0x10 ? pc + 12 : C.r[rn], o = op >> 21 & 15, r = 0;
        bool s = op >> 20 & 1, logic = false;
        switch (o) {
        case 0: case 8: r = a & b; logic = true; break;
        case 1: case 9: r = a ^ b; logic = true; break;
        case 10:
            if (gLearning && a != b && (k == 1 || !(op & 0xFF0))) {
                if (C.from[rn] < JUNK) unequal(C.from[rn], b - a);
                else if (k == 0 && C.from[rm] < JUNK) unequal(C.from[rm], a - b);
                else if (k == 1 && gPart[rn].bits && gPart[rn].value == a && !(b >> gPart[rn].bits))
                    unequal(sourceOf(gPart[rn].at), b, (gPart[rn].at & 3) * 8, gPart[rn].bits);
            }
            [[fallthrough]];
        case 2: r = addc(a, ~b, 1, s); break;
        case 3: r = addc(b, ~a, 1, s); break;
        case 4: case 11: r = addc(a, b, 0, s); break;
        case 5: r = addc(a, b, C.c, s); break;
        case 6: r = addc(a, ~b, C.c, s); break;
        case 7: r = addc(b, ~a, C.c, s); break;
        case 12: r = a | b; logic = true; break;
        case 13: r = b; logic = true; break;
        case 14: r = a & ~b; logic = true; break;
        case 15: r = ~b; logic = true; break;
        }
        if (s && logic) { setNZ(r); C.c = co; }
        if (o < 8 || o > 11) {
            if (o == 13 && k == 0) only = rm;            // also shifted: an index is corrected through it
            else if ((o == 4 || o == 2) && k == 1) only = rn;
            else if (o == 4 && k == 0) only = valid(a) && a >= HEAP ? int(rn) : valid(b) && b >= HEAP ? int(rm) : C.from[rn] >= JUNK && C.from[rm] < JUNK ? int(rm) : int(rn);
            else if (o == 2 && k == 0 && C.from[rn] < JUNK && !(op & 0xFF0)) {
                only = rn;
                if (gLearning && C.from[rm] < JUNK && gLess.size() < 4096) gLess[r] = C.from[rm];
            }
            u32 from = only >= 0 ? C.from[only] : NONE;
            if (rd == 15) {
                C.r[15] = pc;
                if (o == 13 && k == 0 && !(op & 0xFF0)) jump(r, C.r[14] == pc + 4 && rm != 14, rm);
                else { C.r[15] = r & ~3u; }
                return;
            }
            C.r[rd] = r; C.from[rd] = from;
            if (o == 13 && k == 0) C.where[rd] = C.where[rm];
        }
        NEXT();
        return;
    }
    if (k == 2 || k == 3) {
        bool co = C.c;
        if (k == 3 && op & 0x10) { stop(BAD_INSTRUCTION, op); return; }
        u32 off = k == 2 ? op & 0xFFF : shift(op >> 5 & 3, C.r[rm], op >> 7 & 31, true, co);
        int ri = k == 2 ? -1 : int(rm);
        u32 base = C.r[rn], end = op & 1 << 23 ? base + off : base - off, a = op & 1 << 24 ? end : base;
        bool wb = !(op & 1 << 24) || op & 1 << 21, byte = op & 1 << 22;
        if (op & 1 << 20) {
            u32 v = byte ? read(a, 1, rn, ri) : loadWord(a, rn, ri);
            u32 from = byte || gStatus ? NONE : sourceOf(a);
            if (wb) C.r[rn] = end;
            if (rd == 15) { C.from[15] = from; jump(v, C.r[14] == pc + 4, 15); return; }
            C.r[rd] = v; C.from[rd] = from;
            if (!byte) C.where[rd] = a;
            gPart[rd] = { a, v, byte ? 8u : 0u };
        } else {
            u32 v = rd == 15 ? pc + 12 : C.r[rd];
            write(a, byte ? 1 : 4, v, rn, ri, C.from[rd]);
            if (wb) C.r[rn] = end;
        }
        NEXT();
        return;
    }
    if (k == 4) {
        u32 list = op & 0xFFFF, count = __builtin_popcount(list), base = C.r[rn];
        bool up = op >> 23 & 1, pre = op >> 24 & 1, load = op >> 20 & 1;
        u32 a = up ? base + (pre ? 4 : 0) : base - count * 4 + (pre ? 0 : 4);
        u32 end = up ? base + count * 4 : base - count * 4, target = 0;
        bool toPc = false;
        u32 vals[16], from[16];
        for (int i = 0; i < 16; i++) if (list >> i & 1) {
            if (load) { vals[i] = read(a, 4, rn); from[i] = gStatus ? NONE : sourceOf(a); C.where[i] = a; }
            else {
                write(a, 4, i == 15 ? pc + 12 : C.r[i], rn, -1, C.from[i]);
                if (rn == 13 && op >> 14 & 1 && isStack(a)) gSaved[(a - STACK) / 4] = true;
                if (rn == 13 && i < 4 && C.from[i] == JUNK && isStack(a) && !gStatus) memset(gStackSet + (a - STACK), 0, 4);      // only makes room
            }
            a += 4;
        }
        if (op & 1 << 21) C.r[rn] = end;
        if (load) for (int i = 0; i < 16; i++) if (list >> i & 1) {
            if (i == 15) { toPc = true; target = vals[15]; }
            else { C.r[i] = vals[i]; C.from[i] = from[i]; }
        }
        if (toPc) { C.r[15] = pc; C.r[14] = target; jump(target, false, 14); return; }
        NEXT();
        return;
    }
    if ((op & 0x0F000000) == 0x0F000000) {
        C.r[14] = C.r[14];
        u32 lr = C.r[14], from = C.from[14];
        answer(0xF0000000 | (op & 0xFF), pc + 4);
        C.r[14] = lr; C.from[14] = from;
        return;
    }
    if ((op & 0x0F000010) == 0x0E000010 && rs == 15) {
        u32 key = 0xC0000000 | (op & 0x00EF00EF);
        if (op & 1 << 20) { if (rd != 15) { C.r[rd] = rn == 13 ? TLS : madeUp(key); C.from[rd] = NONE; } }
        else gIo.push_back({ rn == 7 ? key & ~0xE0u : key, 4, rn == 7 ? 0 : C.r[rd] });     // c7: a barrier, whatever the register holds
        NEXT();
        return;
    }
    stop(BAD_INSTRUCTION, op);
}

static void thumb(u32 op)
{
    u32 pc = C.r[15];
    u32 rd = op & 7, rs = op >> 3 & 7, rn = op >> 6 & 7;
    C.r[15] = pc + 2;
    #define SET(r_, v_, f_) do { u32 v__ = (v_); C.r[r_] = v__; C.from[r_] = (f_); } while (0)
    switch (op >> 12) {
    case 0: case 1:
        if ((op >> 11) < 3) {
            bool co = C.c;
            u32 v = shift(op >> 11 & 3, C.r[rs], op >> 6 & 31, true, co);
            setNZ(v); C.c = co; SET(rd, v, C.from[rs]);
        } else {
            u32 b = op & 0x400 ? rn : C.r[rn];
            SET(rd, op & 0x200 ? addc(C.r[rs], ~b, 1, true) : addc(C.r[rs], b, 0, true), C.from[rs]);
        }
        return;
    case 2: case 3: {
        u32 r = op >> 8 & 7, i = op & 0xFF;
        switch (op >> 11 & 3) {
        case 0: setNZ(i); SET(r, i, NONE); break;
        case 1: addc(C.r[r], ~i, 1, true); break;
        case 2: SET(r, addc(C.r[r], i, 0, true), C.from[r]); break;
        case 3: SET(r, addc(C.r[r], ~i, 1, true), C.from[r]); break;
        }
        return;
    }
    case 4:
        if (op & 0x800) {
            u32 a = ((pc + 4) & ~3u) + (op & 0xFF) * 4;
            SET(op >> 8 & 7, read(a, 4), NONE);
            return;
        }
        if (op & 0x400) {
            u32 d = rd | (op >> 4 & 8), m = op >> 3 & 15, v = m == 15 ? pc + 4 : C.r[m], dv = d == 15 ? pc + 4 : C.r[d];
            switch (op >> 8 & 3) {
            case 0: v += dv; if (d == 15) C.r[15] = v & ~1u; else SET(d, v, C.from[d]); break;
            case 1: addc(dv, ~v, 1, true); break;
            case 2: if (d == 15) C.r[15] = v & ~1u; else SET(d, v, m == 15 ? NONE : C.from[m]); break;
            case 3: {
                if (op & 0x80) C.r[14] = (pc + 2) | 1;
                C.r[15] = pc;
                jump(v, op & 0x80, m == 15 ? -1 : int(m));
                break;
            }
            }
            return;
        }
        {
            u32 a = C.r[rd], b = C.r[rs], r = 0;
            bool co = C.c, keep = true;
            switch (op >> 6 & 15) {
            case 0: r = a & b; break;
            case 1: r = a ^ b; break;
            case 2: r = shift(0, a, b & 0xFF, false, co); C.c = co; break;
            case 3: r = shift(1, a, b & 0xFF, false, co); C.c = co; break;
            case 4: r = shift(2, a, b & 0xFF, false, co); C.c = co; break;
            case 5: r = addc(a, b, C.c, true); break;
            case 6: r = addc(a, ~b, C.c, true); break;
            case 7: r = shift(3, a, b & 0xFF, false, co); C.c = co; break;
            case 8: r = a & b; keep = false; break;
            case 9: r = addc(0, ~b, 1, true); break;
            case 10: addc(a, ~b, 1, true); return;
            case 11: addc(a, b, 0, true); return;
            case 12: r = a | b; break;
            case 13: r = a * b; break;
            case 14: r = a & ~b; break;
            case 15: r = ~b; break;
            }
            setNZ(r);
            if (keep) SET(rd, r, NONE);
        }
        return;
    case 5: {
        u32 a = C.r[rs] + C.r[rn];
        switch (op >> 9 & 7) {
        case 0: write(a, 4, C.r[rd], rs, rn, C.from[rd]); break;
        case 1: write(a, 2, C.r[rd], rs, rn); break;
        case 2: write(a, 1, C.r[rd], rs, rn); break;
        case 3: SET(rd, u32(s32(s8(read(a, 1, rs, rn)))), NONE); break;
        case 4: { u32 v = loadWord(a, rs, rn); SET(rd, v, gStatus ? NONE : sourceOf(a)); break; }
        case 5: SET(rd, read(a, 2, rs, rn), NONE); break;
        case 6: SET(rd, read(a, 1, rs, rn), NONE); break;
        case 7: SET(rd, u32(s32(s16(read(a, 2, rs, rn)))), NONE); break;
        }
        return;
    }
    case 6: {
        u32 a = C.r[rs] + (op >> 6 & 31) * 4;
        if (op & 0x800) { u32 v = loadWord(a, rs, -1); SET(rd, v, gStatus ? NONE : sourceOf(a)); }
        else write(a, 4, C.r[rd], rs, -1, C.from[rd]);
        return;
    }
    case 7: {
        u32 a = C.r[rs] + (op >> 6 & 31);
        if (op & 0x800) SET(rd, read(a, 1, rs), NONE); else write(a, 1, C.r[rd], rs);
        return;
    }
    case 8: {
        u32 a = C.r[rs] + (op >> 6 & 31) * 2;
        if (op & 0x800) SET(rd, read(a, 2, rs), NONE); else write(a, 2, C.r[rd], rs);
        return;
    }
    case 9: {
        u32 a = C.r[13] + (op & 0xFF) * 4, r = op >> 8 & 7;
        if (op & 0x800) { u32 v = loadWord(a, 13, -1); SET(r, v, gStatus ? NONE : sourceOf(a)); }
        else write(a, 4, C.r[r], 13, -1, C.from[r]);
        return;
    }
    case 10: SET(op >> 8 & 7, (op & 0x800 ? C.r[13] : (pc + 4) & ~3u) + (op & 0xFF) * 4, NONE); return;
    case 11:
        if ((op & 0xF00) == 0) { C.r[13] += op & 0x80 ? -((op & 0x7F) * 4) : (op & 0x7F) * 4; return; }
        if ((op & 0x600) == 0x400) {
            u32 list = op & 0xFF, sp = C.r[13];
            if (op & 0x800) {
                for (int i = 0; i < 8; i++) if (list >> i & 1) { u32 v = read(sp, 4, 13); SET(i, v, gStatus ? NONE : sourceOf(sp)); sp += 4; }
                if (op & 0x100) {
                    u32 t = read(sp, 4, 13);
                    C.r[13] = sp + 4; C.r[15] = pc; C.r[14] = t;
                    jump(t, false, 14);
                    return;
                }
                C.r[13] = sp;
            } else {
                sp -= (__builtin_popcount(list) + (op >> 8 & 1)) * 4;
                C.r[13] = sp;
                for (int i = 0; i < 8; i++) if (list >> i & 1) { write(sp, 4, C.r[i], 13, -1, C.from[i]); sp += 4; }
                if (op & 0x100) write(sp, 4, C.r[14], 13, -1, C.from[14]);
            }
            return;
        }
        break;
    case 12: {
        u32 b = op >> 8 & 7, a = C.r[b];
        for (int i = 0; i < 8; i++) if (op >> i & 1) {
            if (op & 0x800) { u32 v = read(a, 4, b); if (i != int(b)) SET(i, v, gStatus ? NONE : sourceOf(a)); else { a += 4; C.r[i] = v; b = 8; continue; } }
            else write(a, 4, C.r[i], b, -1, C.from[i]);
            a += 4;
        }
        if (b < 8) C.r[b] = a;
        return;
    }
    case 13:
        if ((op & 0xF00) == 0xF00) {
            u32 lr = C.r[14], from = C.from[14];
            answer(0xF0000000 | (op & 0xFF), (pc + 2) | 1);
            C.r[14] = lr; C.from[14] = from;
            return;
        }
        if (cond(op >> 8 & 15)) C.r[15] = pc + 4 + s32(s8(op)) * 2;
        return;
    case 14:
        if (!(op & 0x800)) { C.r[15] = pc; jump((pc + 4 + (s32(op << 21) >> 20)) | 1, false, -1); return; }
        break;
    case 15:
        if (!(op & 0x800)) {
            u32 nx = read(pc + 2, 2), t = pc + 4 + (s32(op << 21) >> 9) + (nx & 0x7FF) * 2;
            C.r[14] = (pc + 4) | 1;
            C.r[15] = pc;
            if ((nx >> 11) == 0x1F) { jump(t | 1, true, -1); return; }
            if ((nx >> 11) == 0x1D) { jump(t & ~3u, true, -1); return; }
        }
        break;
    }
    stop(BAD_INSTRUCTION, op);
}

// Where a register's value came from: a field of a word, and what was done to it since.
struct Op { u32 kind, c, old; };
struct Src {
    u32 at = NONE, word = 0;
    u8 sh = 0, bits = 32, sgn = 0, n = 0;
    bool real = false;                              // floats were calculated on the way
    Op ops[6];
};
struct Want { u64 key; u32 at, word; };
enum { ADD, AND, XOR, SHL, SHR, ASR, RSB, FADD, FRSB, FMUL, FDIVR, FABS, FSQRT, STOF, UTOF, FTOS, FTOU };

static Src gSrc[16], gSSrc[32];
static std::unordered_map<u32, Src> gStackSrc;
struct Stored { Src src; u32 size; };
static std::unordered_map<u32, Stored> gStored;     // what the code put into memory, by address, outside the stack
static std::vector<Want> gWants;
static bool gRepairing;                         // see repair()
static std::vector<Src> gLoads;                 // what was read then
static u32 gSalt, gFlagsAt;

static u32 forward(const Op& o, u32 v)
{
    switch (o.kind) {
    case ADD: return v + o.c;
    case AND: return v & o.c;
    case XOR: return v ^ o.c;
    case SHL: return v << o.c;
    case SHR: return v >> o.c;
    case ASR: return u32(s32(v) >> o.c);
    case FADD: return real(floatOf(v) + floatOf(o.c));
    case FRSB: return real(floatOf(o.c) - floatOf(v));
    case FMUL: return real(floatOf(v) * floatOf(o.c));
    case FDIVR: return real(floatOf(o.c) / floatOf(v));
    case FABS: return v & 0x7FFFFFFF;
    case FSQRT: return real(std::sqrt(floatOf(v)));
    case STOF: return bitsOf(float(s32(v)));
    case UTOF: return bitsOf(float(v));
    case FTOS: return toInt(floatOf(v), true);
    case FTOU: return toInt(floatOf(v), false);
    default: return o.c - v;
    }
}

static Src then(Src s, u32 kind, u32 c, u32 old)
{
    if (s.at == NONE) return s;
    if (s.n == 6) { s.at = NONE; return s; }
    s.real |= kind >= FADD;
    s.ops[s.n++] = { kind, c, old };
    return s;
}

static u32 field(const Src& s, u32 word)
{
    u32 v = word >> s.sh;
    if (s.bits == 32) return v;
    v &= (1u << s.bits) - 1;
    return s.sgn && v >> (s.bits - 1) ? v | ~0u << s.bits : v;
}

static u8 gArgKind[16];                         // the arguments that are narrower than a word, numbered as in gKind

static bool fits(u32 v, u8 kind)
{
    switch (kind) {
    case 1: return v <= 1;
    case 2: return v <= 0xFF;
    case 3: return s32(v) == s8(v);
    case 4: return v <= 0xFFFF;
    case 5: return s32(v) == s16(v);
    default: return true;
    }
}

static void want(const Src& s, u32 value, u64 key)
{
    if (s.at == NONE) return;
    u32 v = value;
    for (int i = s.n; i-- > 0;) {
        const Op& o = s.ops[i];
        switch (o.kind) {
        case ADD: v -= o.c; break;
        case AND: v = (v & o.c) | (o.old & ~o.c); break;
        case XOR: v ^= o.c; break;
        case SHL: v = v >> o.c | (o.old & ~(~0u >> o.c)); break;
        case SHR: case ASR: v = v << o.c | (o.old & ((1u << o.c) - 1)); break;
        case FADD: v = real(floatOf(v) - floatOf(o.c)); break;
        case FRSB: v = real(floatOf(o.c) - floatOf(v)); break;
        case FMUL: if (!(o.c << 1)) return; v = real(floatOf(v) / floatOf(o.c)); break;
        case FDIVR: if (!(v << 1)) return; v = real(floatOf(o.c) / floatOf(v)); break;
        case FABS: v |= o.old & 0x80000000; break;
        case FSQRT: v = real(floatOf(v) * floatOf(v)); break;
        case STOF: v = toInt(floatOf(v), true); break;
        case UTOF: v = toInt(floatOf(v), false); break;
        case FTOS: v = bitsOf(float(s32(v))); break;
        case FTOU: v = bitsOf(float(v)); break;
        default: v = o.c - v;
        }
    }
    u32 mask = s.bits == 32 ? ~0u : (1u << s.bits) - 1, word = (s.word & ~(mask << s.sh)) | (v & mask) << s.sh;
    u32 r = field(s, word);
    for (int i = 0; i < s.n; i++) r = forward(s.ops[i], r);
    if ((s.at & ~15u) == FROM_ARG && !fits(word, gArgKind[s.at & 15])) return;
    if (!word && (s.at & ~31u) == FROM_ARG && gObjects >> (s.at & 31) & 1) return;
    if ((s.at & ~15u) == FROM_ARG && gObjects >> (16 + (s.at & 15)) & 1) return;
    if ((r == value || (s.real && std::abs(s64(s32(r)) - s32(value)) < 4096)) && word != s.word) gWants.push_back({ key, s.at, word });
}

static Src loaded(u32 a, u32 bits, bool sgn)
{
    Src s;
    u32 at = a & ~3u;
    if (isStack(at)) {
        auto f = gStackSrc.find(at);
        u8 set = gStackSet[a - STACK];
        if (set == 1) return bits == 32 && f != gStackSrc.end() ? f->second : s;
        // What a callee that only got logged was meant to fill (see read): it can be changed like what a call returns.
        u32 key = NONE;
        if (set == 2) key = gStackFrom[(at - STACK) / 4];
        else {
            const Passed* best = nullptr;
            for (auto& q : gPassed)
                if (q.at <= at && at - q.at < 0x100 && (!best || q.at >= best->at)) best = &q;
            if (best && !(best->at & 3)) key = best->key ^ (at - best->at) * 0x10001;
        }
        if (key >= JUNK) return s;
        auto fix = gFix.find(key);
        s.at = key; s.word = fix != gFix.end() ? fix->second : madeUp(key);
        s.sh = (a & 3) * 8; s.bits = bits; s.sgn = sgn;
        return s;
    }
    if (!valid(at)) return s;
    {
        if (inImage(at) && !gWritable.count(at)) return s;
        Page& p = page(at);
        if (p.written[(at & 0xFFF) / 4]) {
            auto f = gStored.find(a);
            if (f == gStored.end() || f->second.size != bits) return s;
            u32 v = *(u32*)(p.data + (at & 0xFFF)) >> (a & 3) * 8;
            s = f->second.src;
            if (bits < 32 && !sgn) s = then(s, AND, (1u << bits) - 1, v);
            else if (bits < 32) s = then(then(s, SHL, 32 - bits, v), ASR, 32 - bits, v << (32 - bits));
            return s;
        }
        memcpy(&s.word, p.data + (at & 0xFFF), 4);
    }
    s.at = alike(at); s.sh = u8((a & 3) * 8); s.bits = u8(bits); s.sgn = sgn;
    if (bits == 32) s.sh = 0;
    if (gRepairing) gLoads.push_back(s);
    return s;
}

static void stored(u32 a, u32 bits, const Src& s)
{
    for (u32 i = a & ~3u; i < (a & ~3u) + 4; i++) if (i == a || bits == 32 || (i ^ a) < bits / 8) gStored.erase(i);
    gStored[a] = { s, bits };
}

// The same for the float registers.
static void wantFloat(const Src& s, u32 other, u64 key)
{
    if (s.at == NONE || floatOf(other) != floatOf(other)) return;
    float f = floatOf(other), step = std::max(std::fabs(f) / 4, 1.f);
    want(s, other, key);
    want(s, bitsOf(f + step), key | 1);
    want(s, bitsOf(f - step), key | 2);
    want(s, bitsOf(f + step / 64), key | 3);
    want(s, bitsOf(f - step / 64), key | 4);
}

static void trackFloat(u32 op, u32 pc, const u32* before, const u32* was)
{
    u32 k = op >> 25 & 7, rn = op >> 16 & 15, rd = op >> 12 & 15, rm = op & 15;
    bool twice = op >> 8 & 1;
    u32 d = twice ? rd * 2 : rd * 2 | (op >> 22 & 1), n = twice ? rn * 2 : rn * 2 | (op >> 7 & 1), m = twice ? rm * 2 : rm * 2 | (op >> 5 & 1);
    const Src none{};
    if (k == 6) {
        u32 base = rn == 15 ? pc + 8 : before[rn], imm = (op & 0xFF) * 4;
        bool up = op >> 23 & 1, pre = op >> 24 & 1, wb = op >> 21 & 1, load = op >> 20 & 1;
        if (!pre && !up) {
            if (load) { gSrc[rd] = gSSrc[m]; gSrc[rn] = gSSrc[m + 1 & 31]; } else { gSSrc[m] = gSrc[rd]; gSSrc[m + 1 & 31] = gSrc[rn]; }
            return;
        }
        u32 count = pre && !wb ? 1 + twice : (op & 0xFF) & ~u32(twice), a = pre && !wb ? (up ? base + imm : base - imm) : up ? base : base - imm;
        for (u32 i = 0; i < count && d + i < 32; i++, a += 4) {
            if (load) gSSrc[d + i] = twice ? none : loaded(a, 32, false);
            else if (isStack(a)) gStackSrc[a & ~3u] = gSSrc[d + i];
            else stored(a, 32, gSSrc[d + i]);
        }
        if (wb) gSrc[rn] = none;
        return;
    }
    if (op & 0x10) {
        if ((op >> 21 & 7) == 7) { if (op >> 20 & 1 && rd != 15) gSrc[rd] = none; return; }
        n += op >> 21 & 1;
        if (op >> 20 & 1) gSrc[rd] = gSSrc[n]; else gSSrc[n] = gSrc[rd];
        return;
    }
    u32 what = (op >> 20 & 8) | (op >> 19 & 6) | (op >> 6 & 1);
    if (twice) {
        if (what == 15 && (rn == 4 || rn == 5)) return;
        if (what == 15 && (rn == 7 || rn > 8)) gSSrc[rd * 2 | (op >> 22 & 1)] = none;
        else gSSrc[d] = gSSrc[d + 1 & 31] = none;
        return;
    }
    Src x = gSSrc[n], y = gSSrc[m], z = gSSrc[d], r;
    u32 a = was[n], b = was[m], c = was[d], p = real(floatOf(a) * floatOf(b)), minus = 0x80000000;
    Src product = x.at != NONE ? then(x, FMUL, b, a) : then(y, FMUL, a, b);
    if (what != 15) {
        switch (what) {
        case 0: r = z.at != NONE ? then(z, FADD, p, c) : then(product, FADD, c, p); break;
        case 1: r = z.at != NONE ? then(z, FADD, p ^ minus, c) : then(product, FRSB, c, p); break;
        case 2: r = z.at != NONE ? then(z, FRSB, p, c) : then(product, FADD, c ^ minus, p); break;
        case 4: r = product; break;
        case 5: r = then(product, XOR, minus, p); break;
        case 6: r = x.at != NONE ? then(x, FADD, b, a) : then(y, FADD, a, b); break;
        case 7: r = x.at != NONE ? then(x, FADD, b ^ minus, a) : then(y, FRSB, a, b); break;
        case 8: r = x.at != NONE ? then(x, FMUL, real(1.f / floatOf(b)), a) : then(y, FDIVR, a, b); break;
        }
        gSSrc[d] = r;
        return;
    }
    bool top = op >> 7 & 1;
    if (rn == 4 || rn == 5) {
        gFlagsAt = pc;
        if (pc < gLo || pc >= gHi) return;
        u64 key = u64(pc) << 8;
        wantFloat(z, rn == 5 ? 0 : b, key);
        if (rn == 4) wantFloat(y, c, key | 8);
        return;
    }
    if (rn == 7) { gSSrc[rd * 2] = gSSrc[rd * 2 + 1] = none; return; }
    gSSrc[d] = rn == 0 ? (top ? then(y, FABS, 0, b) : y) : rn == 1 ? (top ? then(y, FSQRT, 0, b) : then(y, XOR, minus, b)) :
               rn == 8 ? then(y, top ? STOF : UTOF, 0, b) : then(y, rn == 13 ? FTOS : FTOU, 0, b);
}

// Follow what an instruction did to the registers, and note what its comparison would need to go another way.
static void track(u32 op, u32 pc, const u32* before, const u32* was, size_t calls)
{
    u32 k = op >> 25 & 7, rn = op >> 16 & 15, rd = op >> 12 & 15, rm = op & 15;
    bool in = pc >= gLo && pc < gHi;
    const Src none{};
    if (gStatus) return;
    if (gCalls.size() != calls) {
        for (int i : { 1, 2, 3, 12 }) gSrc[i] = none;
        gSrc[0] = none;
        for (u32 i = 0; i < 16; i++) { gSSrc[i] = none; if (i < 4 && C.sfrom[i] < JUNK) { gSSrc[i].at = C.sfrom[i]; gSSrc[i].word = C.s[i]; } }
        if (!gReturnsThis.count(gCalls.back().target & ~1u)) { gSrc[0].at = FROM_CALL | u32(calls) * 2; gSrc[0].word = C.r[0]; }
        return;
    }
    if (k == 5 || (k == 0 && (op & 0x0FFFFFD0) == 0x012FFF10)) return;
    if ((k == 6 || (k == 7 && !(op & 1 << 24))) && (op & 0xE00) == 0xA00) { trackFloat(op, pc, before, was); return; }
    if (k == 3 && op & 0x10) {
        u32 one = op >> 20 & 31;
        if (one < 16 && rn == 15 && (op >> 5 & 7) == 3 && !(op & 0xC00)) {          // sxtb, sxth, uxtb, uxth
            u32 bits = one & 1 ? 16 : 8, v = before[rm];
            gSrc[rd] = one >= 14 ? then(gSrc[rm], AND, (1u << bits) - 1, v) : one >= 10 && one < 12 ? then(then(gSrc[rm], SHL, 32 - bits, v), ASR, 32 - bits, v << (32 - bits)) : none;
        } else { gSrc[rd] = none; if (one >= 16) gSrc[rn] = none; }
        return;
    }
    if (k == 0 && (op & 0x90) == 0x90) {
        if (!(op & 0x60)) { if (op & 1 << 24) gSrc[rd] = none; else gSrc[rn] = gSrc[rd] = none; return; }
        u32 off = op & 1 << 22 ? (op >> 4 & 0xF0) | (op & 15) : before[rm], base = before[rn];
        u32 a = op & 1 << 24 ? (op & 1 << 23 ? base + off : base - off) : base, sh = op >> 5 & 3;
        if (!(op & 1 << 24) || op & 1 << 21) gSrc[rn] = none;
        if (op & 1 << 20) gSrc[rd] = loaded(a, sh == 2 ? 8 : 16, sh != 1);
        else if (sh == 1 && !isStack(a)) stored(a, 16, gSrc[rd]);
        else if (sh == 2) { gSrc[rd] = loaded(a, 32, false); gSrc[(rd + 1) & 15] = loaded(a + 4, 32, false); }
        else if (sh == 3 && isStack(a)) { gStackSrc[a & ~3u] = gSrc[rd]; gStackSrc[(a & ~3u) + 4] = gSrc[(rd + 1) & 15]; }
        else if (isStack(a)) gStackSrc.erase(a & ~3u);
        return;
    }
    if (k == 0 && (op & 0x01900000) == 0x01000000) { gSrc[rd] = none; if ((op & 0x90) == 0x80) gSrc[rn] = none; return; }
    if (k == 1 && (op & 0x01B00000) == 0x01200000) return;
    if (k <= 1) {
        u32 b, o = op >> 21 & 15, a = rn == 15 ? pc + 8 : before[rn];
        Src x = rn == 15 ? none : gSrc[rn], y;
        if (k == 1) b = ror(op & 0xFF, (op >> 8 & 15) * 2);
        else {
            bool co = false;
            u32 v = rm == 15 ? pc + 8 : before[rm], type = op >> 5 & 3, n = op >> 7 & 31;
            if (op & 0x10) b = shift(type, v, before[op >> 8 & 15] & 0xFF, false, co);
            else {
                b = shift(type, v, n, true, co);
                if (rm != 15) y = gSrc[rm];
                if (n && type < 3) y = then(y, SHL + type, n, v);
                else if (n || type) y = none;
            }
        }
        Src r;
        switch (o) {
        case 0: case 8: r = x.at != NONE ? then(x, AND, b, a) : then(y, AND, a, b); break;
        case 14: r = x.at != NONE ? then(x, AND, ~b, a) : none; break;
        case 1: case 9: r = x.at != NONE ? then(x, XOR, b, a) : then(y, XOR, a, b); break;
        case 4: case 11: r = x.at != NONE ? then(x, ADD, b, a) : then(y, ADD, a, b); break;
        case 2: case 10: r = x.at != NONE ? then(x, ADD, 0 - b, a) : then(y, RSB, a, b); break;
        case 3: r = x.at != NONE ? then(x, RSB, b, a) : then(y, ADD, 0 - a, b); break;
        case 13: r = y; break;
        case 15: r = then(y, XOR, ~0u, b); break;
        }
        if (o == 10 && k == 1) gCompared = b;
        if (op >> 20 & 1) gFlagsAt = pc;
        if (op >> 20 & 1 && in) {
            u64 key = u64(pc) << 8;
            if (gRepairing && o == 10 && k == 1 && b < 0x10000) want(r, mix(gSalt, 0x9E57) % (b + 1) - b, key | 0x10);    // a value up to the limit
            if (r.at != NONE) {
                want(r, 0, key);
                want(r, 1, key | 1);
                want(r, ~0u, key | 2);
                if (o == 0 || o == 8) {
                    u32 m = x.at != NONE ? b : a;
                    want(r, m, key | 3);
                    want(r, m & (0 - m), key | 4);
                }
            }
            if (o == 10 && x.at != NONE && y.at != NONE) {     // the other side of a comparison of two values
                want(y, a, key | 5);
                want(y, a + 1, key | 6);
                want(y, a - 1, key | 7);
            }
        }
        if (rd == 15 && (o < 8 || o > 11)) {
            if (in && k == 0 && o == 4 && rn == 15 && rm != 15)         // a switch
                for (u32 i = 0; i <= gCompared && i < 0x80; i++) want(gSrc[rm], i, u64(pc) << 8 | 0x80 | i);
            return;
        }
        if (o < 8 || o > 11) gSrc[rd] = r;
        return;
    }
    if (k == 2 || k == 3) {
        bool co = false;
        u32 off = k == 2 ? op & 0xFFF : shift(op >> 5 & 3, before[rm], op >> 7 & 31, true, co), base = rn == 15 ? pc + 8 : before[rn];
        u32 a = op & 1 << 24 ? (op & 1 << 23 ? base + off : base - off) : base;
        if (!(op & 1 << 24) || op & 1 << 21) gSrc[rn] = none;
        if (op & 1 << 20) {
            if (rd != 15) gSrc[rd] = loaded(a, op & 1 << 22 ? 8 : 32, false);
            else if (in && k == 3 && rn == 15) for (u32 i = 0; i <= gCompared && i < 0x80; i++) want(gSrc[rm], i, u64(pc) << 8 | 0x80 | i);     // a switch
        }
        else if (isStack(a)) { if (op & 1 << 22) gStackSrc.erase(a & ~3u); else gStackSrc[a & ~3u] = gSrc[rd]; }
        else stored(a, op & 1 << 22 ? 8 : 32, gSrc[rd]);
        return;
    }
    if (k == 4) {
        u32 list = op & 0xFFFF, count = __builtin_popcount(list), base = before[rn];
        bool up = op >> 23 & 1, pre = op >> 24 & 1;
        u32 a = up ? base + (pre ? 4 : 0) : base - count * 4 + (pre ? 0 : 4);
        if (op & 1 << 21) gSrc[rn] = none;
        for (int i = 0; i < 16; i++) if (list >> i & 1) {
            if (op & 1 << 20) { if (i != 15) gSrc[i] = loaded(a, 32, false); }
            else if (isStack(a)) gStackSrc[a & ~3u] = gSrc[i];
            else stored(a, 32, gSrc[i]);
            a += 4;
        }
        return;
    }
    if (k == 7 && rd != 15) gSrc[rd] = none;
}

// Whether the code that a comparison decides about has gone both ways already.
static bool settled(u32 pc)
{
    bool any = false;
    for (u32 a = pc; a < gHi && a < pc + 64; a += 4) {
        u32 op = 0;
        if (!gImage[a >> 12]) return true;
        memcpy(&op, gImage[a >> 12] + (a & 0xFFF), 4);
        u32 k = op >> 25 & 7;
        if (a != pc && k <= 1 && op >> 20 & 1 && op >> 28 == 14 && !(k == 0 && (op & 0x90) == 0x90)) break;     // other flags
        if (op >> 28 < 14) { any = true; if (gFeat[(a - gLo) / 4] != 3) return false; }
        else if (k == 5) break;
    }
    return any;
}

static void reset()
{
    for (u32 n : gTouched) { free(gPage[n].data); free(gPage[n].written); gPage[n] = {}; }
    gHeld.clear();
    gTouched.clear(); gCalls.clear(); gUnsetReads.clear(); gRawArguments.clear(); gIo.clear(); gWrites.clear(); gPassed.clear(); gQuietWrites.clear(); gOnStack.clear(); gBelow.clear(); gBehind.clear(); gReal.clear();
    gQuiet = false; gQuietEnd = 0; gWhen.clear(); gHeapFrom.clear();
    if (gLearning) gSetUps.clear();
    memset(gStackSet + (gStackLow - STACK), 0, STACK + STACK_SIZE - gStackLow);
    memset((u8*)gStackFrom + (gStackLow - STACK), 0xFF, STACK + STACK_SIZE - gStackLow);
    gStackLow = STACK + STACK_SIZE;
    gUnset = false; gOdd = false; gNan = false; gBools.clear();
    gStatus = 0; gFixAt = NONE; gLess.clear(); gUnequals = 0; memset(gPart, 0, sizeof gPart);
}

// The registers whose value an instruction works with or stores, by bit. Copies and saved registers don't count.
static u32 worksWith(u32 op)
{
    u32 k = op >> 25 & 7, rn = 1u << (op >> 16 & 15), rd = 1u << (op >> 12 & 15), rs = 1u << (op >> 8 & 15), rm = 1u << (op & 15);
    bool load = op >> 20 & 1;
    if (op >> 28 == 15) return 0;
    if (k == 0 && (op & 0x90) == 0x90) {
        if (!(op >> 5 & 3)) return (op >> 24 & 1) ? 0 : rm | rs | (op >> 21 & 1 ? (op >> 23 & 1 ? rn | rd : rd) : 0);
        return rn | (op >> 22 & 1 ? 0 : rm) | (load || (op >> 6 & 1 && !load) ? 0 : rd);
    }
    if (k == 0 && (op & 0x0FFFFFD0) == 0x012FFF10) return rm;
    if (k <= 1) {
        u32 what = op >> 21 & 15;
        if ((what & 12) == 8 && !load) return 0;                        // msr, mrs, clz...
        if (what == 13 && k == 0 && !(op & 0xFF0)) return 0;            // a copy
        return (what == 13 || what == 15 ? 0 : rn) | (k ? 0 : rm | (op >> 4 & 1 ? rs : 0));
    }
    if (k == 3 && op & 0x10) return rn | rm | (op >> 24 & 1 ? rs : 0);
    if (k == 6 && (op & 0xE00) == 0xA00) return (op >> 23 & 3) || load ? (op >> 23 & 3 ? rn : 0) : rn | rd;
    if (k == 2 || k == 3) return rn | (k == 3 ? rm : 0) | (load ? 0 : rd);
    if (k == 4) return rn | (load || rn == 1u << 13 ? 0 : op & 0xFFFF);
    return 0;
}

// The same of s0 to s15.
static u32 worksWithFloats(u32 op)
{
    u32 k = op >> 25 & 7, rn = op >> 16 & 15, rd = op >> 12 & 15, rm = op & 15;
    bool twice = op >> 8 & 1;
    if (op >> 28 == 15 || (op & 0xE00) != 0xA00 || (k != 6 && !(k == 7 && !(op & 1 << 24)))) return 0;
    u32 d = twice ? rd * 2 : rd * 2 | (op >> 22 & 1), n = twice ? rn * 2 : rn * 2 | (op >> 7 & 1), m = twice ? rm * 2 : rm * 2 | (op >> 5 & 1), one = twice ? 3 : 1;
    if (k == 6) return op & 1 << 20 || rn == 13 || !(op >> 23 & 3) ? 0 : op >> 24 & 1 && !(op >> 21 & 1) ? one << d : u32(((1ull << (op & 0xFF)) - 1) << d);
    if (op & 0x10) return 0;
    u32 what = (op >> 20 & 8) | (op >> 19 & 6) | (op >> 6 & 1);
    if (what < 4) return one << d | one << n | one << m;
    if (what != 15) return one << n | one << m;
    return rn == 0 && !(op & 0x80) ? 0 : rn == 5 ? one << d : rn == 4 ? one << d | one << m : rn == 8 ? 1u << (rm * 2 | (op >> 5 & 1)) : one << m;
}

static u32 once(u32 entry, const u32* args, u32 count, u32 budget)
{
    reset();
    memset(&C, 0, sizeof C);
    for (auto& f : C.from) f = NONE;
    struct Rounding { u32 was = _mm_getcsr(); Rounding() { _mm_setcsr(0xFFC0); } ~Rounding() { _mm_setcsr(was); } } rounding;     // towards zero, no small ones
    for (u32 i = 0; i < 32; i++) {
        auto f = i < 16 && gFloatMask >> i & 1 ? gFix.find(FROM_FARG | i) : gFix.end();
        bool given = i < 16 && gFloatMask >> i & 1;
        C.s[i] = f != gFix.end() ? f->second : given ? gFloatArgs[i] : 0x5AFE1000 + i ^ (i < 16 ? gOther : 0);
        C.sfrom[i] = given ? FROM_FARG | i : JUNK;
    }
    for (int i = 4; i < 13; i++) { C.r[i] = 0x5AFE0000 + i ^ (i == 12 ? gOther : 0); C.from[i] = JUNK; }
    C.r[13] = gSp; C.r[14] = STOP;
    for (u32 i = 0; i < count; i++) {
        auto f = gFix.find(FROM_ARG | i);
        u32 v = f != gFix.end() ? f->second : args[i];
        if (i < 4) { C.r[i] = v; C.from[i] = FROM_ARG | i; }
        else { write(gSp + (i - 4) * 4, 4, v, -1, -1, FROM_ARG | i); }
    }
    for (u32 i = count; i < 4; i++) { C.r[i] = (mix(i, 0xBAD0BAD0) ^ gOther) | 1; C.from[i] = JUNK; }
    if (gTrack) {
        gStackSrc.clear(); gStored.clear();
        gWants.clear();
        for (u32 i = 0; i < 32; i++) { gSSrc[i] = Src(); if (C.sfrom[i] < JUNK) { gSSrc[i].at = C.sfrom[i]; gSSrc[i].word = C.s[i]; } }
        for (u32 i = 0; i < 16; i++) {
            gSrc[i] = Src();
            if (i < count && i < 8) {
                Src s;
                s.at = FROM_ARG | i;
                if (i < 4) { s.word = C.r[i]; gSrc[i] = s; }
                else { s.word = read(gSp + (i - 4) * 4, 4); gStackSrc[gSp + (i - 4) * 4] = s; }
            }
        }
    }
    C.t = entry & 1;
    C.r[15] = entry & ~1u;
    gEnded = false;
    u32 last = 0;
    while (C.r[15] != STOP) {
        if (!budget--) { stop(BUDGET, C.r[15]); break; }
        u32 pc = C.r[15], sp = C.r[13];
        if (gMock && pc == gHi && last == gHi - 4 && !C.t) {              // the linker left out a jump to the next function
            last = 0;
            jump(pc, false, -1);
            if (gStatus) break;
            continue;
        }
        last = pc;
        while (!gHeld.empty() && pc == gHeld.back().lr && sp == gHeld.back().sp) {
            const Held& h = gHeld.back();
            for (int i = 0; i < 8; i++) if (C.r[4 + i] == 0x5AFE0004u + i) { C.r[4 + i] = h.r[i]; C.from[4 + i] = h.from[i]; }
            for (int i = 0; i < 16; i++) if (C.s[16 + i] == 0x5AFE1010u + i) { C.s[16 + i] = h.s[i]; C.sfrom[16 + i] = h.sfrom[i]; }
            gHeld.pop_back();
        }
        while (!gBools.empty() && pc == gBools.back().lr && sp == gBools.back().sp) {
            gOdd |= u8(C.r[0]) > 1;
            gBools.pop_back();
        }
        if (gQuietEnd && pc == gQuietEnd) gQuiet = false, gQuietEnd = 0;
        if (!gGuards.empty() && pc >= gLo && pc < gHi) {
            gQuiet = false;
            for (auto& g : gGuards) gQuiet |= pc >= g.lo && pc < g.hi;
        }
        if (gCover && pc >= gLo && pc < gHi) {
            gCover[(pc - gLo) / 2] = 1;
            if (!C.t && (pc - gLo) / 4 < gFeat.size()) {
                u32 cc = read(pc, 4) >> 28;
                u8& f = gFeat[(pc - gLo) / 4], bit = cc >= 14 || cond(cc) ? 1 : 2;
                if (!(f & bit)) { f |= bit; gNew++; }
            }
        }
        if (C.t) thumb(read(pc, 2));
        else {
            u32 op = read(pc, 4);
            if (gLearning && !gUnset && pc >= gLo && pc < gHi && (op >> 28 == 14 || cond(op >> 28)))
                for (u32 used = worksWith(op) & 0x1FFF; used; used &= used - 1) gUnset |= C.from[__builtin_ctz(used)] == JUNK;
            if (gLearning && !gUnset && pc >= gLo && pc < gHi && (op >> 28 == 14 || cond(op >> 28)))
                for (u32 used = worksWithFloats(op) & 0xFFFF; used; used &= used - 1) gUnset |= C.sfrom[__builtin_ctz(used)] == JUNK;
            if (gTrack && !gStatus && op >> 28 != 15 && (op >> 28 == 14 || cond(op >> 28))) {
                u32 before[16], was[32];
                memcpy(before, C.r, sizeof before);
                memcpy(was, C.s, sizeof was);
                before[15] = pc + 8;
                size_t calls = gCalls.size();
                arm(op);
                track(op, pc, before, was, calls);
            } else
                arm(op);
        }
        if (gStatus) break;
        if (C.r[13] > sp && isStack(sp) && isStack(C.r[13])) {           // what is below the stack pointer is gone
            if (sp < gStackLow) gStackLow = sp & ~3u;
            memset(gStackSet + (sp - STACK), 0, C.r[13] - sp);
            while (!gPassed.empty() && gPassed.back().at < C.r[13]) gPassed.pop_back();
        }
    }
    if (!gStatus) {
        for (int i = 4; i < 12; i++) if (!gEnded && C.r[i] != 0x5AFE0000u + i) stop(BAD_CALL, i);
        if (!gEnded && C.r[13] != gSp) stop(BAD_CALL, 13);
        for (u32 i = 16; i < 32; i++) if (!gEnded && C.s[i] != 0x5AFE1000 + i) stop(BAD_CALL, 0x100 + i);
    }
    gUnsetResult = C.from[0] == JUNK;
    for (auto* list : { &gWrites, &gQuietWrites })
        for (auto& w : *list) { memcpy(&w.value, page(w.addr).data + (w.addr & 0xFFF), 4); w.real = gReal.count(w.addr); }
    return gStatus;
}

extern "C" {

__declspec(dllexport) void clearImage()
{
    reset();
    for (u32 i = 0; i < 1 << 20; i++) if (gImage[i]) { free(gImage[i]); gImage[i] = nullptr; }
}

__declspec(dllexport) void load(u32 addr, const u8* data, u32 size)
{
    reset();
    for (u32 i = 0; i < size; i++) {
        u32 a = addr + i, n = a >> 12;
        if (!gImage[n]) gImage[n] = (u8*)calloc(PAGE + PAGE / 32, 1);
        gImage[n][a & 0xFFF] = data[i];
        gImage[n][PAGE + (a & 0xFFF) / 32] |= 1u << ((a & 0xFFF) / 4 & 7);
    }
}

__declspec(dllexport) void returnsThis(const u32* addrs, u32 count)
{
    gReturnsThis = std::unordered_set<u32>(addrs, addrs + count);
}

__declspec(dllexport) void alwaysRun(u32 start, u32 end) { if (start) gOpen.push_back({ start, end }); else gOpen.clear(); }
__declspec(dllexport) void functionStarts(const u32* addrs, u32 count) { gStarts = std::unordered_set<u32>(addrs, addrs + count); }
__declspec(dllexport) void resultKind(u32 addr, u32 kind) { if (addr) gKind[addr] = u8(kind); else { gKind.clear(); gStubKind = u8(kind); } }
__declspec(dllexport) void outputBytes(u32 addr, u32 argument, u32 from, u32 to)
{
    if (!addr) gOutputs.clear();
    else gOutputs[addr].from[argument] = u8(from), gOutputs[addr].to[argument] = u8(to);
}
__declspec(dllexport) void argumentWords(u32 addr, u32 count) { if (addr) gWords[addr] = u8(count); else gWords.clear(); }
__declspec(dllexport) void keeps(const u32* at, const u32* masks, u32 n) { gKeeps.clear(); for (u32 i = 0; i < n; i++) gKeeps[at[i]] = masks[i]; }
__declspec(dllexport) u32 sawUnset() { return gUnset; }
__declspec(dllexport) void salt(u32 v) { gOther = v; }
__declspec(dllexport) u32 peek(u32 a) { u32 v; memcpy(&v, page(a).data + (a & 0xFFC), 4); return v; }     // after a run
__declspec(dllexport) u32 sawUnsetResult() { return gUnsetResult; }
__declspec(dllexport) void lowerStack(u32 by) { gSp = SP0 - by; }
__declspec(dllexport) u32 sawOdd() { return gOdd; }
__declspec(dllexport) u32 sawNan() { return gNan; }
__declspec(dllexport) void stubKind(u32 kind) { gStubKind = u8(kind); gStubCalled = false; }
__declspec(dllexport) u32 stubCalled() { return gStubCalled; }

struct Result { u32 status, badAddr, badPc, r0, r1, s[4], unsetFloat, calls, io, writes; };

static Result result()
{
    return { gStatus, gBadAddr, gBadPc, C.r[0], C.r[1], { C.s[0], C.s[1], C.s[2], C.s[3] }, C.sfrom[0] == JUNK, u32(gCalls.size()), u32(gIo.size()), u32(gWrites.size()) };
}
__declspec(dllexport) void floatArguments(const u32* values, u32 mask) { memcpy(gFloatArgs, values, sizeof gFloatArgs); gFloatMask = mask; }
__declspec(dllexport) void floatsTaken(u32 addr, u32 mask) { if (addr) gFloats[addr] = mask; else gFloats.clear(); }
__declspec(dllexport) void helper(u32 addr, u32 what) { if (addr) gNative[addr] = what; else gNative.clear(); }


// Run a function. learn: this is the game's version, the world may be corrected. lo, hi: the game's function;
// selfLo, selfHi: where our own code is (never a logged call).
__declspec(dllexport) void run(u32 entry, const u32* args, u32 count, u32 seed, u32 mock, u32 learn, u32 lo, u32 hi,
                               u32 selfLo, u32 selfHi, u32 budget, u8* cover, Result* out)
{
    gSeed = seed; gMock = mock; gLearning = learn;
    gArgs = 0;
    for (u32 i = 0; i < count && gArgs < 8; i++) if (args[i] >= HEAP && args[i] < HEAP + HEAP_SIZE && !(args[i] & 15)) gArg[gArgs++] = args[i];
    gLo = lo; gHi = hi; gSelfLo = selfLo; gSelfHi = selfHi;
    gCover = nullptr;
    if (learn) {
        static u32 last, stopped, others;
        if (last != lo) { last = lo; stopped = others = 0; gJunkIsFine = false; }
        if (stopped >= 8 && stopped > others * 2) gJunkIsFine = true;
        gForced.clear();
        if (learn == 1) gFix.clear();                   // 2: the same world as before, with what repair() changed
        for (int tries = 0, loops = 0; tries < 200; tries++) {
            gRedo = false;
            u32 status = once(entry, args, count, budget);
            if (gRedo && gFixAt == NONE) continue;
            if (status && gFixAt == NONE && status != UNSET_STACK && status != DEPTH && gForced.size() < 12 && (status != BUDGET || loops++ < 4)) {
                for (u32 i = 1; i <= std::min(gUnequals, 16u) && gFixAt == NONE; i++) {
                    Unequal& u = gUnequal[(gUnequals - i) % 16];
                    bool arg = (u.from & ~15u) == FROM_ARG;
                    if (gForced.count(u.from) || arg && (u.from & 15) >= count || u.from >= FROM_FARG && u.from < FROM_CALL || u.from >= FROM_FCALL) continue;
                    gFixAt = u.from;
                    auto f = gFix.find(u.from);
                    u32 was = f != gFix.end() ? f->second : arg ? args[u.from & 15] : inImage(u.from) ? *(u32*)(gImage[u.from >> 12] + (u.from & 0xFFC)) : madeUp(u.from);
                    gFixValue = u.bits == 32 ? was + u.by : was & ~(((1u << u.bits) - 1) << u.at) | u.by << u.at;
                    gForced.insert(u.from);
                    if (u.bits == 32 && isStack(gFixValue)) gFixAt = NONE;     // compared with something of the function's own: nothing from outside is there
                }
            }
            if (!status || gFixAt == NONE) break;
            auto f = gFix.find(gFixAt);
            if (f != gFix.end() && f->second == gFixValue) break;
            gFix[gFixAt] = gFixValue;
        }
        if (mock) ++(gStatus == UNSET_STACK ? stopped : others);
        if ((!gStatus || gStatus == BUDGET) && cover) { gCover = cover; once(entry, args, count, budget); }
    } else
        once(entry, args, count, budget);
    *out = result();
}

// Before the first run of a function whose runs should add up.
__declspec(dllexport) void function(u32 lo, u32 hi) { gFeat.assign((hi - lo) / 4 + 1, 0); }
__declspec(dllexport) void variablesFrom(u32 addr) { gData = addr; }
__declspec(dllexport) void divisions(u32 a, u32 b) { gDivisions[0] = a; gDivisions[1] = b; }
__declspec(dllexport) void variables(u32 on) { gVariables = on; }
__declspec(dllexport) void writable(const u32* addrs, u32 count) { gWritable = std::unordered_set<u32>(addrs, addrs + count); }

typedef std::unordered_map<u32, u32> Fix;
static std::vector<std::pair<Fix, u32>> gQueue;         // worlds to try; how many steps from the first one, all without an end
#define FROM_FINISHED 100                               // instead: made from one that came to an end
#define MAX_UNFINISHED 4
static std::vector<std::pair<Fix, u32>> gFirst;
static std::unordered_map<u64, u8> gTries;

// Runs the version with checks built in. When one of them stops it, the value that it looked at gets changed to a possible one.
// 0: that can't be done, 1: something changed, 2: no check stopped it.
__declspec(dllexport) u32 repair(u32 entry, const u32* args, u32 count, u32 seed, u32 mock, u32 selfLo, u32 selfHi, u32 budget, u32 salt)
{
    u32 lo = gLo, hi = gHi, objects = gObjects;
    gSeed = seed; gMock = mock; gLearning = false;
    gLo = gSelfLo = selfLo; gHi = gSelfHi = selfHi;
    gObjects = 0; gCover = nullptr;
    gSalt = salt; gFlagsAt = NONE;
    gLoads.clear();
    gTrack = gRepairing = true;
    once(entry, args, count, budget);
    gTrack = gRepairing = false;
    gLo = lo; gHi = hi; gObjects = objects;
    if (gStatus != BAD_INSTRUCTION || (gBadAddr & 0xFFF000F0) != 0xE7F000F0) return 2;
    const Want* best = nullptr;
    for (auto& w : gWants)
        if (u32(w.key >> 8) == gFlagsAt && (!best || w.key & 0x10 || (!(best->key & 0x10) && mix(salt, u32(w.key)) % 2))) best = &w;
    if ((!best || (salt > 9 && salt % 3 == 0)) && !gLoads.empty()) {
        // Made from several values: one of the last that were read becomes a small one.
        const Src& s = gLoads[gLoads.size() - 1 - mix(salt, 7) % std::min<size_t>(gLoads.size(), 4)];
        u32 mask = s.bits == 32 ? ~0u : (1u << s.bits) - 1;
        gFix[s.at] = (s.word & ~(mask << s.sh)) | mix(salt, 11) % 3 << s.sh;
        return 1;
    }
    if (!best) return 0;
    gFix[best->at] = best->word;
    return 1;
}
static size_t gHead;
static bool gWide;
__declspec(dllexport) void stride(u32 n, u32 wide) { gStride = n; gWide = wide; }
__declspec(dllexport) void argumentKind(u32 i, u32 kind) { gArgKind[i & 15] = u8(kind); }
static std::chrono::steady_clock::time_point gUntil;
__declspec(dllexport) void steerFor(u32 ms) { gUntil = std::chrono::steady_clock::now() + std::chrono::milliseconds(ms); }     // no longer than this from now
__declspec(dllexport) void steerBegin(u32 first, u32 objects)
{
    gObjects = objects;
    if (first) gTries.clear();
    gQueue.clear(); gFirst.clear(); gHead = 0;
    gQueue.push_back({ Fix(), 0 });
}

// Look for a world in which the game's version does something new. Returns 0 when there is none left, else the world stays
// for a run of ours, as after a run that learned.
__declspec(dllexport) u32 steer(u32 entry, const u32* args, u32 count, u32 seed, u32 mock, u32 lo, u32 hi, u32 selfLo, u32 selfHi,
                                u32 budget, u8* cover, u32* runs, Result* out)
{
    gSeed = seed; gMock = mock; gLearning = true;
    gArgs = 0;
    for (u32 i = 0; i < count && gArgs < 8; i++) if (args[i] >= HEAP && args[i] < HEAP + HEAP_SIZE && !(args[i] & 15)) gArg[gArgs++] = args[i];
    gLo = lo; gHi = hi; gSelfLo = selfLo; gSelfHi = selfHi;
    // With lists of equal items every branch may matter for what comes after the list: the changes are combined, the fewest first.
    bool wide = gWide;
    while ((gHead < gQueue.size() || !gFirst.empty()) && *runs && std::chrono::steady_clock::now() < gUntil) {
        --*runs;
        u32 steps;
        if (wide && gFirst.empty()) {
            gFix = std::move(gQueue[gHead].first);
            steps = gQueue[gHead++].second;
        } else {
            auto& from = wide ? gFirst : gQueue;
            gFix = std::move(from.back().first);
            steps = from.back().second;
            from.pop_back();
        }
        gCover = nullptr; gTrack = false;
        for (int tries = 0; tries < 60; tries++) {
            gRedo = false;
            u32 status = once(entry, args, count, budget);
            if (gRedo && gFixAt == NONE) continue;
            if (!status || gFixAt == NONE) break;
            auto f = gFix.find(gFixAt);
            if (f != gFix.end() && f->second == gFixValue) break;
            gFix[gFixAt] = gFixValue;
        }
        if (gStatus && steps >= MAX_UNFINISHED && !wide) continue;
        gNew = 0;
        gCover = gStatus ? nullptr : cover;
        gTrack = true;
        once(entry, args, count, budget);
        gTrack = false;
        gCover = nullptr;
        if (wide) {
            std::unordered_set<u64> used;
            for (size_t i = gWants.size(); i-- > 0 && steps < 8 && gQueue.size() < 60000;) {
                u64 key = gWants[i].key;
                if (!used.insert(key).second) continue;
                // What leads to code that never ran comes before the rest.
                bool first = (key & 0x80 || !settled(u32(key >> 8))) && gTries[key] < 40;
                if (first) gTries[key]++;
                auto& to = first ? gFirst : gQueue;
                to.push_back({ gFix, steps + 1 });
                to.back().first[gWants[i].at] = gWants[i].word;
            }
            gWants.clear();
        }
        if (!gNew && steps && !gStatus) continue;
        for (size_t i = gWants.size(); i-- > 0;) {
            const Want& w = gWants[i];
            if (gQueue.size() > 3000 || gTries[w.key] >= 5 || (!(w.key & 0x80) && settled(u32(w.key >> 8)))) continue;
            gTries[w.key]++;
            gQueue.push_back({ gFix, gStatus ? steps + 1 : FROM_FINISHED });
            gQueue.back().first[w.at] = w.word;
        }
        if (gStatus || !gNew) continue;
        *out = result();
        return 1;
    }
    return 0;
}

__declspec(dllexport) const Call* calls() { return gCalls.data(); }
__declspec(dllexport) const Io* ios() { return gIo.data(); }
__declspec(dllexport) const OnStack* onStack() { return gOnStack.data(); }
__declspec(dllexport) const OnStack* below() { return gBelow.data(); }
__declspec(dllexport) void overwrites(u32 bytes) { gOverwrite = bytes; }
__declspec(dllexport) const UnsetRead* unsetReads(u32* count) { *count = u32(gUnsetReads.size()); return gUnsetReads.data(); }
__declspec(dllexport) const RawArgument* rawArguments(u32* count) { *count = u32(gRawArguments.size()); return gRawArguments.data(); }
__declspec(dllexport) u32 onlyReads(u32 target, u32 i) { auto f = gOutputs.find(target & ~1u); return f != gOutputs.end() && i < 8 && f->second.from[i] == 255; }
__declspec(dllexport) const Behind* behindArguments() { return gBehind.data(); }
__declspec(dllexport) const Write* writes() { return gWrites.data(); }
__declspec(dllexport) const Write* quietWrites() { return gQuietWrites.data(); }
__declspec(dllexport) u32 quietCount() { return u32(gQuietWrites.size()); }
__declspec(dllexport) void endsAt(u32 addr) { gEnd = addr; }
__declspec(dllexport) void program(u32 textEnd) { TEXT_END = textEnd; }
__declspec(dllexport) void skip(u32 addr) { gSkipped = addr; }
__declspec(dllexport) void guarded(u32 lo, u32 hi, u32 word) { if (lo) gGuards.push_back({ lo, hi, word & ~3u }); else gGuards.clear(); }
}
