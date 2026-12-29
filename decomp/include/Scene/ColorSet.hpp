#pragma once

#include "Types.hpp"

class ByamlIter;
class ColorSet;
struct S_0016A508_0;
struct S_001B8C78;
namespace sead { class Color4u8; }

// Colors of materials, shades, shadows and dark places, from a file in Byaml/ColorSet.
// 0x1e8 bytes, as far as is known
class ColorSet
{
public:
    ColorSet(); // 0016A878
    void reset(); // 0016A65C
    void load(ByamlIter* iter); // 0016A508
    void override(ColorSet* source); // 0016A7E8

    s32 mMaterialColorNum; // 0
    sead::Color4u8* mMaterialColors; // 4
    s32 mShadeColorNum; // 8
    sead::Color4u8* mShadeColors; // C
    s32 mShadowColorNum; // 10
    sead::Color4u8* mShadowColors; // 14
    s32 mDarkColorNum; // 18
    sead::Color4u8* mDarkColors; // 1C
    u8 unk20[0x1c8];
};

// 0x57f bytes, as far as is known
struct S_001B8C78
{
    u8 unk0[0x57a];
    u8 unk57A; // 57A
    u8 unk57B; // 57B
    u8 unk57C[0x2];
    u8 unk57E; // 57E
};

// 0x4 bytes, as far as is known
struct S_0016A508_0
{
    u8 unk0[0x4];
};

extern u8 data_006F6B40[];
