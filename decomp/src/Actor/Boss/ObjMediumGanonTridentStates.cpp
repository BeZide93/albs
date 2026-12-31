#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyParts.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void ObjMediumGanonTrident::exitHide(s32 next)
{
    mModel->setVisible(true);
}

void ObjMediumGanonTrident::executeFadeHide()
{
    f32 rate;
    u32 time = mStateTimer.mTime;
    u32 duration = mStateTimer.mDuration;
    if (time < duration) mStateTimer.mTime = (s32)time + 1;
    if ((s32)duration != 0) {
        u32 time2 = mStateTimer.mTime;
        if ((s32)time2 != 0) {
            rate = duration <= time2 ? 1.0f : (f32)(u32)time2 * mStateTimer.mRate;
            goto L13;
        }
    }
    rate = 0.0f;
L13:;
    s8 state = mStateMachine.mState;
    s32 v = state;
    s32 v2 = 0;
    if (v != v2) {
        v = state;
        v2 = 3;
    }
    f32 alpha = 1.0f - rate;
    if (v == v2) {
        mModel->mAlpha = alpha;
        mChecksContacts = alpha < 1.0f ? 0 : 1;
    }
}

void ObjMediumGanonTrident::enterHide()
{
    mModel->setVisible(false);
}

void ObjMediumGanonTrident::exitParent(s32 next)
{
    s32 ownerId;
    ownerId = mId;
    mCollider->setOwner(&ownerId);
    Actor* parent = sActorMgr->mTable.findById(mParentId);
    if (parent) ((EnemyParts*)((u8*)parent + 0x5A8))->removeModel(mModel);
}

void ObjMediumGanonTrident::enterParent()
{
    s32 ownerId;
    Actor* parent = sActorMgr->mTable.findById(mParentId);
    if (parent) {
        ownerId = parent->mId;
        mCollider->setOwner(&ownerId);
        ((EnemyBase*)parent)->addModel(mModel, 0xB, 0.0f);
    }
}
