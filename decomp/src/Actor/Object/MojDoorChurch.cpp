#include "Actor/Object/MojDoorChurch.hpp"

#include "Actor/AnimatorNames.hpp"
#include "Actor/Object/DoorBase.hpp"
#include "Actor/Object/LockedDoorBase.hpp"
#include "Actor/Object/MapFixed.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassTileIce.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/MessageEvent.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "Types.hpp"

void DoorBase::setAnimFrame(f32 frame)
{
    Animator* animator = mAnimator;
    if (animator) {
        AnimTrack* tracks = animator->mTracks;
        if (tracks->mFrame != frame) {
            tracks->mFrame = frame;
            tracks->mIsFrameSet = true;
        }
    }
}

MojDoorChurch::MojDoorChurch(ActorParam* param)
    : LockedDoorBase(param)
{
    updateModelMatrix();
    initShape(0);
    createCollisionBody(0.4f, 0.0f, 0.0f);
    mCollisionBody->mShape->mAttribute = 0xE4;
    mCollisionBody->mRoom = (u16)mRoom;
    MessageEvent* messageEvent_ = new MessageEvent("\213\263\211\357\202\314\224\340\203\201\203\142\203\132\201\133\203\127" /* 教会の扉メッセージ */, 0, 0, true);
    mMessageLabel.mStringTop = "DoorChurch_LockKey_00";
    mMessageEvent = messageEvent_;
    initAnimator(2);
    for (s32 i = 0; i < 2; i++) {
        setAnimResource(i, sMojDoorChurchAnimNames[i]);
    }
    startAnimator();
    if ((u16)mArgs[0] == 1) {
        if (!isFlagOn(0)) goto L48;
    } else if (isFlagOn(0)) {
        goto L48;
    }
    playAnim(0);
    setAnimFrame(0.0f);
    setAnimSpeed(0.0f);
    mStateMachine.change(cState_CloseStay);
    return;
L48:;
    playAnim(1);
    setAnimFrame(0.0f);
    setAnimSpeed(0.0f);
    mCollisionBody->mIsEnabled = false;
    removeInteractCollider();
    mStateMachine.change(cState_OpenStay);
}

MojDoorChurch::~MojDoorChurch()
{

}
