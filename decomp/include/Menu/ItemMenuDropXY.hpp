#pragma once

#include "Layout/ItemIconTypes.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ItemButton;
class ItemDrag;
class ItemMenu;
struct S_00477554;
struct S_00477554_208;
struct S_00477584;
struct S_00477584_1F4;
struct S_00477584_1F8;
struct S_00477584_200;

// 0x20c bytes, as far as is known
struct S_00477554
{
    u8 unk0[0xf0];
    StateMachine<ItemMenu> unkF0; // F0
    u8 unk114[0xf4];
    S_00477554_208* unk208; // 208
};

// 0x25 bytes, as far as is known
struct S_00477554_208
{
    u8 unk0[0x24];
    u8 unk24; // 24
};

// 0x30c bytes, as far as is known
struct S_00477584
{
    u8 unk0[0xf0];
    StateMachine<ItemMenu> unkF0; // F0
    u8 unk114[0xe0];
    S_00477584_1F4* unk1F4; // 1F4
    S_00477584_1F8* unk1F8; // 1F8
    u8 unk1FC[0x4];
    S_00477584_200* unk200; // 200
    u8 unk204[0x104];
    s8 unk308; // 308
    u8 unk309[0x1];
    s8 unk30A; // 30A
    u8 unk30B[0x1];
};

// 0xe8 bytes, as far as is known
struct S_00477584_1F4
{
    u8 unk0[0x38];
    StateMachine<ItemButton> unk38; // 38
    u8 unk5C[0x4];
    ItemIcon unk60; // 60
    u8 unkB0[0x34];
    s8 unkE4; // E4
    u8 unkE5[0x3];
};

// 0xe8 bytes, as far as is known
struct S_00477584_1F8
{
    u8 unk0[0x38];
    StateMachine<ItemButton> unk38; // 38
    u8 unk5C[0x4];
    ItemIcon unk60; // 60
    u8 unkB0[0x34];
    s8 unkE4; // E4
    u8 unkE5[0x3];
};

// 0xb8 bytes, as far as is known
struct S_00477584_200
{
    u8 unk0[0x20];
    StateMachine<ItemDrag> unk20; // 20
    u8 unk44[0x70];
    s8 unkB4; // B4
    u8 unkB5[0x3];
};
