// A test (Windows): the decompiled functions next to the game's own while the game runs (dispatch.cpp).
//
// PWR_SHADOW=<a library built without decomp.bin>[,<file for the results>[,<from>-<to>]]: the game runs on that library's
// recompiled code, and the loaded library's decompiled functions are only tried: at some of the calls of each (the first
// four, then the 8th, 16th, ...) the original runs up to its return, what it wrote is kept, memory and registers are put
// back, the decompiled one runs from the same state (calling the originals of what it calls), and the two results are
// compared: every byte of the game's memory outside the part of the stack below the caller, the registers a caller may
// count on, and what comes back in r0 and s0. Then all is put back once more and the original runs on, with the functions
// it calls tried the same way. A mistake in one function shows with the function's name, on the game's real data, and
// changes nothing for the others. Functions that make a system call can't be tried (the original goes on from there).
//
// The results: one line per function when its first trial ends well ("ok"), and up to four that end badly:
//   <address> <call's number> <kind> <what differs>
// kinds: ok, mem (memory), keep (registers a function has to leave as they were), ret (only r0 or s0), svc, stuck, lost.
#pragma once
#ifdef _WIN32
#include <algorithm>
#include <cmath>

namespace {
class Shadow {
public:
    bool on = false;

    void Load(const char* setting);
    /// Before the code at ctx.r[15] runs: the handler to run, or null to look again (the state was put back).
    AlbwAot::Handler Step(AlbwAot::Ctx& ctx, AlbwAot::Handler handler);
    /// A system call, or anything else a trial can't include: true when the caller has to look again instead of doing it.
    bool Leave(AlbwAot::Ctx& ctx, const char* why, uint32_t number);
    bool Trying() const { return phase_ != Phase::None && depth_ == depth; }
    bool Second() const { return phase_ == Phase::Ours; }
    void Drop() { if (depth_ == depth) phase_ = Phase::None; }
    /// svcGetSystemTick: the original's answers again for the decompiled one.
    void Tick(AlbwAot::Ctx& ctx) { ticks_.push_back({ctx.r[0], ctx.r[1]}); }
    bool TickAgain(AlbwAot::Ctx& ctx) {
        if (tick_at_ >= ticks_.size()) return false;
        ctx.r[0] = ticks_[tick_at_].first; ctx.r[1] = ticks_[tick_at_].second; ++tick_at_;
        return true;
    }
    static constexpr uint64_t kMost = 40'000'000;   // cycles of a trial
    static thread_local int depth;                  // rt_run inside rt_run (a hook that runs the game's code)

private:
    enum class Phase { None, Original, Ours };
    struct Range { uint32_t lo, hi; };
    struct Page { uint32_t address; std::vector<uint8_t> bytes; };
    using Pages = std::vector<uint32_t>;

    Pages Written(const Range* ranges, size_t count);
    void Sync();
    uint8_t* Copy(uint32_t page);
    void Restore(const Pages& pages);
    void Begin(AlbwAot::Ctx& ctx, uint32_t pc, uint32_t calls);
    void Compare(const AlbwAot::Ctx& ctx);
    bool Same(uint32_t game, uint32_t ours) const;
    std::string Place(uint32_t address) const;
    void Tell(const char* kind, const std::string& what);

    Phase phase_ = Phase::None;
    int depth_ = 0;
    uint32_t function_ = 0, calls_ = 0;
    AlbwAot::Ctx entry_{}, result_{};
    std::vector<Page> after_;                       // the pages the original wrote, as it left them
    std::vector<std::pair<uint32_t, uint32_t>> ticks_;
    size_t tick_at_ = 0;
    uint8_t* copy_ = nullptr;                       // memory as it was at the last Sync
    std::vector<bool> copy_there_;
    std::unordered_map<uint32_t, AlbwAot::Handler> ours_;   // address | thumb: the decompiled one
    struct Count { uint32_t calls = 0, bad = 0; bool ok = false; };
    std::unordered_map<uint32_t, Count> counts_;
    uint32_t from_ = 0, to_ = 0xFFFFFFFFu;
    std::FILE* out_ = nullptr;
};
Shadow shadow;
thread_local int Shadow::depth = 0;

// What a trial can put back, and what it can't (the system's and the hardware's memory: other threads write there, too).
constexpr uint32_t kOwn[][2] = {{0x006FF000, 0x007B1000}, {0x08000000, 0x0C000000}, {0x0FF00000, 0x10000000},
                                {0x14000000, 0x1C000000}, {0x1FF82000, 0x1FF84000}};
constexpr uint32_t kShared[][2] = {{0x10000000, 0x10100000}, {0x1F000000, 0x1F600000}, {0x1FF00000, 0x1FF80000}};

Shadow::Pages Shadow::Written(const Range* ranges, size_t count) {
    static std::vector<void*> found(1 << 17);
    Pages pages;
    for (size_t i = 0; i < count; ++i) {
        ULONG_PTR n = found.size();
        DWORD size = 0;
        if (GetWriteWatch(WRITE_WATCH_FLAG_RESET, g_mem + ranges[i].lo, ranges[i].hi - ranges[i].lo, found.data(), &n, &size) != 0) {
            std::fprintf(stderr, "shadow: no list of the written pages of %08x (error %lu)\n", ranges[i].lo, GetLastError());
            on = false;
            return pages;
        }
        for (ULONG_PTR k = 0; k < n; ++k) pages.push_back(static_cast<uint32_t>(static_cast<uint8_t*>(found[k]) - g_mem));
    }
    return pages;
}
uint8_t* Shadow::Copy(uint32_t page) {
    const uint32_t chunk = page >> 16;
    if (!copy_there_[chunk]) {
        VirtualAlloc(copy_ + (static_cast<size_t>(chunk) << 16), 0x10000, MEM_COMMIT, PAGE_READWRITE);
        copy_there_[chunk] = true;
    }
    return copy_ + page;
}
void Shadow::Sync() {
    for (const uint32_t p : Written(reinterpret_cast<const Range*>(kOwn), std::size(kOwn))) std::memcpy(Copy(p), g_mem + p, 0x1000);
    Written(reinterpret_cast<const Range*>(kShared), std::size(kShared));
}
void Shadow::Restore(const Pages& pages) {
    for (const uint32_t p : pages) std::memcpy(g_mem + p, Copy(p), 0x1000);
    Written(reinterpret_cast<const Range*>(kOwn), std::size(kOwn));   // (these writes are not the game's)
}

void Shadow::Begin(AlbwAot::Ctx& ctx, uint32_t pc, uint32_t calls) {
    Sync();
    if (!on) return;
    phase_ = Phase::Original;
    depth_ = depth;
    function_ = pc;
    calls_ = calls;
    entry_ = ctx;
    ticks_.clear();
    tick_at_ = 0;
    ctx.ticks = 0;
    ctx.budget = kMost;
}

AlbwAot::Handler Shadow::Step(AlbwAot::Ctx& ctx, AlbwAot::Handler handler) {
    if (phase_ != Phase::None && depth_ != depth) return handler;
    const uint32_t pc = ctx.r[15] | (ctx.thumb ? 1 : 0);
    if (phase_ != Phase::None && pc == entry_.r[14] && ctx.r[13] == entry_.r[13]) {
        if (phase_ == Phase::Original) {
            const Pages pages = Written(reinterpret_cast<const Range*>(kOwn), std::size(kOwn));
            if (!Written(reinterpret_cast<const Range*>(kShared), std::size(kShared)).empty()) {   // it can't be done twice
                for (const uint32_t p : pages) std::memcpy(Copy(p), g_mem + p, 0x1000);
                phase_ = Phase::None;
                ctx.ticks = 0;
                ctx.budget = kSlice;
            } else {
                after_.clear();
                for (const uint32_t p : pages) after_.push_back({p, std::vector<uint8_t>(g_mem + p, g_mem + p + 0x1000)});
                result_ = ctx;
                Restore(pages);
                ctx = entry_;
                ctx.ticks = 0;
                ctx.budget = kMost;
                phase_ = Phase::Ours;
                return ours_[function_];
            }
        } else {
            Compare(ctx);
            ctx = entry_;
            phase_ = Phase::None;
            return handler = Lookup(ctx.r[15], ctx.thumb);   // the original for good, what it calls tried
        }
    }
    if (phase_ == Phase::None) {
        const auto it = ours_.find(pc);
        if (it != ours_.end() && pc - from_ < to_ - from_) {
            Count& n = counts_[pc];
            const uint32_t k = ++n.calls;
            if (n.bad < 4 && (k <= 4 || (k & (k - 1)) == 0)) Begin(ctx, pc, k);
        }
    }
    return handler;
}

bool Shadow::Leave(AlbwAot::Ctx& ctx, const char* why, uint32_t number) {
    if (!Trying()) return false;
    if (phase_ == Phase::Original) {   // it goes on from here
        phase_ = Phase::None;
        return false;
    }
    char text[96];
    std::snprintf(text, sizeof text, "%x at %08x lr %08x, the game's returned", number, ctx.r[15], ctx.r[14]);
    Tell(why, text);
    Restore(Written(reinterpret_cast<const Range*>(kOwn), std::size(kOwn)));
    ctx = entry_;
    phase_ = Phase::None;
    return true;
}

std::string Shadow::Place(uint32_t a) const {
    char text[48];
    const uint32_t sp = entry_.r[13];
    if (a - sp < 0x2000) std::snprintf(text, sizeof text, "sp+0x%x", a - sp);
    else {
        int best = -1;
        for (int i = 0; i < 4; ++i)
            if (entry_.r[i] >= 0x100000 && a - entry_.r[i] < 0x4000 && (best < 0 || a - entry_.r[i] < a - entry_.r[best])) best = i;
        if (best >= 0) std::snprintf(text, sizeof text, "r%d+0x%x", best, a - entry_.r[best]);
        else std::snprintf(text, sizeof text, "%08x", a);
    }
    return text;
}

/// Two words that mean the same: places in the functions' own frames, or the game's constant and the decompiled code's copy.
bool Shadow::Same(uint32_t game, uint32_t ours) const {
    if (game == ours) return true;
    const uint32_t sp = entry_.r[13];
    if (sp - game <= 0x8000 && sp - ours <= 0x8000) return true;
    if (ours - decomp->base < decomp->size && game - 0x100000 < 0x600000) {
        const uint32_t end = 64;
        uint32_t k = 0;
        while (k < end && g_mem[game + k] == g_mem[ours + k] && g_mem[game + k]) ++k;
        if (k == end || (!g_mem[game + k] && !g_mem[ours + k]) || rd32(game) == rd32(ours)) return true;
    }
    return false;
}

void Shadow::Tell(const char* kind, const std::string& what) {
    Count& n = counts_[function_];
    ++n.bad;
    std::fprintf(out_, "%08x %u %s %s | r0 %08x r1 %08x r2 %08x r3 %08x sp %08x lr %08x\n", function_, calls_, kind, what.c_str(),
                 entry_.r[0], entry_.r[1], entry_.r[2], entry_.r[3], entry_.r[13], entry_.r[14]);
    std::fflush(out_);
}

void Shadow::Compare(const AlbwAot::Ctx& ctx) {
    const Pages pages = Written(reinterpret_cast<const Range*>(kOwn), std::size(kOwn));
    std::string what;
    const char* kind = nullptr;
    int count = 0, close = 0;
    char text[96];
    const uint32_t sp = entry_.r[13];
    const auto compare = [&](uint32_t page, const uint8_t* game) {
        if (!std::memcmp(game, g_mem + page, 0x1000)) return;
        for (uint32_t k = 0; k < 0x1000; k += 4) {
            uint32_t a, b;
            std::memcpy(&a, game + k, 4);
            std::memcpy(&b, g_mem + page + k, 4);
            if (a == b || (sp - (page + k) - 1 < 0x40000) || Same(a, b)) continue;
            float x, y;
            std::memcpy(&x, &a, 4);
            std::memcpy(&y, &b, 4);
            if (std::fabs(x) > 1e-6f && std::fabs(x) < 1e7f && std::fabs(x - y) <= std::fabs(x) * 1e-5f) { ++close; continue; }
            uint32_t before;
            std::memcpy(&before, Copy(page) + k, 4);
            if (++count <= 6) {
                std::snprintf(text, sizeof text, "%s: game %08x ours %08x%s; ", Place(page + k).c_str(), a, b,
                              b == before ? " (not written)" : a == before ? " (the game's not written)" : "");
                what += text;
            }
        }
    };
    std::unordered_set<uint32_t> done;
    for (const Page& p : after_) { compare(p.address, p.bytes.data()); done.insert(p.address); }
    for (const uint32_t p : pages) if (!done.count(p)) compare(p, Copy(p));
    if (count) kind = "mem";
    if (count > 6) { std::snprintf(text, sizeof text, "%d words in all; ", count); what += text; }
    for (int i = 4; i < 12; ++i)
        if (ctx.r[i] != result_.r[i]) {
            if (!kind) kind = "keep";
            std::snprintf(text, sizeof text, "r%d: game %08x ours %08x; ", i, result_.r[i], ctx.r[i]);
            what += text;
        }
    for (int i = 16; i < 32; ++i)
        if (ctx.s[i] != result_.s[i]) { if (!kind) kind = "keep"; std::snprintf(text, sizeof text, "s%d; ", i); what += text; }
    if (!Same(result_.r[0], ctx.r[0])) {
        if (!kind) kind = "ret";
        std::snprintf(text, sizeof text, "r0: game %08x ours %08x; ", result_.r[0], ctx.r[0]);
        what += text;
    }
    if (result_.s[0] != ctx.s[0] && result_.s[0] != entry_.s[0]) {
        if (!kind) kind = "ret";
        std::snprintf(text, sizeof text, "s0: game %08x ours %08x; ", result_.s[0], ctx.s[0]);
        what += text;
    }
    if (kind) Tell(kind, what);
    Count& n = counts_[function_];
    if (!kind && !n.ok) {
        n.ok = true;
        std::fprintf(out_, "%08x %u ok%s\n", function_, calls_, close ? " (rounding)" : "");
        std::fflush(out_);
    }
    Restore(pages);
}

void Shadow::Load(const char* setting) {
    std::string path = setting, file = "shadow.txt", range;
    if (const size_t comma = path.find(','); comma != std::string::npos) {
        file = path.substr(comma + 1);
        path.resize(comma);
        if (const size_t next = file.find(','); next != std::string::npos) { range = file.substr(next + 1); file.resize(next); }
        if (const size_t dash = range.find('-'); dash != std::string::npos) {
            from_ = static_cast<uint32_t>(std::strtoul(range.c_str(), nullptr, 16));
            to_ = static_cast<uint32_t>(std::strtoul(range.c_str() + dash + 1, nullptr, 16));
        }
    }
    HMODULE lib = LoadLibraryExA(path.c_str(), nullptr, LOAD_WITH_ALTERED_SEARCH_PATH);
    auto get = lib ? reinterpret_cast<const AlbwAot::Module* (*)()>(GetProcAddress(lib, "albw_aot_module")) : nullptr;
    auto get_spans = lib ? reinterpret_cast<const AlbwAot::RegionSpan* (*)(AlbwAot::u32*)>(GetProcAddress(lib, "albw_aot_region_spans")) : nullptr;
    const AlbwAot::Module* game = get ? get() : nullptr;
    if (!game || !decomp || game->ctx_size != sizeof(AlbwAot::Ctx) || game->text_base != module->text_base) {
        std::fprintf(stderr, "shadow: %s doesn't fit (error %lu)\n", path.c_str(), GetLastError());
        return;
    }
    std::unordered_set<AlbwAot::Handler> pieces;
    for (uint32_t i = 0; i < decomp->piece_count; ++i) pieces.insert(arm_handlers[(decomp->pieces[i].address - module->text_base) / 4]);
    for (uint32_t a = 0; a < module->text_size; a += 4) {
        AlbwAot::Handler& h = arm_handlers[a / 4];
        if (h && pieces.count(h)) ours_[module->text_base + a] = h;
    }
    for (const auto& [pc, h] : thumb_handlers) if (pieces.count(h)) ours_[pc | 1] = h;
    // (what only the other library has an entry for stays its own: the places the game jumps to at a function's end)
    for (uint32_t s = 0; s < game->shard_count; ++s)
        for (uint32_t i = 0; i < *game->shards[s].count; ++i) {
            const auto& e = game->shards[s].entries[i];
            if (!e.handler || e.pc - module->text_base >= module->text_size) continue;
            if (e.thumb) thumb_handlers[e.pc] = e.handler;
            else arm_handlers[(e.pc - module->text_base) / 4] = e.handler;
        }
    if (get_spans) spans = get_spans(&span_count);
    copy_ = static_cast<uint8_t*>(VirtualAlloc(nullptr, static_cast<SIZE_T>(1) << 32, MEM_RESERVE, PAGE_READWRITE));
    copy_there_.assign(1u << 16, false);
    out_ = std::fopen(file.c_str(), "w");
    on = copy_ && out_;
    std::fprintf(stderr, "shadow: the game runs on %s; %zu decompiled functions are tried against it (%s)\n", path.c_str(), ours_.size(), file.c_str());
}
}  // namespace
#endif
