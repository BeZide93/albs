#include "Actor/Object/MojWaterMoveStatue.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Object/MapFixed.hpp"
#include "Actor/Object/MassTileIce.hpp"
#include "Actor/Object/MojWaterFlow.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/PushPullActor.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Camera/CameraLimitRail.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SegmentDistance.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersCameraShake.hpp"
#include "Types.hpp"

extern u8 data_0069DEC4[];

bool PushPullActor::updatePushByWalking()
{
    if (mCanPushByWalking) {
        if (mIsPlayerWalkingInto) {
            s32 id = mId;
            if (id != sPlayerMgr->getHeldActorId()) {
                s32 v = mWaitFrames - 1;
                mWaitFrames = v;
                if (v >= 0) return false;
                mWaitFrames = 0;
                return true;
            }
        }
        mWaitFrames = 0x1E;
        return false;
    }
    return false;
}

void MojWaterMoveStatue::enterWait()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mContactOptions |= 1;
}

void MojWaterMoveStatue::enterWater()
{
    mTimer.mDuration = 0x77;
    mTimer.mRate = 0.008403362f;
    mTimer.mTime = 0;
}

void MojWaterMoveStatue::enterAppear()
{
    playSE(sead::SafeString("SE_WaterMoveStatue_REBONE"), NULL);
}

void MojWaterMoveStatue::enterRevert()
{
    turnBack();
    setMoveVelocity(mMoveDirection, mMoveSpeed);
}

void MojWaterMoveStatue::enterValley()
{
    mTimer.mDuration = 0x77;
    mTimer.mRate = 0.008403362f;
    mTimer.mTime = 0;
    playSE(sead::SafeString("SE_OBJ_FALL"), NULL);
}

void MojWaterMoveStatue::executePushPullMove()
{
    f32 x;
    if (mFlowVelocity.x == 0.0f && mFlowVelocity.z == 0.0f && !isAtTarget()) {
        if (isMoveBlocked()) mStateMachine.change(cState_Revert);
    } else {
        mStateMachine.change(cState_Wait);
    }
}

bool MojWaterMoveStatue::onHit(ContactInfo* contact)
{
    sead::Vector3f flowEnd;
    sead::Vector3f offset2;
    f32 lineRate;
    sead::Vector3f flowStart;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f flowVelocity;
    Segment3f flowLine;
    sead::Vector3f nearestPoint;
    sead::Vector3f offset;
    f32 y;
    f32 z;
    f32 x;
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr) {
        if (mHitCooldown <= 0 && otherAttr->mHitKind == cHitKind_Sword) {
            mHitCooldown = 0x1E;
            playSE(sead::SafeString("SE_OBJ_REFLECT_SWORD_WOOD"), NULL);
        } else {
            s32 actorId = getActorId();
            if (actorId != cActorId_MojWaterMoveStatue || contact->mOtherAttr->mLayer != 1) return false;
            Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
            if (!actor) return false;
            MojWaterFlow* mojWaterFlow = sead::DynamicCast<MojWaterFlow>(actor);
            if (!mojWaterFlow || (u8)mStateMachine.mState != cState_Wait) return false;
            flowVelocity = contact->mOtherAttr->mAttackDirection;
            flowVelocity.normalize();
            flowVelocity.setMul(flowVelocity, 0.1f);
            CollisionShape* shape = mojWaterFlow->mShape;
            flowEnd.x = 0.0f;
            flowEnd.y = 0.0f;
            flowEnd.z = 0.0f;
            flowEnd.y = 0.0f + field<f32>(shape, 0x5C) * 0.5f;
            flowEnd.z = 0.0f + field<f32>(shape, 0x60) * 0.5f;
            transformVector(&flowEnd, (sead::Matrix33f*)((u8*)shape + 0x64), &flowEnd);
            flowEnd.setAdd(flowEnd, shape->mPosition);
            flowStart.x = 0.0f;
            flowStart.y = 0.0f;
            flowStart.z = 0.0f;
            flowStart.y = 0.0f + field<f32>(shape, 0x5C) * 0.5f;
            flowStart.z = 0.0f - field<f32>(shape, 0x60) * 0.5f;
            transformVector(&flowStart, (sead::Matrix33f*)((u8*)shape + 0x64), &flowStart);
            flowStart.setAdd(flowStart, shape->mPosition);
            lineRate = 0.0f;
            flowLine.mStart = flowStart;
            flowLine.mEnd = flowEnd;
            calcSegmentDistanceSq(&mPosition, &flowLine, &lineRate);
            f32 rate = lineRate;
            if (0.0f <= rate && rate <= 1.0f) {
                f32 x32 = flowStart.x;
                nearestPoint.x = x32 + (flowEnd.x - x32) * rate;
                y = flowStart.y;
                nearestPoint.y = y + (flowEnd.y - y) * rate;
                z = flowStart.z;
                nearestPoint.z = z + (flowEnd.z - z) * rate;
                offset.setSub(nearestPoint, mPosition);
                vector2 = offset;
                offset2.setDiv(vector2, 32.0f);
                vector = offset2;
                flowVelocity.setAdd(flowVelocity, vector);
            }
            mFlowVelocity = flowVelocity;
        }
        return true;
    }
    return false;
}

void MojWaterMoveStatue::enterPushPullMove()
{
    setMoveVelocity(mMoveDirection, mMoveSpeed);
    playSE(sead::SafeString("SE_WaterMoveStatue_MOVE"), NULL);
}

void MojWaterMoveStatue::calc()
{
    sead::Vector3f correction;
    f32 x;
    f32 fallSpeed;
    f32 y;
    mReleasesPlayer = false;
    s32 hitCooldown = mHitCooldown - 1;
    if (hitCooldown < 0) hitCooldown = 0;
    mHitCooldown = hitCooldown;
    checkHitInRoom(mBodyShape, (ContactDelegate*)&mHitDelegate, 0x202, NULL, NULL);
    mStateMachine.execute();
    if (isOnGround()) {
        s8 state = mStateMachine.mState;
        if (state != 3 && state != 4) {
            mVelocity.y = -0.00001f;
            goto L45;
        }
    }
    fallSpeed = mVelocity.y - 0.1f;
    if (fallSpeed < -0.5f) fallSpeed = -0.5f;
    mVelocity.y = fallSpeed;
L45:;
    updateMove();
    f32 x15 = sead::Vector3f::zero.x;
    y = sead::Vector3f::zero.y;
    correction.z = sead::Vector3f::zero.z;
    correction.x = x15;
    correction.y = y;
    if (moveAndCollide(&correction, &mSweepOffset, 0xDDF, mSweepRadius) != 0) {
        s8 state2 = mStateMachine.mState;
        if (state2 != 3 && state2 != 4) {
            f32 correctionY = correction.y;
            if (correctionY > 0.0f) mPosition.y += correctionY;
        }
    }
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeRotation(&model->mMatrix, 0, mAngle, 0);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mMatrix.m[0][3] = mPosition.x;
    model2->mMatrix.m[1][3] = mPosition.y;
    model2->mMatrix.m[2][3] = mPosition.z;
    mModel->updateMatrix();
    mShadow->setPosition(&mPosition);
}

void MojWaterMoveStatue::executeWait()
{
    f32 x = mFlowVelocity.x;
    f32 z = mFlowVelocity.z;
    if (x == 0.0f && z == 0.0f) {
        mVelocity.x = 0.0f;
        mVelocity.z = 0.0f;
        if ((isHeldByPlayer() && PushPullActor::isPlayerPushingOrPulling()) || updatePushByWalking()) {
            setTargetFromPlayer();
            if (canMoveTo(&mTargetPosition)) {
                mStateMachine.change(cState_PushPullMove);
                return;
            }
        }
    } else {
        mReleasesPlayer = true;
        mMovesFreely = true;
        mVelocity.x = x;
        mVelocity.z = z;
        mFlowVelocity.x = 0.0f;
        mFlowVelocity.y = 0.0f;
        mFlowVelocity.z = 0.0f;
    }
    if (isOnGround() && touchesValley()) mStateMachine.change(cState_Valley);
}

MojWaterMoveStatue::MojWaterMoveStatue(ActorParam* param)
    : PushPullActor(param), mShadow(createShadow(0))
{
    f32 x;
    mModel = NULL;
    mStateMachine.mOwner = NULL;
    mHitCooldown = 0;
    mFlowVelocity.x = 0.0f;
    mFlowVelocity.y = 0.0f;
    mFlowVelocity.z = 0.0f;
    mTimer.mDuration = 0xFFFF;
    mTimer.mRate = 0.000015259022f;
    mTimer.mTime = 0;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_0069DEC4);
    mHitDelegate.mOwner = this;
    mContactOptions |= 1;
    mModel = createModel(1, 0, 0, true, 0, 0);
    createShapes(0);
    createCollisionBody();
    mCollisionBody->mShape->mAttribute = 0x64;
    mMoveSpeed = 0.04f;
    mMinFacingDot = 0.7f;
    mMaxAxisAngle = sMojWaterMoveStatueMaxAxisAngle;
    mHeightTolerance = 1.0f;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojWaterMoveStatue::enterWait, &MojWaterMoveStatue::executeWait, NULL);
    mStateMachine.registerState(cState_PushPullMove, "cState_PushPullMove", &MojWaterMoveStatue::enterPushPullMove, &MojWaterMoveStatue::executePushPullMove, NULL);
    mStateMachine.registerState(cState_Revert, "cState_Revert", &MojWaterMoveStatue::enterRevert, &MojWaterMoveStatue::executeRevert, NULL);
    mStateMachine.registerState(cState_Water, "cState_Water", &MojWaterMoveStatue::enterWater, &MojWaterMoveStatue::executeWater, NULL);
    mStateMachine.registerState(cState_Valley, "cState_Valley", &MojWaterMoveStatue::enterValley, &MojWaterMoveStatue::executeValley, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &MojWaterMoveStatue::enterAppear, &MojWaterMoveStatue::executeAppear, NULL);
    mStateMachine.change(cState_Wait);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeRotation(&model->mMatrix, 0, mAngle, 0);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mMatrix.m[0][3] = mPosition.x;
    model2->mMatrix.m[1][3] = mPosition.y;
    model2->mMatrix.m[2][3] = mPosition.z;
    mModel->updateMatrix();
    if (mFlagNums[0] != 0 && (((u16)param->mArgs[1] == 0 && isFlagOn(0)) || ((u16)param->mArgs[1] != 0 && !isFlagOn(0)))) mIsDead = true;
    mShadow->setPosition(&mPosition);
}

MojWaterMoveStatue::~MojWaterMoveStatue()
{

}

bool isHigher(f32 height, f32 otherHeight, f32 tolerance)
{
    return otherHeight + tolerance < height ? 1 : 0;
}

bool MojWaterMoveStatue::isPushHeightWrong(f32 groundHeight, f32 height, f32 tolerance)
{
    return isHigher(groundHeight, height, tolerance);
}

bool MojWaterMoveStatue::isAtTarget()
{
    f32 velocityX = mVelocity.x;
    if (!(velocityX > 0.0f)) {
        if (velocityX < 0.0f) {
            sead::Vector3f* movePosition = getMovePosition();
            if (movePosition->x > mTargetPosition.x) return false;
        }
    } else {
        sead::Vector3f* movePosition7 = getMovePosition();
        if (movePosition7->x < mTargetPosition.x) return false;
    }
    f32 velocityZ = mVelocity.z;
    if (!(velocityZ > 0.0f)) {
        if (velocityZ < 0.0f) {
            sead::Vector3f* movePosition13 = getMovePosition();
            if (movePosition13->z > mTargetPosition.z) return false;
        }
    } else {
        sead::Vector3f* movePosition19 = getMovePosition();
        if (movePosition19->z < mTargetPosition.z) return false;
    }
    return true;
}
