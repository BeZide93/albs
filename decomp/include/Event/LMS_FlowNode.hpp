#pragma once

#include "Event/FlowNodeType.hpp"
#include "Types.hpp"

class FlowBranchHandler;
class LMS_FlowNode;
struct S_C_006DF750_0;
struct S_C_006DF750_110;
struct S_C_006DF750_1C;
struct S_C_006DF750_1C_0;
struct S_C_006DF750_24;
struct S_C_006DF750_24_0;
struct S_C_006DF750_80;

// 0x50 bytes, as far as is known
struct S_C_006DF750_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    u8 unk3C[0x8];
    s32 unk44; // 44
    u8 unk48[0x4];
    s32 unk4C; // 4C
};

// One step of a flowchart. What mKind and mParam mean depends on the type: event kind and its argument, branch kind and its argument, or for messages and jumps the number of the file in the message project.
// 0x10 bytes, as far as is known
class LMS_FlowNode
{
public:
    FlowNodeType mType; // 0
    u8 unk1[0x3];
    s32 mParam; // 4
    u16 mNextNode; // 8
    u16 mKind; // A
    u16 mBranchNum; // C
    u8 unkE[0x2];
};

// 0xc bytes, as far as is known
struct S_C_006DF750_24_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x10 bytes, as far as is known
struct S_C_006DF750_1C_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_C_006DF750_24
{
    S_C_006DF750_24_0* unk0; // 0
};

// Answers the branches of kind 0 to 2 for whoever has set it; without one the player's items decide.
// 0x4 bytes, as far as is known
class FlowBranchHandler
{
public:
    s32* unk0; // 0
};

// 0x3dc bytes, as far as is known
struct S_C_006DF750_80
{
    u8 unk0[0x3d0];
    s32 unk3D0; // 3D0
    s32 unk3D4; // 3D4
    s32 unk3D8; // 3D8
};

// 0xc bytes, as far as is known
struct S_C_006DF750_110
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x18 bytes, as far as is known
struct S_C_006DF750_1C
{
    S_C_006DF750_1C_0* unk0; // 0
    u8 unk4[0x10];
    s32 unk14; // 14
};
