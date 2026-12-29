#include "Actor/Object/ObjDemonBaseParts.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Item/GetItem.hpp"
#include "Actor/Item/ItemStopVelocity.hpp"
#include "Actor/Item/PickupItemTypes.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/DemonAppearKind.hpp"
#include "Actor/Object/DemonKind.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/ObjDemonBase.hpp"
#include "Actor/Object/ObjDemonBaseStates.hpp"
#include "Actor/Object/ObjPendantDelegate.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerObjectPlace.hpp"
#include "Collision/FloorKind.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "System/ThreadLocalStorage.hpp"
#include "Types.hpp"

extern u8 sDemonGetItems[3];
extern s32 data_006A0F3C;
extern s32 data_006A0F40;

void ObjDemonBase::onPullEnd()
{
    s32 state;
    if (getFloorKind(&mPosition, true, NULL, false) == cFloorKind_Valley) {
        state = 5;
    } else {
        state = 1;
    }
    mStateMachine.change(state);
}

void ObjDemonBase::onEventCalc(Event* event)
{
    if (mIsGetDemoRequested && sPlayerMgr->startGetDemo((GetItem)sDemonGetItems[mKind], (ObjPendantDelegate*)&mGetDemoDelegate)) mIsGetDemoRequested = false;
}

void ObjDemonBase::enterWaterFloat()
{
    startWaterFloat();
    if (mSerial >= 0) return;
    startVanish(-1);
}

void ObjDemonBase::enterTreasureBox()
{
    startRise();
    mIsTakeBlocked = true;
    mCanTake = false;
    mCollisionKind = 2;
}

// With a negative room it is the one the player is in.
void ObjDemonBase::create(sead::Vector3f* position, s16 kind, s16 appearKind, s16 room)
{
    s32 param[178];
    f32 x;
    if ((u32)kind >= 3) return;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(sDemonActorIds[kind]);
    if (room >= 0) {
        ((ActorParam*)param)->mRoom = room;
    } else {
        ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    }
    ((ActorParam*)param)->mArgs[0] = appearKind;
    ((ActorParam*)param)->mArgs[1] = kind;
    ((ActorParam*)param)->mPosition.x = position->x;
    ((ActorParam*)param)->mPosition.y = position->y;
    ((ActorParam*)param)->mPosition.z = position->z;
    ((ActorParam*)param)->mAngleY = 0;
    if ((sMiniGameMgr->mFlags & 8) != 0) ((ActorParam*)param)->mAngleX = sObjDemonMiniGameAngleX;
    sActorMgr->requestSpawn(((ActorParam*)param));
}

bool ObjDemonBase::onPlayerTouch(s32 hitKind)
{
    bool v2;
    if (mAppearKind != cDemonAppearKind_TreasureBox && (u8)mStateMachine.mState != cState_GetDemo) {
        if (sEventMgr->isFlagOn(sDemonGetFlags[mKind])) {
            DemonKind kind = mKind;
            if (kind == cDemonKind_Purple) {
                bool v3 = sPlayerMgr->addLiverPurple();
                if (!v3) return v3;
            } else if (kind == cDemonKind_Blue) {
                bool v5 = sPlayerMgr->addLiverBlue();
                if (!v5) return v5;
            } else if (kind == cDemonKind_Yellow) {
                v2 = sPlayerMgr->addLiverYellow();
                if (!v2) return v2;
            }
            sSoundMgr->playSystemSE("SE_PL_LIVER_GET", NULL);
            if (mFlagNums[0] == 0) {
                ((ActorParam*)&mParamProfile)->markRemoved();
            } else {
                setFlag(0, true);
            }
            mIsDead = true;
            return true;
        }
        mIsGetDemoRequested = true;
    }
    v2 = false;
    return v2;
}

void ObjDemonBase::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    mPosition.setAdd(mPosition, mVelocity);
    mPosition.setAdd(mPosition, mGroundVelocity);
    updateItem();
    if (mAppearKind != cDemonAppearKind_TreasureBox) {
        updateModel(mAngle, &mPosition);
        return;
    }
    s32 v8 = mStartAngleX;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    if (v8 == 0) {
        makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    } else {
        makeMatrix(&model->mMatrix, mStartAngleX, mAngle, &mPosition);
    }
    mModel->updateMatrix();
}

void ObjDemonBase::onPullStart()
{
    mStateMachine.change(cState_Carry);
}

void ObjDemonBase::executeBlow()
{
    f32 x = mVelocity.y - 0.03f;
    mVelocity.y = x;
    if (x <= 0.0f) mStateMachine.change(cState_Fall);
    if (mTouchesGround) {
        mVelocity.y = 0.0f;
        mStateMachine.change(cState_Fall);
    }
}

void ObjDemonBase::executeFall()
{
    if (mPosition.y <= mStartPosition.y && getFloorKind(&mPosition, true, NULL, false) == cFloorKind_Valley) {
        mStateMachine.change(cState_Shrink);
        return;
    }
    if (!touchesWater()) {
        if (touchesLava()) {
            mCollisionKind = 2;
            mStateMachine.change(cState_Lava);
            return;
        }
        if (!isOnGround()) return;
        if ((u8)mStateMachine.mState == cState_Shrink) return;
    } else if (isInWater()) {
        mStateMachine.change(cState_WaterFloat);
        return;
    }
    mStateMachine.change(cState_Stop);
    return;
}

void ObjDemonBase::executeLava()
{

}

void ObjDemonBase::executeStop()
{
    sead::Vector3f* itemStopVelocity = getItemStopVelocity();
    f32 x = itemStopVelocity->x;
    f32 y = itemStopVelocity->y;
    mVelocity.z = itemStopVelocity->z;
    mVelocity.x = x;
    mVelocity.y = y;
    if (isOnGround() || mAppearKind == cDemonAppearKind_Placed) {
        if (touchesValley()) mStateMachine.change(cState_Shrink);
    } else {
        mStateMachine.change(cState_Fall);
    }
}

ObjDemonBase::ObjDemonBase(ActorParam* param)
    : PickupItem(param)
{
    mStateMachine.mOwner = NULL;
    mAppearKind = cDemonAppearKind_Placed;
    mKind = cDemonKind_Purple;
    s32 v = data_006A0F3C;
    mGetDemoDelegate.mFunction[1] = data_006A0F40;
    mGetDemoDelegate.mOwner = this;
    mGetDemoDelegate.mFunction[0] = v;
    mIsGetDemoRequested = false;
    mShadow = createShadow(0);
    mModel = createModel(1, 0, 0, true, 0, 0);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xA;
    mStateMachine.initialize(this, 10);
    mStateMachine.registerState(cState_Blow, "cState_Blow", &ObjDemonBase::enterBlow, &ObjDemonBase::executeBlow, NULL);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &ObjDemonBase::enterFall, &ObjDemonBase::executeFall, NULL);
    mStateMachine.registerState(cState_Stop, "cState_Stop", &ObjDemonBase::enterStop, &ObjDemonBase::executeStop, NULL);
    mStateMachine.registerState(cState_Carry, "cState_Carry", &ObjDemonBase::enterCarry, &ObjDemonBase::executeCarry, NULL);
    mStateMachine.registerState(cState_WaterFloat, "cState_WaterFloat", &ObjDemonBase::enterWaterFloat, &ObjDemonBase::executeWaterFloat, NULL);
    mStateMachine.registerState(cState_Shrink, "cState_Shrink", &ObjDemonBase::enterShrink, &ObjDemonBase::executeShrink, NULL);
    mStateMachine.registerState(cState_GetDemo, "cState_GetDemo", &ObjDemonBase::enterGetDemo, &ObjDemonBase::executeGetDemo, NULL);
    mStateMachine.registerState(cState_TreasureBox, "cState_TreasureBox", &ObjDemonBase::enterTreasureBox, &ObjDemonBase::executeTreasureBox, NULL);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &ObjDemonBase::enterErase, &ObjDemonBase::executeErase, NULL);
    mStateMachine.registerState(cState_Lava, "cState_Lava", &ObjDemonBase::enterLava, &ObjDemonBase::executeLava, NULL);
    if (!isFlagOn(0)) {
        if (mSerial < 0) {
            s32 appearKind = (u8)(u16)param->mArgs[0];
            mAppearKind = (DemonAppearKind)appearKind;
            if (appearKind == 1) {
                mStateMachine.change(cState_Blow);
                goto L172;
            }
            if (appearKind == 2) {
                mStateMachine.change(cState_TreasureBox);
                goto L172;
            }
        }
        mAppearKind = cDemonAppearKind_Placed;
        mStateMachine.change(cState_Stop);
    } else {
        mStateMachine.change(cState_Erase);
    }
L172:;
    if (mAppearKind == cDemonAppearKind_TreasureBox) {
        s32 angleX = mStartAngleX;
        ActorModel* model = mModel;
        model->mFlags |= 0x40000000;
        if (angleX == 0) {
            makeMatrixY(&model->mMatrix, mAngle, &mPosition);
        } else {
            makeMatrix(&model->mMatrix, mStartAngleX, mAngle, &mPosition);
        }
        mModel->updateMatrix();
    } else {
        updateModel(mAngle, &mPosition);
    }
}

bool PlayerMgr::addLiverBlue()
{
    return mPlayer->mItems.addLiverBlue();
}

bool PlayerMgr::addLiverPurple()
{
    return mPlayer->mItems.addLiverPurple();
}

bool PlayerMgr::addLiverYellow()
{
    return mPlayer->mItems.addLiverYellow();
}
