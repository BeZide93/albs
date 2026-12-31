#pragma once

#include "Library/OsConfigDsp.hpp"
#include "Types.hpp"

struct S_C_006EFA8C_0;
struct S_C_006EFA8C_4;
namespace nn { namespace fs { class RomFsArchive; } }
namespace nn { namespace fs { class RomFsDirectory; } }

// 0x130 bytes, as far as is known
struct S_C_006EFA8C_4
{
    u8 unk0[0x118];
    S_C_006EFA8C_0* unk118; // 118
    u8 unk11C[0x4];
    s32 unk120; // 120
    nn::os::CriticalSection unk124; // 124
};

// 0x14 bytes, as far as is known
struct S_C_006EFA8C_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// An open directory inside a RomFS image.
// 0x18 bytes, as far as is known
class nn::fs::RomFsDirectory
{
public:
    virtual s32 read(s32* outNum, void* entries, s32 num) { return 0; } // never called: not in the game, v00
    virtual void destroy(); // 003C8820 v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual void close(); // 003C8870 v10

    nn::fs::RomFsArchive* mArchive; // 4
    s32 mNextDirectory; // 8
    s32 mNextFile; // C
    u8 unk10[0x4];
    s32 mPriority; // 14
};
