#pragma once

#include "Layout/ItemIconTypes.hpp"
#include "Library/LinkListConstructors.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Math/Vector.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class AnimLayout;
class DungeonMap;
class FieldMap;
class InOutWidget;
class ItemButton;
class ItemDrag;
class ItemMenu;
class ItemSlider;
class MainSystemBase;
class MenuMgr;
struct S_001672F8_0_10;
struct S_003FF898_;
struct S_003FF898_0;
struct S_003FF8D0;
struct S_003FF904;
struct S_00421E00;
struct S_00421E00_;
struct S_00421E00_1C;
struct S_00421E00_1C_0;
struct S_00421E00__1C;
struct S_00421E00__1C_0;
struct S_0043C0F0;
struct S_0043D830;
struct S_004478BC_218;
struct S_00447E28_0;
struct S_00448244_1B4;
struct S_00448244_1B4_0;
struct S_00448244_214;
struct S_00448354_1C;
struct S_00448354_1C_C;
struct S_00448E30_210;
struct S_00448E30_230;
struct S_0044F468;
struct S_0045F574;
struct S_0045FFD4;
struct S_0045FFD4_0;
struct S_0045FFD4_8;
struct S_0045FFD4_C;
struct S_0046A1D4_0;
struct S_004778C8;
struct S_004778C8_1F4;
struct S_004778C8_1F8;
struct S_004778C8_200;
struct S_00477E98;
struct S_00477E98_200;
struct S_00477FD4;
struct S_0047819C;
struct S_0047819C_214;
struct S_004784B8;
struct S_004784B8_1F4;
struct S_004784B8_1F4_1C;
struct S_004784B8_1F4_1C_0;
struct S_004784B8_1F4_1C_0_10;
struct S_004784B8_1F8;
struct S_004784B8_1F8_1C;
struct S_004784B8_1F8_1C_0;
struct S_004784B8_1F8_1C_0_10;
struct S_004784B8_200;
struct S_004784B8_204;
struct S_00478930_1F4;
struct S_00478930_1F8;
struct S_004789B0_208;
struct S_00478EB0_1F4;
struct S_00478EB0_1F8;
struct S_004793F8;
struct S_00479694;
struct S_004799F0;
struct S_004799F0_208;
struct S_00479A74;
struct S_00479A74_1F4;
struct S_00479A74_1F4_1C;
struct S_00479A74_1F4_1C_0;
struct S_00479A74_1F4_1C_0_10;
struct S_00479A74_1F8;
struct S_00479A74_1F8_1C;
struct S_00479A74_1F8_1C_0;
struct S_00479A74_1F8_1C_0_10;
struct S_00479A74_200;
struct S_00479E74;
struct S_0047A098;
struct S_0047A098_1F4;
struct S_0047A098_1F8;
struct S_0047A160;
struct S_0047A160_14;
struct S_0047A160_1F4;
struct S_0047A1E0;
struct S_0047A1E0_14;
struct S_0047A1E0_1F8;
struct S_0047A490_208;
struct S_0047B9F4;
struct S_0047B9F4_1F4;
struct S_0047B9F4_1F8;
struct S_0047B9F4_200;
struct S_0047B9F4_204;
struct S_005391C4;
struct S_005391C4_10;
struct S_005438D8;
struct S_0058DEB8;
struct S_0058DEB8_70;
namespace nw { namespace lyt { class Pane; } }

// 0x1c bytes, as far as is known
struct S_003FF898_
{
    u8 unk0[0x10];
    nw::ut::internal::LinkListImpl unk10; // 10
};

// 0xc bytes, as far as is known
struct S_003FF8D0
{
    u8 unk0[0x4];
    nw::ut::internal::LinkListNode unk4; // 4
};

// 0x1c bytes, as far as is known
struct S_003FF904
{
    u8 unk0[0x10];
    nw::ut::internal::LinkListImpl unk10; // 10
};

// 0x44 bytes, as far as is known
struct S_003FF898_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

// 0x64 bytes, as far as is known
struct S_00421E00_
{
    u8 unk0[0x1c];
    S_00421E00__1C* unk1C; // 1C
    u8 unk20[0x3c];
    sead::SafeString unk5C; // 5C
};

// 0x74 bytes, as far as is known
struct S_00421E00__1C
{
    S_00421E00__1C_0* unk0; // 0
    u8 unk4[0x6c];
    u8 unk70; // 70
    u8 unk71[0x3];
};

// 0x14 bytes, as far as is known
struct S_00421E00__1C_0
{
    u8 unk0[0x10];
    nw::lyt::Pane* unk10; // 10
};

// 0x74 bytes, as far as is known
struct S_00421E00_1C
{
    S_00421E00_1C_0* unk0; // 0
    u8 unk4[0x6c];
    u8 unk70; // 70
    u8 unk71[0x3];
};

// 0x14 bytes, as far as is known
struct S_00421E00_1C_0
{
    u8 unk0[0x10];
    nw::lyt::Pane* unk10; // 10
};

// 0x2c bytes, as far as is known
struct S_00447E28_0
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_00448244_1B4
{
    S_00448244_1B4_0* unk0; // 0
};

// 0x38 bytes, as far as is known
struct S_00448354_1C_C
{
    u8 unk0[0x35];
    u8 unk35; // 35
    u8 unk36[0x2];
};

// 0x5e bytes, as far as is known
struct S_00448E30_210
{
    u8 unk0[0x5d];
    u8 unk5D; // 5D
};

// 0x38 bytes, as far as is known
struct S_0046A1D4_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x11c bytes, as far as is known
struct S_0045F574
{
    u8 unk0[0xd];
    u8 unkD; // D
    u8 unkE; // E
    u8 unkF[0x69];
    u8 unk78; // 78
    u8 unk79[0x9f];
    s8 unk118; // 118
    s8 unk119; // 119
    s8 unk11A; // 11A
    s8 unk11B; // 11B
};

// 0x30c bytes, as far as is known
struct S_004778C8
{
    u8 unk0[0x10];
    s32 unk10; // 10
    u8 unk14[0xdc];
    StateMachine<ItemMenu> unkF0; // F0
    u8 unk114[0xe0];
    S_004778C8_1F4* unk1F4; // 1F4
    S_004778C8_1F8* unk1F8; // 1F8
    s32 unk1FC; // 1FC
    S_004778C8_200* unk200; // 200
    u8 unk204[0x25];
    u8 unk229; // 229
    u8 unk22A; // 22A
    u8 unk22B[0xd];
    AnimLayout* unk238; // 238
    u8 unk23C[0x3c];
    LayoutAnim unk278; // 278
    u8 unk284[0x84];
    u8 unk308; // 308
    u8 unk309; // 309
    u8 unk30A; // 30A
    u8 unk30B[0x1];
};

// 0x30c bytes, as far as is known
struct S_00477E98
{
    u8 unk0[0xf0];
    StateMachine<ItemMenu> unkF0; // F0
    u8 unk114[0xec];
    S_00477E98_200* unk200; // 200
    u8 unk204[0x104];
    s8 unk308; // 308
    u8 unk309[0x3];
};

// 0x44 bytes, as far as is known
struct S_00477E98_200
{
    u8 unk0[0x20];
    StateMachine<ItemDrag> unk20; // 20
};

// 0x30c bytes, as far as is known
struct S_00477FD4
{
    u8 unk0[0xf0];
    StateMachine<ItemMenu> unkF0; // F0
    u8 unk114[0x4];
    s32 unk118; // 118
    u8 unk11C[0x1ee];
    s8 unk30A; // 30A
    u8 unk30B[0x1];
};

// 0x218 bytes, as far as is known
struct S_0047819C
{
    u8 unk0[0x214];
    S_0047819C_214* unk214; // 214
};

// 0x30c bytes, as far as is known
struct S_004784B8
{
    u8 unk0[0x168];
    s32 unk168; // 168
    u8 unk16C[0x88];
    S_004784B8_1F4* unk1F4; // 1F4
    S_004784B8_1F8* unk1F8; // 1F8
    u8 unk1FC[0x4];
    S_004784B8_200* unk200; // 200
    S_004784B8_204* unk204; // 204
    u8 unk208[0x100];
    s8 unk308; // 308
    u8 unk309[0x1];
    s8 unk30A; // 30A
    u8 unk30B[0x1];
};

// 0x20 bytes, as far as is known
struct S_004784B8_1F4
{
    u8 unk0[0x1c];
    S_004784B8_1F4_1C* unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_004784B8_1F4_1C
{
    S_004784B8_1F4_1C_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_004784B8_1F4_1C_0
{
    u8 unk0[0x10];
    S_004784B8_1F4_1C_0_10* unk10; // 10
};

// 0x48 bytes, as far as is known
struct S_004784B8_1F4_1C_0_10
{
    u8 unk0[0x48];
};

// 0x20 bytes, as far as is known
struct S_004784B8_1F8
{
    u8 unk0[0x1c];
    S_004784B8_1F8_1C* unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_004784B8_1F8_1C
{
    S_004784B8_1F8_1C_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_004784B8_1F8_1C_0
{
    u8 unk0[0x10];
    S_004784B8_1F8_1C_0_10* unk10; // 10
};

// 0x48 bytes, as far as is known
struct S_004784B8_1F8_1C_0_10
{
    u8 unk0[0x48];
};

// 0xe5 bytes, as far as is known
struct S_00478EB0_1F4
{
    u8 unk0[0xe4];
    s8 unkE4; // E4
};

// 0xe5 bytes, as far as is known
struct S_00478EB0_1F8
{
    u8 unk0[0xe4];
    s8 unkE4; // E4
};

// 0x29c bytes, as far as is known
struct S_004793F8
{
    u8 unk0[0x298];
    s32 unk298; // 298
};

// 0x30c bytes, as far as is known
struct S_00479694
{
    u8 unk0[0x114];
    u8 unk114; // 114
    u8 unk115; // 115
    u8 unk116; // 116
    u8 unk117[0x51];
    s32 unk168; // 168
    u8 unk16C[0x64];
    LayoutAnim unk1D0; // 1D0
    u8 unk1DC[0x12c];
    s8 unk308; // 308
    u8 unk309[0x3];
};

// 0x9c bytes, as far as is known
struct S_0044F468
{
    u8 unk0[0xd];
    u8 unkD; // D
    u8 unkE; // E
    u8 unkF[0x9];
    s32 unk18; // 18
    u8 unk1C[0x41];
    u8 unk5D; // 5D
    u8 unk5E[0x3a];
    u8 unk98; // 98
    u8 unk99[0x1];
    u8 unk9A; // 9A
    u8 unk9B[0x1];
};

// 0x290 bytes, as far as is known
struct S_004799F0
{
    u8 unk0[0x114];
    u8 unk114; // 114
    u8 unk115[0xbb];
    LayoutAnim unk1D0; // 1D0
    u8 unk1DC[0xc];
    LayoutAnim unk1E8; // 1E8
    u8 unk1F4[0x9c];
};

// 0x314 bytes, as far as is known
struct S_00479A74
{
    u8 unk0[0x1f4];
    S_00479A74_1F4* unk1F4; // 1F4
    S_00479A74_1F8* unk1F8; // 1F8
    u8 unk1FC[0x4];
    S_00479A74_200* unk200; // 200
    u8 unk204[0x104];
    u8 unk308; // 308
    u8 unk309[0x8];
    u8 unk311; // 311
    u8 unk312[0x2];
};

// 0xe8 bytes, as far as is known
struct S_00479A74_1F4
{
    u8 unk0[0x1c];
    S_00479A74_1F4_1C* unk1C; // 1C
    u8 unk20[0xc4];
    s8 unkE4; // E4
    u8 unkE5[0x3];
};

// 0x4 bytes, as far as is known
struct S_00479A74_1F4_1C
{
    S_00479A74_1F4_1C_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_00479A74_1F4_1C_0
{
    u8 unk0[0x10];
    S_00479A74_1F4_1C_0_10* unk10; // 10
};

// 0x48 bytes, as far as is known
struct S_00479A74_1F4_1C_0_10
{
    u8 unk0[0x48];
};

// 0xb8 bytes, as far as is known
struct S_00479A74_200
{
    u8 unk0[0x20];
    StateMachine<ItemDrag> unk20; // 20
    u8 unk44[0x68];
    f32 unkAC; // AC
    f32 unkB0; // B0
    s8 unkB4; // B4
    u8 unkB5[0x3];
};

// 0xe8 bytes, as far as is known
struct S_00479A74_1F8
{
    u8 unk0[0x1c];
    S_00479A74_1F8_1C* unk1C; // 1C
    u8 unk20[0xc4];
    s8 unkE4; // E4
    u8 unkE5[0x3];
};

// 0x4 bytes, as far as is known
struct S_00479A74_1F8_1C
{
    S_00479A74_1F8_1C_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_00479A74_1F8_1C_0
{
    u8 unk0[0x10];
    S_00479A74_1F8_1C_0_10* unk10; // 10
};

// 0x48 bytes, as far as is known
struct S_00479A74_1F8_1C_0_10
{
    u8 unk0[0x48];
};

// 0x29c bytes, as far as is known
struct S_00479E74
{
    u8 unk0[0xf0];
    StateMachine<ItemMenu> unkF0; // F0
    u8 unk114[0x184];
    s32 unk298; // 298
};

// 0x1fc bytes, as far as is known
struct S_0047A098
{
    u8 unk0[0x1f4];
    S_0047A098_1F4* unk1F4; // 1F4
    S_0047A098_1F8* unk1F8; // 1F8
};

// 0x1f8 bytes, as far as is known
struct S_0047A160
{
    u8 unk0[0x14];
    S_0047A160_14* unk14; // 14
    u8 unk18[0xd8];
    StateMachine<ItemMenu> unkF0; // F0
    u8 unk114[0xe0];
    S_0047A160_1F4* unk1F4; // 1F4
};

// 0x18 bytes, as far as is known
struct S_0047A160_14
{
    u8 unk0[0x16];
    u16 unk16; // 16
};

// 0x1fc bytes, as far as is known
struct S_0047A1E0
{
    u8 unk0[0x14];
    S_0047A1E0_14* unk14; // 14
    u8 unk18[0xd8];
    StateMachine<ItemMenu> unkF0; // F0
    u8 unk114[0xe4];
    S_0047A1E0_1F8* unk1F8; // 1F8
};

// 0x18 bytes, as far as is known
struct S_0047A1E0_14
{
    u8 unk0[0x16];
    u16 unk16; // 16
};

// 0x4 bytes, as far as is known
struct S_0045FFD4_C
{
    S_0045FFD4_C* unk0; // 0
};

// 0x70 bytes, as far as is known
struct S_0045FFD4
{
    s32 unk0; // 0
    s32 unk4; // 4
    S_0045FFD4_8* unk8; // 8
    S_0045FFD4_C* unkC; // C
    S_0045FFD4_C* unk10; // 10
    S_0045FFD4_C unk14; // 14
    u8 unk18[0x48];
    s32 unk60; // 60
    sead::BufferedSafeString unk64; // 64
};

// 0x4 bytes, as far as is known
struct S_0045FFD4_0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0045FFD4_8
{
    S_0045FFD4_C* unk0; // 0
};

// 0x30c bytes, as far as is known
struct S_0047B9F4
{
    u8 unk0[0xf0];
    StateMachine<ItemMenu> unkF0; // F0
    u8 unk114[0x54];
    s32 unk168; // 168
    u8 unk16C[0x88];
    S_0047B9F4_1F4* unk1F4; // 1F4
    S_0047B9F4_1F8* unk1F8; // 1F8
    u8 unk1FC[0x4];
    S_0047B9F4_200* unk200; // 200
    S_0047B9F4_204* unk204; // 204
    u8 unk208[0x100];
    s8 unk308; // 308
    u8 unk309[0x1];
    s8 unk30A; // 30A
    u8 unk30B[0x1];
};

// 0xb8 bytes, as far as is known
struct S_0047B9F4_204
{
    u8 unk0[0x20];
    StateMachine<ItemDrag> unk20; // 20
    u8 unk44[0x70];
    s8 unkB4; // B4
    u8 unkB5[0x3];
};

// 0xb8 bytes, as far as is known
struct S_0047B9F4_200
{
    u8 unk0[0x20];
    StateMachine<ItemDrag> unk20; // 20
    u8 unk44[0x70];
    s8 unkB4; // B4
    u8 unkB5[0x3];
};

// 0x14 bytes, as far as is known
struct S_005391C4
{
    u8 unk0[0x10];
    S_005391C4_10* unk10; // 10
};

// 0x8 bytes, as far as is known
struct S_005438D8
{
    u8 unk0[0x4];
    nw::lyt::Pane* unk4; // 4
};

// 0x78 bytes, as far as is known
struct S_0058DEB8
{
    u8 unk0[0x70];
    S_0058DEB8_70* unk70; // 70
    s16 unk74; // 74
    u8 unk76[0x2];
};

// 0x68 bytes, as far as is known
struct S_004478BC_218
{
    u8 unk0[0x3c];
    f32 unk3C; // 3C
    f32 unk40; // 40
    u8 unk44[0x4];
    f32 unk48; // 48
    u8 unk4C[0x8];
    f32 unk54; // 54
    u8 unk58[0x4];
    f32 unk5C; // 5C
    u8 unk60[0x4];
    f32 unk64; // 64
};

// 0x6d bytes, as far as is known
struct S_00448244_1B4_0
{
    u8 unk0[0xd];
    u8 unkD; // D
    u8 unkE; // E
    u8 unkF[0x5d];
    u8 unk6C; // 6C
};

// 0xf bytes, as far as is known
struct S_00448244_214
{
    u8 unk0[0xd];
    u8 unkD; // D
    u8 unkE; // E
};

// 0x10 bytes, as far as is known
struct S_00448354_1C
{
    u8 unk0[0x8];
    s32 unk8; // 8
    S_00448354_1C_C* unkC; // C
};

// 0x18 bytes, as far as is known
struct S_00448E30_230
{
    u8 unk0[0x16];
    u16 unk16; // 16
};

// 0x48 bytes, as far as is known
struct S_001672F8_0_10
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    s32 unk20; // 20
    f32 unk24; // 24
    u8 unk28[0x1c];
    u8 unk44; // 44
    u8 unk45[0x3];
};

// 0xf8 bytes, as far as is known
struct S_004778C8_1F4
{
    u8 unk0[0x3c];
    u8 unk3C; // 3C
    u8 unk3D[0xba];
    u8 unkF7; // F7
};

// 0xb8 bytes, as far as is known
struct S_004778C8_200
{
    u8 unk0[0x20];
    StateMachine<ItemDrag> unk20; // 20
    ItemIcon unk44; // 44
    u8 unk94[0x18];
    s32 unkAC; // AC
    s32 unkB0; // B0
    u8 unkB4; // B4
    u8 unkB5[0x3];
};

// 0xf8 bytes, as far as is known
struct S_004778C8_1F8
{
    u8 unk0[0x3c];
    u8 unk3C; // 3C
    u8 unk3D[0xba];
    u8 unkF7; // F7
};

// 0x99 bytes, as far as is known
struct S_0047819C_214
{
    u8 unk0[0x98];
    u8 unk98; // 98
};

// 0xb8 bytes, as far as is known
struct S_004784B8_200
{
    u8 unk0[0x20];
    StateMachine<ItemDrag> unk20; // 20
    u8 unk44[0x68];
    s32 unkAC; // AC
    f32 unkB0; // B0
    s8 unkB4; // B4
    u8 unkB5[0x3];
};

// 0xb8 bytes, as far as is known
struct S_004784B8_204
{
    u8 unk0[0x1c];
    AnimLayout* unk1C; // 1C
    StateMachine<ItemDrag> unk20; // 20
    ItemIcon unk44; // 44
    u8 unk94[0x18];
    f32 unkAC; // AC
    f32 unkB0; // B0
    u8 unkB4; // B4
    u8 unkB5[0x3];
};

// 0xf8 bytes, as far as is known
struct S_00478930_1F4
{
    u8 unk0[0x38];
    StateMachine<ItemButton> unk38; // 38
    u8 unk5C[0x9b];
    u8 unkF7; // F7
};

// 0xf8 bytes, as far as is known
struct S_00478930_1F8
{
    u8 unk0[0x38];
    StateMachine<ItemButton> unk38; // 38
    u8 unk5C[0x9b];
    u8 unkF7; // F7
};

// 0x7c bytes, as far as is known
struct S_004789B0_208
{
    u8 unk0[0x20];
    StateMachine<ItemSlider> unk20; // 20
    u8 unk44[0x35];
    u8 unk79; // 79
    u8 unk7A[0x2];
};

// 0x64 bytes, as far as is known
struct S_00421E00
{
    u8 unk0[0x1c];
    S_00421E00_1C* unk1C; // 1C
    u8 unk20[0x3c];
    sead::SafeString unk5C; // 5C
};

// 0x44 bytes, as far as is known
struct S_004799F0_208
{
    u8 unk0[0x20];
    StateMachine<ItemSlider> unk20; // 20
};

// 0x5c bytes, as far as is known
struct S_0047A098_1F4
{
    u8 unk0[0x38];
    StateMachine<ItemButton> unk38; // 38
};

// 0x5c bytes, as far as is known
struct S_0047A098_1F8
{
    u8 unk0[0x38];
    StateMachine<ItemButton> unk38; // 38
};

// 0x5c bytes, as far as is known
struct S_0047A160_1F4
{
    u8 unk0[0x38];
    StateMachine<ItemButton> unk38; // 38
};

// 0x5c bytes, as far as is known
struct S_0047A1E0_1F8
{
    u8 unk0[0x38];
    StateMachine<ItemButton> unk38; // 38
};

// 0x78 bytes, as far as is known
struct S_0047A490_208
{
    u8 unk0[0x24];
    u8 unk24; // 24
    u8 unk25[0x3f];
    f32 unk64; // 64
    f32 unk68; // 68
    u8 unk6C[0x4];
    f32 unk70; // 70
    f32 unk74; // 74
};

// 0xe8 bytes, as far as is known
struct S_0047B9F4_1F4
{
    u8 unk0[0x38];
    StateMachine<ItemButton> unk38; // 38
    u8 unk5C[0x4];
    ItemIcon unk60; // 60
    u8 unkB0[0x34];
    u8 unkE4; // E4
    u8 unkE5[0x3];
};

// 0xe8 bytes, as far as is known
struct S_0047B9F4_1F8
{
    u8 unk0[0x38];
    StateMachine<ItemButton> unk38; // 38
    u8 unk5C[0x4];
    ItemIcon unk60; // 60
    u8 unkB0[0x34];
    u8 unkE4; // E4
    u8 unkE5[0x3];
};

// 0x158 bytes, as far as is known
struct S_0043C0F0
{
    u8 unk0[0x148];
    s32 unk148; // 148
    u8 unk14C[0x4];
    DungeonMap* unk150; // 150
    FieldMap* unk154; // 154
};

// 0x158 bytes, as far as is known
struct S_0043D830
{
    u8 unk0[0x148];
    s32 unk148; // 148
    u8 unk14C[0x4];
    DungeonMap* unk150; // 150
    FieldMap* unk154; // 154
};

// 0x100 bytes, as far as is known
struct S_005391C4_10
{
    u8 unk0[0xfc];
    s32 unkFC; // FC
};

// 0xf bytes, as far as is known
struct S_0058DEB8_70
{
    u8 unk0[0xd];
    u8 unkD; // D
    u8 unkE; // E
};

void func_00421E00(S_00421E00_* a0, S_00421E00* a1); // 00421E00
void func_0043C0F0(S_0043C0F0* a0); // 0043C0F0
void func_0043C694(MainSystemBase* a0); // 0043C694
void func_0043D830(S_0043D830* a0); // 0043D830
void func_0044F468(S_0044F468* a0); // 0044F468
void func_0044F480(S_0044F468* a0); // 0044F480
void func_00472E5C(InOutWidget* a0); // 00472E5C
void func_00477CE4(ItemMenu* a0, s32 a1); // 00477CE4
void func_00477E98(S_00477E98* a0); // 00477E98
void func_00477FD4(S_00477FD4* a0); // 00477FD4
void func_0047819C(S_0047819C* a0); // 0047819C
void func_004781F0(ItemMenu* a0); // 004781F0
void func_004784B8(S_004784B8* a0); // 004784B8
void func_004793F8(S_004793F8* a0); // 004793F8
void func_00479694(S_00479694* a0); // 00479694
AnimLayout* func_00479918(ItemMenu* a0); // 00479918
void func_004799F0(S_004799F0* a0); // 004799F0
void func_00479A74(S_00479A74* a0); // 00479A74
void func_00479E74(S_00479E74* a0); // 00479E74
void func_00479FE4(ItemMenu* a0); // 00479FE4
void func_0047A094(); // 0047A094
void func_0047A098(S_0047A098* a0); // 0047A098
void func_0047A160(S_0047A160* a0); // 0047A160
void func_0047A1E0(S_0047A1E0* a0); // 0047A1E0
s32 getItemPanelIndex(s32 item); // 0047A8C4
void func_0047B87C(ItemMenu* a0); // 0047B87C
void func_0047B9F4(S_0047B9F4* a0); // 0047B9F4
void func_00519084(MenuMgr* a0); // 00519084
void func_0051B1F8(MenuMgr* a0); // 0051B1F8
void func_0051B404(MenuMgr* a0); // 0051B404
void func_0051BDF0(MenuMgr* a0); // 0051BDF0
s32 func_005391C4(S_005391C4* a0); // 005391C4
s32 func_0058DEB8(S_0058DEB8* a0); // 0058DEB8
s32 func_0058DEF4(); // 0058DEF4

extern MenuMgr* sMenuMgr;
extern sead::Vector3f sItemMenuEffectStartPosition;
