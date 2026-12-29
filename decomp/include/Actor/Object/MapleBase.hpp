#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MapleAnim.hpp"
#include "Actor/Object/MapleBroomJointCallback.hpp"
#include "Actor/Object/MapleHeadJointCallback.hpp"
#include "Actor/Object/MapleStep.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class MapleBase;
struct S_0028F218;
struct S_C_006D15E8_414;
struct S_C_006D15E8_430;
struct S_C_006D15E8_434;
struct S_C_006D15E8_49C;
struct S_C_006D15E8_4A8;
class Shadow;

// 0x4 bytes, as far as is known
struct S_C_006D15E8_414
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006D15E8_49C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006D15E8_4A8
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_C_006D15E8_434
{
    u8 unk0[0x8];
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
};

// 0x20 bytes, as far as is known
struct S_C_006D15E8_430
{
    u8 unk0[0x8];
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
};

// 0x3ec bytes, as far as is known
struct S_0028F218
{
    u8 unk0[0x8];
    s32 unk8; // 8
    u8 unkC[0x8];
    s32 unk14; // 14
    u8 unk18[0x8];
    s32 unk20; // 20
    u8 unk24[0xa];
    u16 unk2E; // 2E
    u8 unk30[0x29c];
    S_0028F218* unk2CC; // 2CC
    u8 unk2D0[0x100];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0xc];
    s32 unk3E8; // 3E8
};

// The witch on her broom: after the bell she picks the player up, and at the chosen weather vane she sets them down.
// 0x4c8 bytes
class MapleBase : public Actor
{
public:
    enum State {
        cState_RecoveryFlyDown = 1,
        cState_RecoveryFlyUp = 2,
        cState_DeliveryFly = 3,
    };

    SEAD_RTTI_OVERRIDE(MapleBase, Actor);
    MapleBase(ActorParam* param); // 001D5B04
    ~MapleBase(); // 001D6288
    virtual void calc(); // 001D59E8 v1C
    bool isLineBlocked(f32 x, f32 y, f32 z); // 001D47B4
    void playAnim(MapleAnim anim, f32 speed); // 001D4854
    void createBroom(); // 001D4970
    void playBroomAnim(s32 anim, f32 speed); // 001D4AE8
    void updateModels(bool isBroomOnly); // 001D4BB8
    void executeRecoveryFlyDown(); // 001D55C4
    void enterRecoveryFlyDown(); // 001D586C
    void enterRecoveryFlyUp(); // 001D575C
    void executeRecoveryFlyUp(); // 001D51E8
    void enterDeliveryFly(); // 001D54BC
    void executeDeliveryFly(); // 001D4D78
    void playTalkAnim(); // 001D4AD8

    ActorModel* mModel; // 40C
    Animator* mAnimator; // 410
    StateMachine<MapleBase> mStateMachine; // 414
    MapleHeadJointCallback mHeadCallback; // 438
    MapleBroomJointCallback mBroomCallback; // 444
    Shadow* mShadow; // 458
    sead::Vector3f mBroomPosition; // 45C
    sead::Vector3f mTargetPosition; // 468
    sead::Vector3f mEntrancePosition; // 474
    f32 mModelOffsetY; // 480
    f32 mModelOffsetYGoal; // 484
    f32 mSpeed; // 488
    s32 unk48C; // 48C
    s32 mAngleX; // 490
    s32 mAngleXGoal; // 494
    s32 mMoveAngle; // 498
    Timer mTimer; // 49C
    Timer mWipeOutTimer; // 4A8
    u8 mKind; // 4B4
    u8 unk4B5[0x1];
    u16 mRiseFrames; // 4B6
    ActorModel* mBroomModel; // 4B8
    Animator* mBroomAnimator; // 4BC
    u8 unk4C0[0x1];
    MapleStep mStep; // 4C1
    bool mHasAskedWipeOut; // 4C2
    bool mNeedsWipeOut; // 4C3
    bool mIsTalkDone; // 4C4
    bool mIsBroomOnly; // 4C5
    bool mIsSideBlocked; // 4C6
    u8 unk4C7[0x1];
};

inline MapleBase::~MapleBase()
{

}

extern s32 sMapleTalkHeadAngle;
extern s32 sMapleRiseTiltMaxStep;
extern s32 sMapleSetDownTilt;
extern s32 sMapleTiltMinStep;
extern s32 sMapleTiltMaxStep;
extern sead::SafeString sObjMapleBroomAnimNames[2];
extern sead::Vector3f sMaplePickUpOffset;
extern sead::Vector3f sMapleDeliveryOffset;
