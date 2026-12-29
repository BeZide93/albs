#pragma once

#include "Types.hpp"

class ActorBase;
class ActorParam;
class Animator;
class LayoutWidget;
class LayoutWindow;
class NpcBugBoy;
class NpcPriest;
struct S_0060B2F4;
struct S_0060B410;
struct S_0060B410_7A0;
struct S_0060B5D4;
struct S_0060B5D4_;

// 0x914 bytes, as far as is known
struct S_0060B2F4
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x5ed];
    u8 unk911; // 911
    u8 unk912[0x2];
};

// 0x138 bytes, as far as is known
struct S_0060B410_7A0
{
    u8 unk0[0x134];
    f32 unk134; // 134
};

// 0x10 bytes, as far as is known
struct S_0060B5D4_
{
    u8 unk0[0xf];
    u8 unkF; // F
};

// 0x10 bytes, as far as is known
struct S_0060B5D4
{
    u8 unk0[0xf];
    u8 unkF; // F
};

// 0x8b0 bytes, as far as is known
struct S_0060B410
{
    s32 unk0; // 0
    u8 unk4[0x2e];
    s16 unk32; // 32
    u8 unk34[0x2ec];
    s32 unk320; // 320
    u8 unk324[0x464];
    s32 unk788; // 788
    u8 unk78C[0x14];
    S_0060B410_7A0* unk7A0; // 7A0
    u8 unk7A4[0x8];
    Animator* unk7AC; // 7AC
    u8 unk7B0[0xa3];
    u8 unk853; // 853
    u8 unk854[0x1];
    u8 unk855; // 855
    u8 unk856[0x56];
    s32 unk8AC; // 8AC
};

ActorBase* createMojSeesaw(ActorParam* param); // 0060B2CC
NpcBugBoy* createNpcBugBoy(ActorParam* param); // 0060B2F4
ActorBase* createNpcDanpei(ActorParam* param); // 0060B360
ActorBase* createNpcKinSta(ActorParam* param); // 0060B38C
ActorBase* createNpcMedium(ActorParam* param); // 0060B3B8
ActorBase* createNpcMobman(ActorParam* param); // 0060B3E4
NpcPriest* createNpcPriest(ActorParam* param); // 0060B410
ActorBase* createObjIceRod(ActorParam* param); // 0060B4F0
ActorBase* createObjIcicle(ActorParam* param); // 0060B51C
ActorBase* createObjKinSta(ActorParam* param); // 0060B544
ActorBase* createObjMedusa(ActorParam* param); // 0060B570
ActorBase* createObjWinder(ActorParam* param); // 0060B598
s32 compareWindowPriority(LayoutWindow* a, LayoutWindow* b); // 0060B5C4
s32 compareWidgetPriority(LayoutWidget* a, LayoutWidget* b); // 0060B5D4
