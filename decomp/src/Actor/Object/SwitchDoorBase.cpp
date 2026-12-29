#include "Actor/Object/SwitchDoorBase.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/DoorBase.hpp"
#include "Actor/Object/MapFixed.hpp"
#include "Actor/Object/MassTileIce.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/TagDoorOpenCloseChecker.hpp"
#include "Collision/CollisionBody.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/WaitEvent.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

extern s32 data_006942F4;
extern s32 data_006942F8;

bool SwitchDoorBase::requestEvent(u16 frames)
{
    bool v = mOpenEvent->request(frames);
    if (v) v = true;
    return v;
}

void SwitchDoorBase::updateAnims()
{
    updateAnim();
    updateSubAnim();
}

s32 SwitchDoorBase::func_002E01C4()
{
    s32 b8;
    b8 = 0;
    sPlayerMgr->addCarryMove(&mPushVelocity, &b8);
    return 0;
}

s32 SwitchDoorBase::startAction(ActionInfo* info)
{
    return getAction(info);
}

// The body blocks the way until the door is opened.
void SwitchDoorBase::updateCollisionBody()
{
    mCollisionBody->mIsEnabled = mIsOpened ? 0 : 1;
}

SwitchDoorBase::SwitchDoorBase(ActorParam* param)
    : DoorBase(param)
{
    mHalfSizeY = getShapeHalfSize(0, 1);
    mPushShape = createShape(0);
    s32 v2 = data_006942F4;
    mPushDelegate.mAdjust = data_006942F8;
    mPushDelegate.mFunction = v2;
    mPushDelegate.mOwner = this;
    mPushVelocity = *&sead::Vector3f::zero;
    mIsFollower = false;
    mIsOpenRequested = false;
    s32 actorId = getActorId();
    if (actorId != cActorId_MojDoorSwitch) {
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_MojDoorSwitchGanon) {
            if (!isFlagOn(1)) goto L49;
            ((ActorParam*)&mParamProfile)->markRemoved();
            mIsDead = true;
            return;
        }
    }
    if (isFlagOn(1) && (u16)mArgs[2] == 0) {
        ((ActorParam*)&mParamProfile)->markRemoved();
        mIsDead = true;
        return;
    }
L49:;
    updateDirections();
    mPushVelocity = mForward;
    mPushVelocity.normalize();
    mPushVelocity.setMul(mPushVelocity, 0.15f);
    createInteractShape(0);
    registerInteractCollider();
    mModel = createModel(1, 0, 0, true, 0, 0);
    removeInteractCollider();
}

s32 SwitchDoorBase::getAction(ActionInfo* info)
{
    return 0;
}
