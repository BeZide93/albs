#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

class H3dAnimation;
class H3dCamera;
struct S_0010B380_0;
struct S_0010B380_3C;
struct S_0010B380_48;
struct S_0010B380_54;
struct S_0010B380_78;
struct S_0010B380_90;
struct S_00504AEC_4;
namespace sead { class Heap; }

// 0x4 bytes, as far as is known
struct S_0010B380_48
{
    H3dCamera* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010B380_90
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010B380_78
{
    H3dAnimation* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010B380_3C
{
    const char* unk0; // 0
};

// 0x34 bytes, as far as is known
struct S_0010B380_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u8 unk18[0x2];
    s16 unk1A; // 1A
    u8 unk1C[0x16];
    u16 unk32; // 32
};

// 0x4 bytes, as far as is known
struct S_0010B380_54
{
    S_00504AEC_4* unk0; // 0
};

namespace nn { namespace camera { s32 cmdActivate(u8 cameras); } } // 0010B32C
namespace sead { void* allocatePtrArrayBuffer(sead::PtrArrayImpl* array, s32 capacity, sead::Heap* heap, s32 alignment); } // 0010B380
namespace sead { bool isRoomInPtrArray(sead::PtrArrayImpl* array, s32 position, s32 num); } // 0010B3C0
