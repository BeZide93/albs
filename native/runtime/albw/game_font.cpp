// The game's message font for the settings (src/albw/game_font.h): <region>/RegionBoot.szs in the game file's RomFS (Yaz0, then
// a SARC) holds it as <region>/Font/MessageFont.bffnt, an FFNT of version 4: one sheet of 4-bit cells, tiled as the 3DS's
// textures are, each cell a letter with its outline (levels up to 8 the outline's, above them the letter's own).
#include <algorithm>
#include <array>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <mutex>
#include "albw/game_font.h"
#include "dump.h"

extern "C" uint8_t* albw_romfs_file(const char* path, size_t* size);   // layered_fs.cpp (malloc'd)
extern "C" uint8_t* albw_romfs_file_of(DumpFile* dump, uint64_t image, uint64_t image_size, const char* path, size_t* size);

namespace ALBW::GameFont {
namespace {

std::mutex lock;
std::shared_ptr<const Font> font;   // (lock)
std::atomic<unsigned> version{0};

using Bytes = std::vector<uint8_t>;
uint32_t U16(const Bytes& b, size_t at) { return at + 2 <= b.size() ? b[at] | b[at + 1] << 8 : 0u; }
uint32_t U32(const Bytes& b, size_t at) { return at + 4 <= b.size() ? U16(b, at) | U16(b, at + 2) << 16 : 0u; }

Bytes Yaz0(const uint8_t* b, size_t n) {
    Bytes out;
    if (n < 16 || std::memcmp(b, "Yaz0", 4)) return out;
    const uint32_t size = uint32_t{b[4]} << 24 | uint32_t{b[5]} << 16 | uint32_t{b[6]} << 8 | b[7];
    if (size > (64u << 20)) return out;
    out.reserve(size);
    size_t i = 16;
    while (out.size() < size && i < n) {
        const uint8_t code = b[i++];
        for (int bit = 0; bit < 8 && out.size() < size && i < n; bit++) {
            if (code & (0x80 >> bit)) {
                out.push_back(b[i++]);
                continue;
            }
            if (i + 1 >= n) return {};
            const uint8_t b1 = b[i], b2 = b[i + 1];
            i += 2;
            const size_t back = (size_t{b1 & 0xFu} << 8 | b2) + 1;
            size_t count = b1 >> 4;
            if (count) count += 2;
            else if (i < n) count = size_t{b[i++]} + 0x12;
            if (back > out.size()) return {};
            for (size_t k = 0; k < count && out.size() < size; k++) out.push_back(out[out.size() - back]);
        }
    }
    return out;
}

// A file of a SARC by its name (its hash there)
Bytes Member(const Bytes& d, const std::string& name) {
    if (d.size() < 0x20 || std::memcmp(d.data(), "SARC", 4)) return {};
    const uint32_t table = U16(d, 4), data = U32(d, 0xC), key = U32(d, table + 8);
    uint32_t hash = 0;
    for (const char c : name) hash = hash * key + static_cast<uint8_t>(c);
    for (uint32_t i = 0, count = U16(d, table + 6); i < count; i++) {
        const size_t e = table + 12 + size_t{i} * 16;
        if (U32(d, e) != hash) continue;
        const size_t from = size_t{data} + U32(d, e + 8), to = size_t{data} + U32(d, e + 12);
        if (from < to && to <= d.size()) return Bytes(d.begin() + static_cast<std::ptrdiff_t>(from), d.begin() + static_cast<std::ptrdiff_t>(to));
    }
    return {};
}

std::shared_ptr<const Font> Read(const Bytes& f) {
    if (f.size() < 0x40 || std::memcmp(f.data(), "FFNT", 4)) return nullptr;
    const size_t finf = U16(f, 6);
    const size_t sheet = U32(f, finf + 0x14) - 8, widths = U32(f, finf + 0x18), map = U32(f, finf + 0x1C);
    if (sheet + 0x20 > f.size()) return nullptr;
    auto out = std::make_shared<Font>();
    const int w = out->width = f[sheet + 8], h = out->height = f[sheet + 9];
    out->baseline = static_cast<int>(U16(f, sheet + 0x10));
    const uint32_t format = U16(f, sheet + 0x12), cols = U16(f, sheet + 0x14), rows = U16(f, sheet + 0x16);
    const uint32_t sw = U16(f, sheet + 0x18), sh = U16(f, sheet + 0x1A);
    const size_t at = U32(f, sheet + 0x1C);
    // (A4, one sheet: what all three releases have)
    if (format != 11 || !w || !h || w > 64 || h > 64 || !cols || !rows || !sw || !sh || sw % 8 || sh % 8 || at + size_t{sw} * sh / 2 > f.size()) return nullptr;
    const auto texel = [&](uint32_t x, uint32_t y) -> int {
        if (x >= sw || y >= sh) return 0;
        uint32_t morton = 0;
        for (uint32_t b = 0; b < 3; b++) morton |= (x >> b & 1) << (2 * b) | (y >> b & 1) << (2 * b + 1);
        const size_t n = (size_t{y / 8} * (sw / 8) + x / 8) * 64 + morton;
        return f[at + n / 2] >> (n % 2 ? 4 : 0) & 15;
    };
    // each letter's cell
    std::map<unsigned, uint32_t> cells;
    size_t next = map;
    for (int guard = 0; next >= 8 && next + 12 <= f.size() && guard < 64; guard++) {
        const size_t c = next - 8;
        const uint32_t lo = U16(f, c + 8), hi = U16(f, c + 10), method = U16(f, c + 12);
        next = U32(f, c + 16);
        const auto take = [&](uint32_t code, uint32_t cell) { if (cell != 0xFFFF) cells[code] = cell; };
        if (method == 0) for (uint32_t u = lo; u <= hi; u++) take(u, U16(f, c + 20) + u - lo);
        else if (method == 1) for (uint32_t u = lo; u <= hi; u++) take(u, U16(f, c + 20 + 2 * size_t{u - lo}));
        else for (uint32_t i = 0, n = U16(f, c + 20); i < n; i++) take(U16(f, c + 22 + 4 * size_t{i}), U16(f, c + 24 + 4 * size_t{i}));
    }
    const auto spacing = [&](uint32_t cell, int& left, int& advance) {
        size_t n = widths;
        for (int guard = 0; n >= 8 && n + 8 <= f.size() && guard < 64; guard++) {
            const size_t c = n - 8;
            const uint32_t lo = U16(f, c + 8), hi = U16(f, c + 10);
            const size_t e = c + 16 + 3 * size_t{cell - lo};
            if (cell >= lo && cell <= hi && e + 3 <= f.size()) {
                left = static_cast<int8_t>(f[e]);
                advance = f[e + 2];
                return true;
            }
            n = U32(f, c + 12);
        }
        return false;
    };
    for (const auto& [code, cell] : cells) {
        // (Latin letters, signs, and the Japanese game's kana; not its kanji, nor the buttons' own characters)
        if (!((code > 0x20 && code < 0x180) || (code >= 0x2010 && code < 0x2040) || (code >= 0x3040 && code < 0x3100))) continue;
        Glyph g{code, 0, 0, {}};
        if (cell >= cols * rows || !spacing(cell, g.left, g.advance)) continue;
        const uint32_t x0 = cell % cols * static_cast<uint32_t>(w + 1) + 1, y0 = cell / cols * static_cast<uint32_t>(h + 1) + 1;
        g.ink.resize(static_cast<size_t>(w) * static_cast<size_t>(h));
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++)
                g.ink[static_cast<size_t>(y * w + x)] = static_cast<float>(std::max(0, texel(x0 + static_cast<uint32_t>(x), y0 + static_cast<uint32_t>(y)) - 8)) / 7.f;
        out->glyphs.push_back(std::move(g));
    }
    return out->glyphs.size() > 60 ? out : nullptr;
}

template <class File>
void From(int release, const File& file) {
    const char* const region = release == ALBW_EUROPE ? "EU" : release == ALBW_JAPAN ? "JP" : "US";
    size_t size = 0;
    uint8_t* const packed = file((std::string(region) + "/RegionBoot.szs").c_str(), &size);
    if (!packed) {
        std::fprintf(stderr, "menu: the game's font was not found: the settings use Inter\n");
        return;
    }
    const Bytes archive = Yaz0(packed, size);
    std::free(packed);
    const auto read = Read(Member(archive, std::string(region) + "/Font/MessageFont.bffnt"));
    std::fprintf(stderr, "menu: the game's font: %d letters\n", read ? static_cast<int>(read->glyphs.size()) : 0);
    if (!read) return;
    std::scoped_lock guard{lock};
    font = read;
    version++;
}

} // namespace

std::shared_ptr<const Font> Get() {
    std::scoped_lock guard{lock};
    return font;
}

unsigned Version() { return version.load(); }

void ReadFrom(const std::string& path) {
    DumpFile* const d = dump_open(path.c_str());
    if (!d) return;
    uint8_t h[0x200], iv[0x60];
    uint64_t ncch = 0;
    int plain = 0;
    const auto le32 = [](const uint8_t* p) { return uint32_t{p[0]} | uint32_t{p[1]} << 8 | uint32_t{p[2]} << 16 | uint32_t{p[3]} << 24; };
    if (!dump_ncch(d, h, &ncch, &plain) && plain) {
        const uint64_t romfs = ncch + uint64_t{le32(h + 0x1B0)} * 0x200;   // (as main.c's load_dump)
        uint64_t program = 0;
        for (int i = 7; i >= 0; i--) program = program << 8 | h[0x118 + i];
        if (!dump_read(d, romfs, iv, sizeof iv) && !std::memcmp(iv, "IVFC", 4) && le32(iv + 0x4C) < 32) {
            const uint64_t block = 1u << le32(iv + 0x4C), image = romfs + ((0x60u + le32(iv + 0x08) + block - 1) & ~(block - 1));
            const uint64_t size = uint64_t{le32(iv + 0x48)} << 32 | le32(iv + 0x44);
            From(dump_release_of(program), [&](const char* name, size_t* n) { return albw_romfs_file_of(d, image, size, name, n); });
        }
    }
    dump_close(d);
}

bool ReadGame() {
    if (!g_dump) return false;
    From(g_release, [](const char* name, size_t* n) { return albw_romfs_file(name, n); });
    return true;
}

} // namespace ALBW::GameFont
