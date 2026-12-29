#pragma once

#include "Types.hpp"

class Actor;
class ActorBase;
class EnemyMedium;
class ObjApple;
struct S_00120B44;
struct S_00120FBC_;

// 0xc bytes, as far as is known
struct S_00120FBC_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_00120B44
{
    u8 unk0[0x4];
};

u16 getEventFlagIndex(u16 flag); // 00120B44
void hitEnemyWithDalian(ActorBase* actor, s32 frames); // 00120B58
void hitEnemyWithPotion(ActorBase* actor, s32 frames); // 00120C28
void checkEnemiesGone(ActorBase* actor, s32 placementId); // 00120D00
void startMedium(EnemyMedium* actor); // 00120E50
void dropApple(ObjApple* actor, s32 a1); // 00120F3C

extern s32 cActorId_ObjAppleRed;
extern s32 cActorId_AreaEventTalk;
extern s32 cActorId_TagHolocaustChecker;
extern f32 sMediumAnimFrame;
extern Actor* sAttackItemUser;
extern s32 sPotionDamage;
