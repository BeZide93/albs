#pragma once

#include "Actor/EventPlayer.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyRupeeLikeStateBase;
struct S_00660BA4;
struct S_00660BA4_;
struct S_00660BA4__20;
struct S_00660CE8;
struct S_00660CE8_18;
struct S_00660CE8_20;

// 0x24 bytes, as far as is known
struct S_00660BA4_
{
    s32 unk0; // 0
    s8 unk4; // 4
    u8 unk5; // 5
    u8 unk6[0x2];
    s32 unk8; // 8
    s32 unkC; // C
    EventPlayer* unk10; // 10
    s32 unk14; // 14
    S_00660BA4* unk18; // 18
    u8 unk1C[0x4];
    S_00660BA4__20* unk20; // 20
};

// 0x24 bytes, as far as is known
struct S_00660CE8
{
    s32 unk0; // 0
    s8 unk4; // 4
    u8 unk5; // 5
    u8 unk6[0x2];
    s32 unk8; // 8
    s32 unkC; // C
    EventPlayer* unk10; // 10
    s32 unk14; // 14
    S_00660CE8_18* unk18; // 18
    u8 unk1C[0x4];
    S_00660CE8_20* unk20; // 20
};

// 0x8 bytes, as far as is known
struct S_00660BA4__20
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00660BA4
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00660CE8_20
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00660CE8_18
{
    s32 unk0; // 0
    s32 unk4; // 4
};

void exitState(StateMachine<EnemyRupeeLikeStateBase>* machine, s32 next); // 00660AE4
void enterState(StateMachine<EnemyRupeeLikeStateBase>* machine); // 00660B50
