#include "Actor/Object/MojSwitchWater.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/CourseWork.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Item/PickupItem.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/PullSwitchBase.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/WaterSurface.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/WaitEvent.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void PullSwitchBase::setPullSpeed(f32 speed)
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = speed;
}

void PullSwitchBase::moveForward()
{
    if (!mIsFixed) {
        mPrevHandlePosition = mHandlePosition;
        f32 endX = mEndPosition.x;
        f32 endZ = mEndPosition.z;
        f32 diffX = mHandlePosition.x - endX;
        f32 speedZ = mVelocity.z;
        f32 diffZ = mHandlePosition.z - endZ;
        f32 speedX = mVelocity.x;
        if (diffX * diffX + diffZ * diffZ < speedX * speedX + speedZ * speedZ) {
            mHandlePosition.x = endX;
            mHandlePosition.z = endZ;
        } else {
            mHandlePosition.setAdd(mHandlePosition, mVelocity);
        }
        f32 minZ = mHandleStartPosition.z;
        f32 newZ = mHandlePosition.z;
        f32 maxZ = mEndPosition.z;
        if (newZ < minZ) {
            newZ = minZ;
        } else if (newZ > maxZ) {
            newZ = maxZ;
        }
        mHandlePosition.z = newZ;
        f32 newPrevZ = mPrevHandlePosition.z;
        if (newPrevZ < minZ) {
            newPrevZ = minZ;
        } else if (newPrevZ > maxZ) {
            newPrevZ = maxZ;
        }
        mPrevHandlePosition.z = newPrevZ;
        CollisionShape* interactShape = mInteractShape;
        interactShape->mPosition = mHandlePosition;
    }
}

void PullSwitchBase::setHandleZ(f32 z)
{
    mPrevHandlePosition.z = mHandlePosition.z;
    mHandlePosition.z = z;
    CollisionShape* interactShape = mInteractShape;
    interactShape->mPosition = mHandlePosition;
}

void MojSwitchWater::updateWaterLevel()
{
    AnimTrack* tracks;
    AnimTrack* tracks2;
    if (mLinkCount != 0) {
        ActorBase* linkedActor = sActorMgr->mTable.findByPlacementId(mLinks[0], 0);
        WaterSurface* waterSurface = sead::DynamicCast<WaterSurface>(linkedActor);
        if (waterSurface) {
            s32 surfaceLevel = field<s16>(waterSurface, 0x490);
            mWaterLevel = surfaceLevel;
            if (surfaceLevel < 0) {
                surfaceLevel = 0;
            } else if (surfaceLevel > 2) {
                surfaceLevel = 2;
            }
            mWaterLevel = surfaceLevel;
        }
    }
    f32 newFrame = 15.0f;
    s32 waterLevel = mWaterLevel;
    s32 levelDiff = waterLevel - mShownWaterLevel;
    if (levelDiff == 1) {
        u32 time = mLevelTimer.mTime;
        u32 duration = mLevelTimer.mDuration;
        if (time < duration) {
            time = (s32)time + 1;
            mLevelTimer.mTime = time;
        }
        if (time >= duration) {
            mLevelTimer.mTime = 0;
            if (waterLevel == 2) {
                tracks = mLevelAnimator->mTracks;
                if (tracks->mFrame == newFrame) goto L61;
            } else {
                if (waterLevel != 1) goto L61;
                newFrame = 0.0f;
                tracks = mLevelAnimator->mTracks;
                if (tracks->mFrame == newFrame) goto L61;
            }
            tracks->mFrame = newFrame;
            tracks->mIsFrameSet = true;
        L61:;
            mLevelAnimator->mTracks->mSpeed = 1.0f;
            mShownWaterLevel = mWaterLevel;
        }
    } else if (levelDiff == -1) {
        u32 time2 = mLevelTimer.mTime;
        u32 duration2 = mLevelTimer.mDuration;
        if (time2 < duration2) {
            time2 = (s32)time2 + 1;
            mLevelTimer.mTime = time2;
        }
        if (time2 >= duration2) {
            mLevelTimer.mTime = 0;
            if (waterLevel == 1) {
                newFrame = 35.0f;
                tracks2 = mLevelAnimator->mTracks;
                if (tracks2->mFrame == newFrame) goto L7C;
            } else {
                if (waterLevel != 0) goto L7C;
                tracks2 = mLevelAnimator->mTracks;
                if (tracks2->mFrame == newFrame) goto L7C;
            }
            tracks2->mFrame = newFrame;
            tracks2->mIsFrameSet = true;
        L7C:;
            mLevelAnimator->mTracks->mSpeed = -1.0f;
            mShownWaterLevel = mWaterLevel;
        }
    }
}

bool MojSwitchWater::canPull()
{
    bool isLeft = isPlayerLeft();
    s32 waterLevel = mWaterLevel;
    if (!isLeft) {
        if (waterLevel == 2) {
            waterLevel = 0;
            return waterLevel;
        }
    } else if (waterLevel == 0) {
        return waterLevel;
    }
    waterLevel = 1;
    return waterLevel;
}

void MojSwitchWater::enterMove()
{

}

void MojSwitchWater::enterWait()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void MojSwitchWater::enterEvent()
{
    playSE(sead::SafeString("SE_SwitchWatter_MOVE_START"), NULL);
}

void MojSwitchWater::enterReset()
{

}

void MojSwitchWater::initLevelAnim()
{
    f32 newFrame;
    s32 waterLevel = mWaterLevel;
    AnimTrack* tracks = mLevelAnimator->mTracks;
    f32 frame = tracks->mFrame;
    if (waterLevel == 0) {
        if (frame == 0.0f) goto L10;
        tracks->mFrame = 0.0f;
    } else {
        if (waterLevel == 1) {
            newFrame = 15.0f;
            if (frame == newFrame) goto L10;
        } else {
            newFrame = 35.0f;
            if (frame == newFrame) goto L10;
        }
        tracks->mFrame = newFrame;
    }
    tracks->mIsFrameSet = true;
L10:;
    mLevelAnimator->mTracks->mSpeed = 0.0f;
    mShownWaterLevel = mWaterLevel;
}

void MojSwitchWater::updateModel()
{
    f32 x;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mLevelAnimator->update();
    mLevelAnimator->apply(mModel, 0);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeRotation(&model->mMatrix, 0, mAngle, 0);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mMatrix.m[0][3] = mPosition.x;
    model2->mMatrix.m[1][3] = mPosition.y;
    model2->mMatrix.m[2][3] = mPosition.z;
    mModel->updateMatrix();
}

bool MojSwitchWater::onPullEnd()
{
    f32 x;
    if ((u8)mStateMachine.mState != cState_PullingWait || (s32)mStateMachine.mTimer >= 0x6E) return false;
    mStateMachine.change(cState_Wait);
    setup(1, mPosition.x, mPosition.y, mPosition.z, 1.2f, 0.015f);
    return true;
}

void MojSwitchWater::createCollisionBodies()
{
    s32 b1020;
    s32 b20;
    f32 x;
    CollisionShape* bodyShape = createShape(1);
    mBodyShape = bodyShape;
    field<f32>(bodyShape, 0x64) = 1.0f;
    field<f32>(bodyShape, 0x68) = 0.0f;
    field<f32>(bodyShape, 0x6C) = 0.0f;
    field<f32>(bodyShape, 0x70) = 0.0f;
    field<f32>(bodyShape, 0x74) = 1.0f;
    field<f32>(bodyShape, 0x78) = 0.0f;
    field<f32>(bodyShape, 0x7C) = 0.0f;
    field<f32>(bodyShape, 0x80) = 0.0f;
    field<f32>(bodyShape, 0x84) = 1.0f;
    f32 z = mPosition.z;
    f32 shapeY = mPosition.y + 0.5f;
    bodyShape->mPosition.x = mPosition.x;
    bodyShape->mPosition.y = shapeY;
    bodyShape->mPosition.z = z;
    bodyShape->mAttribute = 0xE4;
    bodyShape->mFlags |= 128;
    CollisionBody* newBody = new CollisionBody();
    mBody = newBody;
    field<s32>(newBody, 0x18) = (s32)mBodyShape;
    b20 = mId;
    mBody->setOwner(&b20);
    mBody->update();
    mBody->mRoom = (u16)mRoom;
    sCollisionMgr->addBody(mBody, 0);
    CollisionBody* newHandleBody = new CollisionBody();
    mHandleBody = newHandleBody;
    field<s32>(newHandleBody, 0x18) = (s32)mInteractShape;
    mInteractShape->mAttribute = 0xE4;
    CollisionShape* interactShape = mInteractShape;
    interactShape->mFlags |= 128;
    b1020 = mId;
    mHandleBody->setOwner(&b1020);
    mHandleBody->update();
    mHandleBody->mRoom = (u16)mRoom;
    sCollisionMgr->addBody(mHandleBody, 0);
}

void MojSwitchWater::executePullingWait()
{
    s32 newWaterLevel;
    f32 x;
    Animator* animator2;
    if ((s32)mStateMachine.mTimer == 0xA && canPull()) {
        if (!isPlayerLeft()) {
            AnimRequest preRequest(5, 0xA, false);
            mAnimator->play(&preRequest);
            Animator* animator = mAnimator;
            animator->mWeightStep = 1.0f;
            animator->mPrevWeight = 0.0f;
            animator2 = mAnimator;
        } else {
            AnimRequest preRequest2(4, 0xA, false);
            mAnimator->play(&preRequest2);
            Animator* animator3 = mAnimator;
            animator3->mWeightStep = 1.0f;
            animator3->mPrevWeight = 0.0f;
            animator2 = mAnimator;
        }
        animator2->mTracks->mSpeed = 1.0f;
        playSE(sead::SafeString("SE_SwitchWatter_MOVE_PRE"), NULL);
    }
    if ((s32)mStateMachine.mTimer == 0x6E) {
        mHandlePosition.x = mEndPosition.x;
        mHandlePosition.z = mEndPosition.z;
        mIsAtLimit = false;
        bool isLeft = isPlayerLeft();
        s32 waterLevel = mWaterLevel;
        if (!isLeft) {
            mIsRaising = true;
            if (waterLevel == 2) {
                mIsAtLimit = true;
                AnimRequest moveRequest2(3, 0xA, false);
                mAnimator->play(&moveRequest2);
            } else {
                mIsEventRequested = true;
                AnimRequest moveRequest3(1, 0xA, false);
                mAnimator->play(&moveRequest3);
            }
            newWaterLevel = mWaterLevel + 1;
        } else {
            mIsRaising = false;
            if (waterLevel == 0) {
                mIsAtLimit = true;
                AnimRequest moveRequest4(2, 0xA, false);
                mAnimator->play(&moveRequest4);
            } else {
                mIsEventRequested = true;
                AnimRequest moveRequest5(0, 0xA, false);
                mAnimator->play(&moveRequest5);
            }
            newWaterLevel = mWaterLevel - 1;
        }
        mWaterLevel = newWaterLevel;
        Animator* animator4 = mAnimator;
        animator4->mWeightStep = 1.0f;
        animator4->mPrevWeight = 0.0f;
        mAnimator->mTracks->mSpeed = 1.0f;
        mStateMachine.change(cState_Event);
        s32 clampedLevel = mWaterLevel;
        if (clampedLevel < 0) {
            clampedLevel = 0;
        } else if (clampedLevel > 2) {
            clampedLevel = 2;
        }
        mWaterLevel = clampedLevel;
        mShownWaterLevel = clampedLevel;
    }
}

void MojSwitchWater::onEventCalc(Event* event)
{
    if (mIsEventRequested) {
        mWaitEvent->request(0x78);
        ActorMgr* sActorMgr2 = sActorMgr;
        ActorBase** foundActor = sActorMgr2->findNextActor(cActorId_ObjHookShot, sActorMgr2->mTable.mActors);
        ActorBase* hookShot = *foundActor;
        if (hookShot) mWaitEvent->addActiveActor(hookShot->mId);
        mIsEventRequested = false;
    }
}

void MojSwitchWater::enterPullingWait()
{
    mIsFixed = true;
}

void MojSwitchWater::stopLevelAnim()
{
    s32 waterLevel = mWaterLevel;
    AnimTrack* tracks = mLevelAnimator->mTracks;
    f32 frame = tracks->mFrame;
    if (waterLevel == 0) {
        if (frame != 0.0f) return;
    } else if (waterLevel == 1) {
        if (bits(frame) + (s32)(s32)0xC0000000 != 0x1700000) return;
    } else if (bits(frame) + (s32)(s32)0xC0000000 != 0x20C0000) {
        return;
    }
    tracks->mSpeed = 0.0f;
    return;
}

bool MojSwitchWater::isAtStart()
{
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 distanceX = playerPosition->x - mPosition.x;
    if (!(distanceX > 0.0f)) distanceX = -distanceX;
    return distanceX >= 0.5f && mHandlePosition.z == mHandleStartPosition.z && mHandlePosition.x == mHandleStartPosition.x ? 1 : 0;
}

void MojSwitchWater::calc()
{
    sead::Matrix34f handlePosition;
    f32 x;
    if ((u8)mStateMachine.mState == cState_Wait) {
        if (mLinkCount != 0) {
            ActorBase* linkedActor = sActorMgr->mTable.findByPlacementId(mLinks[0], 0);
            WaterSurface* waterSurface = sead::DynamicCast<WaterSurface>(linkedActor);
            if (waterSurface && mWaterLevel != field<s16>(waterSurface, 0x490)) goto L35;
        }
        if (mWaterLevel == mShownWaterLevel) goto L37;
    L35:;
        updateWaterLevel();
    }
L37:;
    stopLevelAnim();
    mStateMachine.execute();
    if ((u8)mStateMachine.mState == cState_Move && (mHandlePosition.x != mEndPosition.x || mHandlePosition.z != mEndPosition.z)) {
        setPullSpeed(0.015f);
        moveForward();
    }
    getHandlePosition((sead::Vector3f*)&handlePosition);
    handlePosition.m[0][1] += 0.5f;
    CollisionShape* interactShape = mInteractShape;
    interactShape->mPosition.x = handlePosition.m[0][0];
    interactShape->mPosition.y = handlePosition.m[0][1];
    interactShape->mPosition.z = handlePosition.m[0][2];
    updateModel();
    if ((u8)mStateMachine.mState == cState_PullingWait) {
        bool isLeft = isPlayerLeft();
        s32 joint = isLeft ? mLeftHandleJoint : mRightHandleJoint;
        nn::math::MTX34Copy(&handlePosition, &mModel->mSkeletonState->mMatrices[joint]);
        setHandleZ(handlePosition.m[2][3] - mHandleRestZ + mPosition.z);
    }
    mBody->update();
    CollisionBody* handleBody = mHandleBody;
    if (!handleBody) return;
    handleBody->update();
}

void MojSwitchWater::executeMove()
{
    if ((s32)mStateMachine.mTimer == 6) {
        if (mFlagNums[0] != 0) setFlag(0, false);
        if (mFlagNums[1] != 0) setFlag(1, false);
    }
    if ((s32)mStateMachine.mTimer >= 6) {
        AnimTrack* tracks = mAnimator->mTracks;
        if (!tracks->mIsLoop) {
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(tracks->mFrame <= 0.0f)) return;
            } else if (tracks->mFrame != tracks->mEndFrame) {
                return;
            }
            mStateMachine.change(cState_Reset);
        }
    }
}

void MojSwitchWater::executeWait()
{
    if (PullSwitchBase::isPullStarting() && isHeldByPlayer()) mStateMachine.change(cState_PullingWait);
}

MojSwitchWater::MojSwitchWater(ActorParam* param)
    : PullSwitchBase(param)
{
    f32 x;
    Animator* materialAnimator;
    s32 i = 0;
    mModel = (ActorModel*)i;
    mAnimator = (Animator*)i;
    mLevelAnimator = (Animator*)i;
    mStateMachine.mOwner = (MojSwitchWater*)i;
    mStateMachine.mEnter = (StateMachine<MojSwitchWater>::Enter*)i;
    mStateMachine.mExecute = (StateMachine<MojSwitchWater>::Execute*)i;
    mStateMachine.mExit = (StateMachine<MojSwitchWater>::Exit*)i;
    mBody = (CollisionBody*)i;
    mHandleBody = (CollisionBody*)i;
    mBodyShape = (CollisionShape*)i;
    mWaterLevel = i;
    mShownWaterLevel = i;
    unk4F4 = 1;
    mIsAtLimit = i;
    mIsRaising = i;
    mLevelTimer.mDuration = 1 * 0xFFFF;
    mLevelTimer.mRate = 0.000015259022f;
    mLevelTimer.mTime = 0;
    mRightHandleJoint = i;
    mLeftHandleJoint = i;
    mHandleRestZ = 0.0f;
    mIsEventRequested = i;
    mModel = createModel(1, 0, 0, true, i, i);
    mAnimator = createAnimator(6, true);
    do {
        mAnimator->loadResource_00169688(i, sMojSwitchWaterAnimNames[i], mProfile->mModelResources[0]);
        i++;
    } while (i < 6);
    mAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 0xA, false);
    mAnimator->play(&request);
    mAnimator->mTracks->mSpeed = 0.0f;
    materialAnimator = new Animator(1, sEmptyString, 1);
    mLevelAnimator = materialAnimator;
    (materialAnimator)->loadResource(0, sMojSwitchWaterMaterialAnimNames[0], mProfile->mModelResources[0]);
    mLevelAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request2(0, 0xA, false);
    mLevelAnimator->play(&request2);
    mLevelAnimator->mTracks->mSpeed = 0.0f;
    createInteractShape(0);
    registerInteractCollider();
    setup(1, mPosition.x, mPosition.y, mPosition.z, 1.2f, 0.015f);
    createCollisionBodies();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojSwitchWater::enterWait, &MojSwitchWater::executeWait, NULL);
    mStateMachine.registerState(cState_PullingWait, "cState_PullingWait", &MojSwitchWater::enterPullingWait, &MojSwitchWater::executePullingWait, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &MojSwitchWater::enterMove, &MojSwitchWater::executeMove, NULL);
    mStateMachine.registerState(cState_Reset, "cState_Reset", &MojSwitchWater::enterReset, &MojSwitchWater::executeReset, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &MojSwitchWater::enterEvent, &MojSwitchWater::executeEvent, NULL);
    mStateMachine.change(cState_Wait);
    if (param->mFlagNums[0] != 0 && isFlagOn(0)) {
        AnimTrack* tracks = mAnimator->mTracks;
        f32 endFrame = tracks->mEndFrame;
        if (tracks->mFrame != endFrame) {
            tracks->mFrame = endFrame;
            tracks->mIsFrameSet = true;
        }
        moveToEnd();
    }
    CourseWork* courseWork = sActorMgr->mCourseWork;
    s32 startWaterLevel = (u16)param->mArgs[3] == 0 ? courseWork->mWaterLevels[0] : courseWork->mWaterLevels[1];
    mWaterLevel = startWaterLevel;
    mShownWaterLevel = startWaterLevel;
    mLeftHandleJoint = mModel->findJoint(sMojSwitchWaterLeftJointName);
    mRightHandleJoint = mModel->findJoint(sMojSwitchWaterRightJointName);
    initLevelAnim();
    updateModel();
    mLevelTimer.mDuration = 1;
    mLevelTimer.mRate = 1.0f;
    mLevelTimer.mTime = 0;
    s32 leftHandleJoint = mLeftHandleJoint;
    nn::math::MTX34Copy((sead::Matrix34f*)&request2.mTracks, &mModel->mSkeletonState->mMatrices[leftHandleJoint]);
    mHandleRestZ = request2.mTrackBuffer[1].mWeight;
    mWaitEvent = new WaitEvent(mId, 0);
    registerEventReceiver();
}

MojSwitchWater::~MojSwitchWater()
{

}

bool PullSwitchBase::isPlayerLeft()
{
    return sPlayerMgr->mPlayerPosition->x < mHandleStartPosition.x ? 1 : 0;
}
