#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_0010E3B0_2C8;
struct S_0010E5D0;
struct S_0010E96C;
struct S_0010EAE8;
struct S_0010EC5C;
struct S_0010EC5C_;
namespace nn { namespace fs { class ArchiveEntry; } }
namespace sead { class Heap; }
namespace sead { class ThreadLocalStorage; }

// 0x4 bytes, as far as is known
struct S_0010EAE8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010EC5C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
class sead::ThreadLocalStorage
{
public:
    ThreadLocalStorage(); // 0010EDCC
    s32 getValue(); // 0010E294
    void setValue(s32 value); // 0010EDBC
    void free(); // 003CD95C

    s32 mSlot; // 0
};

// 0x4 bytes, as far as is known
struct S_0010E3B0_2C8
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_0010EC5C_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x20 bytes, as far as is known
struct S_0010E5D0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_0010E96C
{
    s32 unk0; // 0
};

void copyMemory(void* dest, void* src, u32 size); // 0010E3C4
void copyMemoryToOffset1(void* dest, void* src, s32 size, u32 destOffset); // 0010E524
void copyMemoryToOffset2(void* dest, void* src, s32 size); // 0010E5D0
void copyMemoryToOffset3(void* dest, void* src, s32 size); // 0010E66C
void moveMemory(void* dest, void* src, u32 size); // 0010E74C
void moveMemoryToOffset1(void* destEnd, void* srcEnd, s32 size, u32 destOffset); // 0010E8C0
void moveMemoryToOffset2(void* destEnd, void* srcEnd, s32 size); // 0010E96C
void moveMemoryToOffset3(void* destEnd, void* srcEnd, s32 size); // 0010EA08
namespace nn { namespace svc { s32 getThreadId(u32* outThreadId, s32 threadHandle); } } // 0010EAE8
namespace nn { namespace fs { s32 registerArchive(const char* archiveName, void* archive, bool a3, bool a4); } } // 0010EB00
namespace nn { namespace fs { s32 openRomArchive(void** outArchive, s32 maxFile, s32 maxDirectory, void* memory, u32 memorySize, bool isCacheUsed, void* path); } } // 0010EC5C

extern s8 data_006A6D34[];
extern nn::fs::ArchiveEntry sArchiveEntries[32];
extern s32 sIndependentHeapNum;
extern sead::Heap** sIndependentHeaps;
