#pragma once

#include "Library/OsConfigDsp.hpp"
#include "Types.hpp"

struct S_005612E4;
struct S_C_006EFA48_0;
struct S_C_006EFA48_4;
struct S_C_006EFA48_4_0;
namespace nn { namespace fs { class RomFsArchive; } }
namespace nn { namespace fs { class RomFsFile; } }

// 0x48 bytes, as far as is known
struct S_C_006EFA48_4_0
{
    u8 unk0[0x44];
    s32 unk44; // 44
};

// 0x8 bytes, as far as is known
struct S_005612E4
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0xf4 bytes, as far as is known
struct S_C_006EFA48_4
{
    S_C_006EFA48_4_0* unk0; // 0
    u8 unk4[0x8];
    s32 unkC; // C
    u8 unk10[0xcc];
    S_C_006EFA48_0* unkDC; // DC
    u8 unkE0[0x4];
    s32 unkE4; // E4
    nn::os::CriticalSection unkE8; // E8
};

// 0x38 bytes, as far as is known
struct S_C_006EFA48_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// A file inside a RomFS image: a stretch of the archive's own file.
// 0x1c bytes, as far as is known
class nn::fs::RomFsFile
{
public:
    virtual s32 read(s32* outSize, s32 positionLow, s32 positionHigh, void* buffer, s32 size); // 003C8498 v00
    virtual s32 write(s32* outSize, s32 positionLow, s32 positionHigh, void* buffer, s32 size, bool isFlushed); // 003C853C v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 getSize(s32* outSize); // 005612E4 v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual s32 flush(); // 003C8530 v14
    virtual s32 setPriority(s32 priority); // 003C8320 v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 openLinkFile(s32* outFile); // 003C8310 v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual s32 vf2C() { return 0; } // never called: not in the game, v2C
    virtual void destroy(); // 003C8448 v30
    virtual void close(); // 003C8548 v34

    nn::fs::RomFsArchive* mArchive; // 4
    s32 mStart[2]; // 8
    s32 mEnd[2]; // 10
    s32 mPriority; // 18
};
