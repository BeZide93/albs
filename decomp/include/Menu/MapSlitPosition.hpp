#pragma once

#include "Math/Vector.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class MapSlit;
class MapSlitPosition;
class PinSticked;
struct S_002C0AB4_4C;
struct S_00445FC4_214;
struct S_004488CC_1B4;
struct S_004488CC_1B4_0;
struct S_004488CC_1C;
struct S_0044B62C_1B4;
struct S_0044B62C_20C;
struct S_00481500__1C;
struct S_00481500__1C_0;
struct S_0058D8C8;
namespace nw { namespace lyt { class Pane; } }

// 0x4 bytes, as far as is known
struct S_002C0AB4_4C
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
class MapSlitPosition
{
public:
    f32 mX; // 0
    f32 mY; // 4
};

// 0x4 bytes, as far as is known
struct S_004488CC_1B4
{
    S_004488CC_1B4_0* unk0; // 0
};

// 0x9c bytes, as far as is known
struct S_0044B62C_20C
{
    u8 unk0[0x90];
    LayoutAnim unk90; // 90
};

// 0x4 bytes, as far as is known
struct S_0044B62C_1B4
{
    PinSticked* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00481500__1C
{
    S_00481500__1C_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_00481500__1C_0
{
    u8 unk0[0x10];
    nw::lyt::Pane* unk10; // 10
};

// While it is free its first word leads to the next free one.
// 0x54 bytes, as far as is known
class MapSlit
{
public:
    sead::Vector3f mVertices[6]; // 0
    s32 mIsLarge; // 48
    sead::ListNode mListNode; // 4C
};

// 0xf bytes, as far as is known
struct S_00445FC4_214
{
    u8 unk0[0xd];
    u8 unkD; // D
    u8 unkE; // E
};

// 0xf bytes, as far as is known
struct S_004488CC_1B4_0
{
    u8 unk0[0xd];
    u8 unkD; // D
    u8 unkE; // E
};

// 0x10 bytes, as far as is known
struct S_004488CC_1C
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
};

// 0xf bytes, as far as is known
struct S_0058D8C8
{
    u8 unk0[0xd];
    u8 unkD; // D
    u8 unkE; // E
};

extern sead::SafeString sFieldMapLayoutName;
