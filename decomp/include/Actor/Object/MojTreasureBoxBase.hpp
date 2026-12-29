#pragma once

#include "Actor/InteractActorTypes.hpp"
#include "Actor/Object/MojTreasureBoxDelegate.hpp"
#include "Actor/Object/MojTreasureBoxSandDiver.hpp"
#include "Actor/Object/TreasureBoxState.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorModel;
class ActorParam;
class Animator;
class CameraEvent;
class CollisionBody;
class ContactInfo;
class Event;
class Shadow;

// A treasure box. unk475, mIsTalkRequested and unk477 are its own members in the padding of InteractActor: whether it is open, whether it belongs to the treasure mini-game, and how far the event of its fall is (0 to 3).
// 0x53c bytes
class MojTreasureBoxBase : public InteractActor
{
public:
    SEAD_RTTI_OVERRIDE(MojTreasureBoxBase, InteractActor);
    MojTreasureBoxBase(ActorParam* param, const char* animName); // 0032740C
    ~MojTreasureBoxBase(); // 00327950
    virtual bool preCalc(); // 003264D0 v18
    virtual void calc(); // 003273F8 v1C
    virtual void postCalc(s32 result); // 00326B48 v20
    virtual void onEventCalc(Event* event); // 003271A4 v28
    virtual bool isInRange(); // 00327280 v34
    virtual s32 getAction(ActionInfo* info); // 0054EB88 v4C
    virtual s32 startAction(ActionInfo* info); // 00326324 v50
    void changeState(TreasureBoxState state); // 0032651C
    void executeFall(); // 003267DC
    void executeLand(); // 003268D0
    void findBaseActor(); // 003269DC
    void updateModel(); // 00326DAC
    void executeMiniGame(); // 00326EC8
    bool onBodyContact(ContactInfo* contact); // 003272D4

    u8 mLandTimer; // 478
    bool mHasLight; // 479
    bool mIsAlwaysInRange; // 47A
    u8 unk47B[0x5];
    sead::Vector3f mBaseOffset; // 480
    TreasureBoxState mState; // 48C
    u8 unk48D[0x3];
    ActorModel* mModel; // 490
    Animator* mAnimator; // 494
    f32 mHalfHeight; // 498
    CollisionBody* mCollisionBody; // 49C
    CameraEvent* mCameraEvent; // 4A0
    s32 mBaseActorId; // 4A4
    MojTreasureBoxDelegate mBodyDelegate; // 4A8
    MojTreasureBoxSandDiver mSandDiver; // 4B8
    u8 unk530[0x4];
    u16 mCameraEndFrames; // 534
    u8 unk536[0x2];
    Shadow* mShadow; // 538
};

inline MojTreasureBoxBase::~MojTreasureBoxBase()
{

}

extern sead::Vector3f sMojTreasureBoxLightOffset;
