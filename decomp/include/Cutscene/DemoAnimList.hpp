#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DemoAnimList;
class ModelResource;
struct S_001FEC30_0;
struct S_001FEFBC;
struct S_001FF08C_0;
struct S_001FF08C_8;
struct S_001FF08C_8_0;

// Names of the animations that an actor plays one after the other in a cutscene.
// 0x588 bytes, as far as is known
class DemoAnimList
{
public:
    DemoAnimList(); // 0019D280
    ~DemoAnimList(); // 0019D3A4
    s32 add(const sead::SafeString& name, sead::SafeString* modelName); // 0019D01C

    sead::FixedSafeString<30> mNames[32]; // 0
    s32 mNum; // 580
    ModelResource* mResource; // 584
};

// 0x8 bytes, as far as is known
struct S_001FEFBC
{
    u8 unk0[0x4];
    f32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_001FF08C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_001FEC30_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x1c bytes, as far as is known
struct S_001FF08C_8_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0xb0 bytes, as far as is known
struct S_001FF08C_8
{
    S_001FF08C_8_0* unk0; // 0
    u8 unk4[0x7c];
    sead::Matrix34f unk80; // 80
};
