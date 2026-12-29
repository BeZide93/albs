#pragma once

#include "Raw.hpp"
#include "Types.hpp"

class ByamlIter;
struct S_C_006E3450_110;
class SceneCameraParam;

// Camera settings of a scene; mAngleX is in degrees.
// 0x28 bytes, as far as is known
class SceneCameraParam
{
public:
    bool load(ByamlIter* root, const char* name); // 002E1BC4

    f32 mAngleX; // 0
    u8 unk4[0x10];
    f32 mLevelDistance; // 14
    f32 mDistance; // 18
    f32 mStereoFactor; // 1C
    s32 mFovy; // 20
    bool mIsHeightFixed; // 24
    bool mIsAngleFixed; // 25
    s8 mIsRealStereo; // 26
    bool mIsDefault; // 27
};

// 0x4 bytes, as far as is known
struct S_C_006E3450_110
{
    u8 unk0[0x4];
};
