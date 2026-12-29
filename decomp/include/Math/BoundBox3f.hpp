#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

struct S_0068B2DC_18;
struct S_0068B2DC_20;
class SceneCameraParamArray;

// 0x4 bytes, as far as is known
struct S_0068B2DC_18
{
    u8 unk0[0x4];
};

// The settings of one course's stages, with the memory they come from.
// 0x14 bytes, as far as is known
class SceneCameraParamArray
{
public:
    SceneCameraParamArray(); // 0068B1E4

    sead::PtrArrayImpl mParams; // 0
    void* mFree; // C
    void* mWork; // 10
};

// 0x10 bytes, as far as is known
struct S_0068B2DC_20
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
};
