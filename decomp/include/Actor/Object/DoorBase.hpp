#pragma once

#include "Actor/InteractActorTypes.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class CollisionShape;
class WaitEvent;

// Base of the doors: model with two animators, a body that blocks the way, an event for opening.
// 0x498 bytes
class DoorBase : public InteractActor
{
public:
    SEAD_RTTI_OVERRIDE(DoorBase, InteractActor);
    DoorBase(ActorParam* param); // 001E4414
    ~DoorBase(); // 001E449C
    virtual bool isInRange(); // 00324A18 v34
    virtual s32 getAction(ActionInfo* info); // 0052F68C v4C
    virtual s32 startAction(ActionInfo* info); // 001E3E88 v50
    void setSubAnimResource(s32 index, const sead::SafeString& name); // 001695F8
    void setAnimResource(s32 index, const sead::SafeString& name); // 00169678
    void createCollisionBody(f32 back, f32 side, f32 up); // 001E3EB0
    void updateModelMatrix(); // 001E3FD8
    void initShape(s32 index); // 001E4018
    void playAnim(s32 anim); // 001E4090
    void initSubAnimator(u16 num); // 001E40DC
    void initAnimator(u16 num); // 001E40F4
    void updateSubAnim(); // 001E4124
    void updateAnim(); // 001E4158
    void startSubAnimator(); // 001E4318
    void startAnimator(); // 001E4378
    void setAnimSpeed(f32 speed); // 001E43F8
    void requestEventEnd(); // 002FCC2C
    bool isAnimEnd(); // 0052F7F4
    f32 getAnimEndFrame(); // 0052F864
    void open(); // 003057B4
    void close(); // 0030598C
    void playSubAnim(s32 index); // 001E405C
    void setSubAnimSpeed(f32 speed); // 001E43DC
    void setAnimFrame(f32 frame); // 001E4190
    void setStillPose(bool isOpen); // 00332434

    s32 mAngleX; // 478
    ActorModel* mModel; // 47C
    CollisionShape* mShape; // 480
    CollisionBody* mCollisionBody; // 484
    WaitEvent* mOpenEvent; // 488
    Animator* mAnimator; // 48C
    Animator* mSubAnimator; // 490
    bool mIsOpened; // 494
    bool mHasClosed; // 495
    bool mHasOpened; // 496
    u8 unk497; // 497
};

inline DoorBase::~DoorBase()
{

}
