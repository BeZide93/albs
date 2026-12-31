#pragma once

#include "Event/EventReceiver.hpp"
#include "Event/GameOverActionDelegate.hpp"
#include "Event/GameOverBranchDelegate.hpp"
#include "Event/MessageEvent.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class GameOverEvent;
class ObjFairy;
struct S_0033AC20_;
struct S_0058E194_F0;
struct S_C_006EE364_2D0;
struct S_C_006EE364_314;
struct S_C_006EE364_318;

// 0x30 bytes, as far as is known
struct S_0033AC20_
{
    S_0033AC20_* unk0; // 0
    u8 unk4[0x1c];
    s32 unk20; // 20
    sead::BufferedSafeString unk24; // 24
};

// 0x10 bytes, as far as is known
struct S_C_006EE364_318
{
    s32 unk0; // 0
    s32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0xc5 bytes, as far as is known
struct S_0058E194_F0
{
    u8 unk0[0xc4];
    u8 unkC4; // C4
};

// 0x563 bytes, as far as is known
struct S_C_006EE364_2D0
{
    u8 unk0[0x562];
    u8 unk562; // 562
};

// 0xc bytes, as far as is known
struct S_C_006EE364_314
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// What follows when the player's life runs out: a fairy revives them, or rented items are lost and the Game Over screen asks where to go on.
// 0x334 bytes
class GameOverEvent : public MessageEvent
{
public:
    SEAD_RTTI_OVERRIDE(GameOverEvent, MessageEvent);
    GameOverEvent(); // 00502E5C
    ~GameOverEvent(); // 00502F8C
    virtual void start(); // 00502DEC v10
    virtual void end(); // 00502DB0 v20
    bool updateAction(s32 action); // 005027FC
    s32 evaluateBranch(s32 branchNum, s32 branch); // 00502948
    s32 checkBranch(s32 branch); // 00502960
    void updateStageChange(); // 00502B40

    bool mIsWaitingForChoice; // 2CC
    bool mIsStageChangeRequested; // 2CD
    bool mCanContinue; // 2CE
    bool mCanEndRevival; // 2CF
    ObjFairy* mFairy; // 2D0
    u8 mFairyStep; // 2D4
    u8 unk2D5[0x3];
    GameOverBranchDelegate mBranchDelegate; // 2D8
    GameOverActionDelegate mActionDelegate; // 2E8
    EventReceiver mEventReceiver; // 2F8
};

bool hasRentalItem(); // 0017B640
bool dropRentalItems(); // 0017CAB8
bool collectRentalItems(); // 0017CCCC
s32 spawnDropRentalItem(sead::Vector3f* position, s32 angle, s16 item); // 0033AC20
ObjFairy* spawnReviveFairy(); // 004E712C

extern s32 cActorId_NpcBirdLift;
