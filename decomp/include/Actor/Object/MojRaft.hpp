#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojRaftDelegate.hpp"
#include "Actor/Object/MojRaftTouchDelegate.hpp"
#include "Actor/Object/RaftReturnStep.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class ContactInfo;

// The raft that the hookshot pulls over the water; the large one returns to a shore by itself when it is left behind.
// 0x450 bytes
class MojRaft : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(MojRaft, Actor);
    MojRaft(ActorParam* param); // 004BC368
    ~MojRaft(); // 004BC4D0
    virtual void calc(); // 004BC158 v1C
    virtual void postCalc(s32 result); // 004BB688 v20
    virtual void onRoomLeave(s32 kind, s32 roomParity); // 004ECDE4 v24
    bool onMoveContact(ContactInfo* contact); // 004BB0C0
    void updateEffects(); // 004BB144
    void updateAnim(); // 004BB59C
    void updatePull(); // 004BB708
    void updateReturn(); // 004BB8E4
    void placeOnWater(); // 004BBA60
    F3 getReturnPosition(); // 004BBB88
    void createBody(ActorParam* param); // 004BBC2C
    void onTouch(s32* actorId, bool isTouching); // 004BC12C
    void createAnimator(); // 004BC28C

    xlink::HandleELink mWaitEffect; // 40C
    xlink::HandleELink mMoveEffect; // 414
    MojRaftDelegate mMoveDelegate; // 41C
    MojRaftTouchDelegate mTouchDelegate; // 42C
    ActorModel* mModel; // 43C
    Animator* mAnimator; // 440
    CollisionBody* mBody; // 444
    RaftReturnStep mReturnStep; // 448
    u8 mReturnFrames; // 449
    bool mIsPlayerOn; // 44A
    bool mWasPlayerOn; // 44B
    bool mIsPulled; // 44C
    bool mIsSinkAnimPlaying; // 44D
    bool mIsMoveEffectOn; // 44E
    bool mIsReturnWanted; // 44F
};

extern s32 cActorId_MojLargeRaft;
extern u8 data_006F6FE8[];
extern sead::SafeString sMojRaftAnimNames[2];
