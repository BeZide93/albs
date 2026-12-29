#include "Actor/Object/CarryObject.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorModelKind.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Gfx/DynamicMeshModel.hpp"
#include "Math/Vector.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void CarryObject::onRoomLeave(s32 kind, s32 roomParity)
{
    if (mIsCarried && getActorModelKind(getActorId()) == 0) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2 && sPlayerMgr2->isChangingRoomNextStage()) {
            onCarriedRoomLeave();
            return;
        }
    }
    ActorBase::onRoomLeave(kind, roomParity);
}

s32 CarryObject::startAction(ActionInfo* info)
{
    s32 playerId = sPlayerMgr->getPlayerId();
    s32 liftAction = onLift(playerId);
    if (liftAction != 0) liftAction = mLiftAction;
    return liftAction;
}

// The shadow goes over to the carrier's position while the object is up, and back after it was thrown.
bool CarryObject::preCalc()
{
    f32 x;
    s32 v2 = Actor::preCalc();
    if (v2 != 0) {
        f32 x5 = mIsCarried ? 1.0f : 0.0f;
        f32 carrierBlend = mCarrierBlend;
        f32 x6 = x5 - carrierBlend;
        if (x6 > 0.1f) {
            x5 = carrierBlend + 0.1f;
        } else if (x6 < -0.1f) {
            x5 = carrierBlend - 0.1f;
        }
        mCarrierBlend = x5;
        s32 carrierId = mCarrierId;
        if (carrierId == 0) {
            u8 state = mThrowGuide.mState;
            if (state == 1) {
                mThrowGuide.update();
                mShadowPosition = mThrowGuide.mPositionOnLine;
            } else {
                if (state == 2) mThrowGuide.update();
                mShadowPosition = mPosition;
            }
        } else {
            Actor* actor = sActorMgr->mTable.findById(carrierId);
            if (actor) {
                f32 x15 = mPosition.x;
                f32 carrierBlend2 = mCarrierBlend;
                f32 y = mPosition.y;
                f32 z = mPosition.z;
                f32 x16 = actor->mPosition.z - z;
                mShadowPosition.x = x15 + (actor->mPosition.x - x15) * carrierBlend2;
                mShadowPosition.y = y;
                mShadowPosition.z = z + x16 * carrierBlend2;
            }
        }
    }
    return v2;
}

void CarryObject::postCalc(s32 result)
{
    s32 v;
    ActorModel* model = mModel;
    if (model && mIsCarried) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if ((!sPlayerMgr2 || (!sPlayerMgr2->isPlayerState(0x7B) && !sPlayerMgr2->isPlayerState(0x7C) && !sPlayerMgr2->isPlayerState(0x7D))) && mIsVisible) {
            v = 1;
        } else {
            v = 0;
        }
        model->setVisible(v);
        if (sPlayerMgr2 && isPlayerId(&mCarrierId)) func_0036176C(sPlayerMgr2, (DynamicMeshModel*)model);
    }
    Actor::postCalc(result);
}

void CarryObject::vf68()
{
    ActorModel* model = mModel;
    if (!model) return;
    model->resetLightSet();
}

void func_001E48E4(CarryObject* a0)
{
    a0->mFlags |= 2;
}

// The room is left while the object is being carried; it isn't deleted with the others then.
void CarryObject::onCarriedRoomLeave()
{

}

bool CarryObject::onThrow(s32 throwerId, sead::Vector3f* velocity)
{
    bool isCarried = mIsCarried;
    if (isCarried) {
        f32 x = velocity->x;
        f32 y = velocity->y;
        mVelocity.z = velocity->z;
        mVelocity.x = x;
        mVelocity.y = y;
        s32 carrierId = mCarrierId;
        if (carrierId != 0) {
            Actor* actor = sActorMgr->mTable.findById(carrierId);
            if (actor) mThrowGuide.start(&actor->mPosition, actor->mAngle, mThrowFrames, mThrowStartRate, mThrowEndRate);
            mCarrierId = 0;
        }
        isCarried = true;
        mIsCarried = false;
    }
    return isCarried;
}

bool CarryObject::onLift(s32 carrierId)
{
    s32 v;
    if (mIsCarried) {
        v = 0;
    } else {
        mCarrierId = carrierId;
        mIsCarried = true;
        v = 1;
    }
    return v;
}

// With keepsVelocity the guide for throwing also changes the object's velocity.
CarryObject::CarryObject(ActorParam* param, bool keepsVelocity)
    : InteractActor(param), mThrowGuide(&mPosition, keepsVelocity ? &mVelocity : NULL)
{
    mModel = NULL;
    unk47C = 0;
    mLiftAction = 4;
    mShadowPosition = mPosition;
    mCarrierId = 0;
    mCarrierBlend = 0.0f;
    mThrowFrames = 0x12;
    mThrowStartRate = 1.0f;
    mThrowEndRate = 1.0f;
    mIsVisible = true;
    mIsCarried = false;
    mCanLift = true;
    mContactOptions |= 1;
    unk3CE = 1;
}

void PlayerObject::copyGroundTo(ActorModel* model)
{
    mModel->copyGroundTo(model);
}

void func_0036176C(PlayerMgr* a0, DynamicMeshModel* a1)
{
    a0->mPlayer->copyGroundTo(a1);
}

s32 CarryObject::func_00521054()
{
    return unk390;
}

s32 CarryObject::getAction(ActionInfo* info)
{
    if (mIsCarried || !mCanLift) return 0;
    info->mPosition = mPosition;
    return mLiftAction;
}

// How fast the carrier walks with it, 1 for no slower than without.
f32 CarryObject::getCarrySpeedRate()
{
    return 1.0f;
}

s32 CarryObject::vf6C()
{
    s32 v;
    if (getActorModelKind(getActorId()) == 0) {
        v = 1;
    } else {
        v = 0;
    }
    return v;
}
