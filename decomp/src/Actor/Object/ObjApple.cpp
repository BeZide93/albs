#include "Actor/Object/ObjApple.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorCallbacks4.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Item/ItemStopVelocity.hpp"
#include "Actor/Item/PickupItemTypes.hpp"
#include "Actor/Object/MassTree.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Actor/Object/ObjStopGoroNeedle.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/FloorKind.hpp"
#include "Field/Course.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

bool PlayerMgr::eatApple(s32 life, bool isRed)
{
    return mPlayer->eatApple(life, isRed, true);
}

void ObjApple::updateModel(sead::Matrix34f* rotation, sead::Vector3f* position)
{
    sead::Vector3f modelPosition;
    f32 goalOffset;
    if (touchesWater()) {
        goalOffset = -0.25f;
    } else {
        goalOffset = 0.0f;
    }
    f32 modelOffsetY = mModelOffsetY;
    f32 x2 = modelOffsetY + (goalOffset - modelOffsetY) * 0.1f;
    mModelOffsetY = x2;
    f32 x3 = position->y + x2;
    f32 z = position->z;
    modelPosition.x = position->x;
    modelPosition.y = x3;
    modelPosition.z = z;
    ActorModel* model = mModel;
    if (model) {
        model->mFlags |= 0x40000000;
        copyMatrix(&model->mMatrix, rotation);
        model->mFlags |= 0x40000000;
        model->mMatrix.m[0][3] = modelPosition.x;
        model->mMatrix.m[1][3] = modelPosition.y;
        model->mMatrix.m[2][3] = modelPosition.z;
        model->mFlags |= 0x40000000;
        model->mScale = mScale;
        model->updateMatrix();
    }
    Shadow* shadow = mShadow;
    if (shadow) shadow->setPosition(&modelPosition);
}

ActorModel* MassTree::getModel()
{
    return mIsAppleTree ? mTrees->mModel : NULL;
}

void ObjApple::onPullEnd()
{
    s32 v;
    if (getFloorKind(&mPosition, true, NULL, false) == cFloorKind_Valley) {
        v = 7;
    } else {
        v = 0;
    }
    mStateMachine.change(v);
}

void ObjApple::executeShrink()
{
    if (mFallMotion.updateFall()) mIsDead = true;
}

void ObjApple::enterFall()
{
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mVelocity.y = -0.02f;
    mCollisionKind = 0;
}

void ObjApple::enterStop()
{
    f32 x;
    f32 y;
    if ((u16)mCollisionKind == 2) {
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        return;
    }
    sead::Vector3f* itemStopVelocity = getItemStopVelocity();
    x = itemStopVelocity->x;
    y = itemStopVelocity->y;
    mVelocity.z = itemStopVelocity->z;
    mVelocity.x = x;
    mVelocity.y = y;
}

void ObjApple::enterCarry()
{

}

void ObjApple::enterFruit()
{
    f32 x;
    mCollisionKind = 2;
    mIsTakeBlocked = true;
    mCanTake = false;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mShadow->setVisible(false);
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2) {
        Course course = sStageMgr2->mLocation.mCourse;
        if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) {
            ActorModel* model = mModel;
            if (model) model->setPriority(0x24);
        }
    }
}

void ObjApple::executeDropByArea()
{
    f32 y;
    f32 x = mVelocity.y - 0.02f;
    mVelocity.y = x;
    if (x < 0.0f) {
        mIsTakeBlocked = false;
        mCanTake = true;
        mCollisionKind = 0;
    }
    u32 duration = mMoveTimer.mDuration;
    u32 time = mMoveTimer.mTime;
    if (time < duration) mMoveTimer.mTime = (s32)time + 1;
    if (mBounceNum == 0) {
        f32 x2 = mGoalVelocity.x;
        s32 v = duration - mMoveTimer.mTime;
        s32 v2 = v;
        s32 v3 = v;
        if (v2 <= 1) v = 1;
        s32 v4 = v;
        if (v2 <= 1) v3 = 1;
        f32 x3 = mVelocity.x;
        mVelocity.x = x3 + (x2 - x3) * (1.0f / (f32)v4);
        f32 z = mVelocity.z;
        mVelocity.z = z + (mGoalVelocity.z - z) * (1.0f / (f32)v3);
    }
    y = mVelocity.y;
    f32 x4 = mPosition.y;
    f32 x5 = mStartPosition.y;
    mVelocity.y = y > -0.3f ? y : -0.3f;
    if (x4 <= x5 && getFloorKind(&mPosition, true, NULL, false) == cFloorKind_Valley) {
        mStateMachine.change(cState_Shrink);
        return;
    }
    bool v7 = isOnGround();
    if (v7) {
        f32 y2 = mVelocity.y;
        if (0.0f > y2) {
            if (mPosition.y - mDropPosition.y < 0.5f) {
                mVelocity.y = -y2;
                mVelocity.setMul(mVelocity, 0.8f);
                mBounceNum++;
            }
            if (mBounceNum >= 2) {
                startVanish(-1);
                mStateMachine.change(cState_Stop);
            }
        }
    }
}

void ObjApple::enterShrink()
{
    mShadow->setVisible(false);
    mFallMotion.startFall();
}

void ObjApple::executeWaterFloat()
{

}

bool ObjApple::onShadowLinkTouch(EnemyShadowLink* shadowLink)
{
    s32 v2;
    s32 actorId = getActorId();
    s32 v = actorId == cActorId_ObjAppleGreen ? 0xC : 4;
    if (!shadowLink) {
        v2 = 0;
    } else {
        shadowLink->addLife((u8)v);
        sSoundMgr->playShadowLinkSE("SE_PL_HEART_GET", NULL);
        v2 = 1;
        mIsDead = v2;
    }
    return v2;
}

bool ObjApple::onPlayerTouch(s32 hitKind)
{
    s32 actorId = getActorId();
    s32 lifeNum = actorId == cActorId_ObjAppleGreen ? 0xC : 4;
    s32 actorId2 = getActorId();
    bool isEaten = sPlayerMgr->eatApple(lifeNum, actorId2 == cActorId_ObjAppleRed ? 1 : 0);
    if (isEaten) {
        sSoundMgr->playSystemSE("SE_PL_HEART_GET", NULL);
        isEaten = true;
        mIsDead = isEaten;
    }
    return isEaten;
}

void ObjApple::calc()
{
    sead::Matrix34f matrix;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    mPosition.setAdd(mPosition, mVelocity);
    updateItem();
    makeRotation(&matrix, &mRotation);
    updateModel(&matrix, &mPosition);
}

void ObjApple::onPullStart()
{
    mStateMachine.change(cState_Carry);
}

void ObjApple::executeFall()
{
    if (mPosition.y <= mStartPosition.y && getFloorKind(&mPosition, true, NULL, false) == cFloorKind_Valley) {
        mStateMachine.change(cState_Shrink);
        return;
    }
    if (touchesWater()) {
        if (!isInWater()) {
            startVanish(-1);
            mStateMachine.change(cState_Stop);
            return;
        }
        mStateMachine.change(cState_WaterFloat);
    }
}

void ObjApple::executeStop()
{
    if ((u16)mCollisionKind == 2) return;
    sead::Vector3f* itemStopVelocity = getItemStopVelocity();
    f32 x = itemStopVelocity->x;
    f32 y = itemStopVelocity->y;
    mVelocity.z = itemStopVelocity->z;
    mVelocity.x = x;
    mVelocity.y = y;
}

ObjApple::ObjApple(ActorParam* param)
    : PickupItem(param),
      mDropPosition(sead::Vector3f::zero),
      mDropGoal(sead::Vector3f::zero),
      mGoalVelocity(sead::Vector3f::zero),
      mBounceNum(0)
{
    mShadow = createShadow(0);
    mModel = createModel(1, 0, 0, true, 0, 0);
    if (getActorId() == cActorId_ObjAppleGreen) {
        setItemNum(10);
    } else {
        setItemNum(9);
    }

    mStateMachine.initialize(this, 8);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 8;
    mStateMachine.registerState(cState_Fall, "cState_Fall", &ObjApple::enterFall, &ObjApple::executeFall, NULL);
    mStateMachine.registerState(cState_Fruit, "cState_Fruit", &ObjApple::enterFruit, &ObjApple::executeFruit, NULL);
    mStateMachine.registerState(cState_Stop, "cState_Stop", &ObjApple::enterStop, &ObjApple::executeStop, NULL);
    mStateMachine.registerState(cState_DropAroundTree, "cState_DropAroundTree", &ObjApple::enterDropAroundTree, &ObjApple::executeDropAroundTree, NULL);
    mStateMachine.registerState(cState_DropByArea, "cState_DropByArea", &ObjApple::enterDropByArea, &ObjApple::executeDropByArea, NULL);
    mStateMachine.registerState(cState_Carry, "cState_Carry", &ObjApple::enterCarry, &ObjApple::executeCarry, NULL);
    mStateMachine.registerState(cState_WaterFloat, "cState_WaterFloat", &ObjApple::enterWaterFloat, &ObjApple::executeWaterFloat, NULL);
    mStateMachine.registerState(cState_Shrink, "cState_Shrink", &ObjApple::enterShrink, &ObjApple::executeShrink, NULL);

    if ((u16)mArgs[0] != 0) {
        mRotation = sIdentityQuat;
    } else {
        Actor* parent = sActorMgr->mTable.findById(mParentId);
        s32 branch = mArgs[2];
        if (parent != NULL && parent->getActorId() == cActorId_MassTreeApple) {
            const ActorModel* treeModel = ((MassTree*)parent)->getModel();
            if (treeModel != NULL) {
                sead::Matrix34f* branchMatrix = &treeModel->mSkeletonState->mMatrices[branch];
                mModel->mTiltBackRate = 0.0f;
                makeQuat(&mRotation, branchMatrix);
                mHangRate = 1.0f;
            }
        } else {
            mRotation = sIdentityQuat;
            mHangRate = 0.0f;
        }
    }
    mStateMachine.change(cState_Fruit);
    sead::Matrix34f rotation;
    makeRotation(&rotation, &mRotation);
    updateModel(&rotation, &mPosition);
}

ObjApple::~ObjApple()
{

}
