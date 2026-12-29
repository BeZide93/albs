#include "Actor/Item/ObjFairy.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Item/BottleContent.hpp"
#include "Actor/Item/ObjFairyKind.hpp"
#include "Actor/Item/PickupItemTypes.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjBoomerangBaseParts.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerObjectPlace.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Field/Course.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/Shadow.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Math/Angle.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Net/ShadowLinkItem.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersObjArrow.hpp"
#include "Types.hpp"

extern u8 data_006A12BC[];

bool PlayerMgr::startResurge()
{
    return mStateMgr->startResurge();
}

void ObjFairy::onPullEnd()
{
    if ((u8)mStateMachine.mState != cState_Carry) return;
    mStateMachine.change(cState_Fly);
}

void ObjFairy::executeAppear()
{
    sead::Vector3f scaled;
    sead::Vector3f step;
    sead::Vector3f toGoal;
    sead::Vector3f goal;
    sead::Vector3f difference;
    u32 timer = mStateMachine.mTimer;
    s32 restFrames = 0x5A - timer;
    if (restFrames <= 1) restFrames = 1;
    f32 goalX = mGoalPosition.x;
    f32 goalY = mGoalPosition.y;
    goal.z = mGoalPosition.z;
    goal.x = goalX;
    goal.y = goalY;
    difference.setSub(goal, mPosition);
    toGoal = difference;
    scaled.setMul(toGoal, 1.0f / (f32)restFrames);
    step = scaled;
    mPosition.setAdd(mPosition, step);
    if ((s32)timer > 0x5A) mStateMachine.change(cState_Revival);
}

// Circles closer and closer around the one whom it heals.
void ObjFairy::executeRemedy()
{
    sead::Vector3f clockwiseDirection;
    sead::Vector3f direction;
    sead::Vector3f clockwiseFromCenter;
    sead::Vector3f offset;
    f32 tiltSine;
    f32 tiltCosine;
    sead::Vector3f fromCenter;
    s32 modelAngle;
    f32 y;
    f32 z;
    sead::Vector3f* center;
    f32 x;
    if (!mIsForShadowLink) {
        center = Actor::getPlayerPosition();
    } else {
        s32 targetId = mTargetId;
        center = &mPosition;
        if (targetId != 0) {
            Actor* actor = sActorMgr->mTable.findById(targetId);
            if (actor) center = &actor->mPosition;
        }
    }
    makeVector(&offset, mAngle, mCircleRadius);
    offset.y = 0.0f;
    mPosition.x = offset.x + center->x;
    mPosition.z = offset.z + center->z;
    mHeightOffset = center->y - mPosition.y;
    if (!mIsForShadowLink) {
        sinCos(&tiltSine, &tiltCosine, (s32)(s32)0xC0000000 - sPlayerMgr->getModelTiltAngle());
        f32 tiltSineValue = tiltSine;
        if (tiltSineValue == 0.0f) {
            mDepthOffset = 0.0f;
        } else {
            mDepthOffset = (mPosition.y + mHeightOffset + 0.8f - center->y) * tiltCosine / tiltSineValue;
        }
    } else {
        f32 tiltTangent = tanOf(0x2AAAAAAA);
        mDepthOffset = (center->y - (mPosition.y + mHeightOffset + 0.8f)) / tiltTangent;
    }
    s32 circleSpeed = mCircleSpeed;
    s32 angle = mAngle;
    if (!mTurnsClockwise) {
        mAngle = circleSpeed + angle;
        fromCenter.setSub(mPosition, *center);
        y = fromCenter.y;
        z = fromCenter.z;
        direction.x = fromCenter.x;
        direction.y = y;
        direction.z = z;
        modelAngle = angleOf(direction) + 0x40000000;
    } else {
        mAngle = angle - circleSpeed;
        clockwiseFromCenter.setSub(mPosition, *center);
        f32 clockwiseY = clockwiseFromCenter.y;
        f32 clockwiseZ = clockwiseFromCenter.z;
        clockwiseDirection.x = clockwiseFromCenter.x;
        clockwiseDirection.y = clockwiseY;
        clockwiseDirection.z = clockwiseZ;
        modelAngle = angleOf(clockwiseDirection) + (s32)(s32)0xC0000000;
    }
    mModelAngle = modelAngle;
    chase(&mCircleRadius, 0.4f, mCircleShrinkSpeed);
    chase(&mCircleSpeed, sObjFairyCircleSpeedGoal, sObjFairyCircleSpeedStep);
    f32 maxHeight = center->y + 1.8f;
    if (mPosition.y > maxHeight) mPosition.y = maxHeight;
    if ((s32)mStateMachine.mTimer > 0x23) mIsDead = true;
}

void ObjFairy::postCalc(s32 result)
{
    PickupItem::postCalc(result);
    if (result == 0 || isPreloading()) {
        Event* current = sEventMgr->mCurrent;
        RoomChangeEvent* roomChangeEvent = sead::DynamicCast<RoomChangeEvent>(current);
        if (roomChangeEvent || isPreloading()) updateModelMatrix();
    }
}

void ObjFairy::executeFlyAway()
{
    if (!mHasRevivedPlayer) {
        if (sPlayerMgr->startResurge()) {
            mHasRevivedPlayer = true;
            ShadowLinkMgr* shadowLinkMgr = sShadowLinkMgr;
            if (shadowLinkMgr) shadowLinkMgr->setMedalCondition(32);
        }
    } else {
        f32 goalSpeedX = sObjFairyFlyAwayVelocity.x;
        f32 accelX = sObjFairyFlyAwayAccel.x;
        if (mAngle != 0x40000000) goalSpeedX = -goalSpeedX;
        chase(&mVelocity.x, goalSpeedX, accelX);
        chase(&mVelocity.y, sObjFairyFlyAwayVelocity.y, sObjFairyFlyAwayAccel.y);
        f32 goalSpeedZ = sObjFairyFlyAwayVelocity.z;
        chase(&mVelocity.z, goalSpeedZ, sObjFairyFlyAwayAccel.z);
        if ((s32)mStateMachine.mTimer > 0x5A) {
            mIsFlyingAway = true;
            ((EventPlayerHost&)*this).sf58(0);
            mIsDead = true;
        }
    }
}

void ObjFairy::enterFly()
{
    sead::Vector3f fromPlayer;
    sead::Vector3f playerDirection;
    sead::Vector3f offset;
    sead::Vector3f catcherDirection;
    sead::Vector3f fromCatcher;
    s32 angle;
    s16 kind = mArgs[1];
    if (kind == 2 || kind == 4) startVanish(-1);
    if (mCatcherId == 0) {
        chooseGoal();
        return;
    }
    if (!isPlayerId(&mCatcherId)) {
        s32 catcherId = mCatcherId;
        mIsForShadowLink = true;
        sead::Vector3f* catcherPosition = &mPosition;
        mTargetId = catcherId;
        if (catcherId != 0) {
            Actor* actor = sActorMgr->mTable.findById(catcherId);
            if (actor) catcherPosition = &actor->mPosition;
        }
        fromCatcher.setSub(mPosition, *catcherPosition);
        catcherDirection = fromCatcher;
        angle = angleOf(catcherDirection);
        mModelAngle = angle;
        mAngle = angle;
        mIsForShadowLink = false;
        mTargetId = 0;
    } else {
        fromPlayer.setSub(mPosition, *Actor::getPlayerPosition());
        playerDirection = fromPlayer;
        angle = angleOf(playerDirection);
        mModelAngle = angle;
        mAngle = angle;
    }
    makeVector(&offset, angle, 2.0f);
    offset.y = 0.0f;
    mGoalPosition.setAdd(mPosition, offset);
    mCatcherId = 0;
}

void ObjFairy::executeRevival()
{
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mIsLoop) return;
    if (!(tracks->mSpeed >= 0.0f)) {
        if (!(tracks->mFrame <= 0.0f)) return;
    } else if (tracks->mFrame != tracks->mEndFrame) {
        return;
    }
    mStateMachine.change(cState_FlyAway);
}

bool ObjFairy::onContact(ContactInfo* info)
{
    ColliderAttr* otherAttr = info->mOtherAttr;
    if (!otherAttr || (u8)mStateMachine.mState != cState_Fly || otherAttr->mHitKind != cHitKind_Net) return onTouch(info);
    if (!mIsInCrossBattle) {
        mIsNetted = true;
    } else {
        if (!sShadowLinkMgr->fillBottle(info->mOtherId, cShadowLinkItem_Fairy)) return true;
        mIsDead = true;
    }
    s32 playerId = sPlayerMgr->getPlayerId();
    SoundMgr* sSoundMgr2 = sSoundMgr;
    if (info->mOtherId != playerId) {
        sSoundMgr2->playShadowLinkSE("SE_PL_Net_GET", NULL);
    } else {
        sSoundMgr2->playSystemSE("SE_PL_Net_GET", NULL);
    }
    return true;
}

void ObjFairy::enterCarry()
{

}

void ObjFairy::enterAppear()
{
    sead::Vector3f offset;
    s32 angleFromRight;
    s32 angleFromLeft[2];
    f32 x;
    s32 playerAngle = *sPlayerMgr->mPlayerAngle;
    makeVector(&offset, playerAngle, 0.0f);
    offset.y = 0.0f;
    mPosition.setAdd(*Actor::getPlayerPosition(), offset);
    s32 quarter = (u32)(playerAngle + 0x20000000) >> 0x1E;
    if (quarter != 1) {
        if (quarter != 3) {
            angleFromRight = playerAngle + (s32)(s32)0xC0000000;
            s32 distanceFromRight = absAngle(&angleFromRight);
            field<s32>(angleFromLeft, 0x0) = playerAngle + 0x40000000;
            if ((u32)absAngle((s32*)angleFromLeft) > (u32)distanceFromRight) goto L26;
        }
        mModelAngle = (s32)(s32)0xC0000000;
        mAngle = (s32)(s32)0xC0000000;
        goto L2D;
    }
L26:;
    mModelAngle = 0x40000000;
    mAngle = 0x40000000;
L2D:;
    mGoalPosition = mPosition;
    f32 goalX = mGoalPosition.x;
    f32 offsetX = sObjFairyAppearOffset.x;
    if (mAngle != 0x40000000) offsetX = -offsetX;
    mGoalPosition.x = goalX + offsetX;
    mGoalPosition.y += sObjFairyAppearOffset.y;
    mGoalPosition.z += sObjFairyAppearOffset.z;
}

void ObjFairy::enterRemedy()
{
    s32 vectors[15];
    s32 modelAngle;
    sead::Vector3f* center;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    if (!mIsForShadowLink) {
        center = Actor::getPlayerPosition();
    } else {
        s32 targetId = mTargetId;
        center = &mPosition;
        if (targetId != 0) {
            Actor* actor = sActorMgr->mTable.findById(targetId);
            if (actor) center = &actor->mPosition;
        }
    }
    sead::Vector3f* vector3f2 = center;
    f32 heightDifference = mPosition.y + mHeightOffset + 0.8f - center->y;
    if (!(heightDifference > 0.0f)) heightDifference = -heightDifference;
    f32 riseSpeed = (1.8f - heightDifference) * 0.028571429f;
    mVelocity.y = riseSpeed;
    if (riseSpeed < 0.0f) mVelocity.y = 0.0f;
    mCircleSpeed = sObjFairyCircleSpeedStart;
    ((sead::Vector3f*)((s32)vectors + 0x24))->setSub(mPosition, *vector3f2);
    copy<3>((void*)((s32)vectors + 0x18), (void*)((s32)vectors + 0x24));
    mAngle = angleOf(*(sead::Vector3f*)((s32)vectors + 0x18));
    mCircleRadius = 0.9f;
    mCircleShrinkSpeed = 0.014285713f;
    ((sead::Vector3f*)((s32)vectors + 0x24))->setSub(*center, mPosition);
    copy<3>((void*)((s32)vectors + 0x18), (void*)((s32)vectors + 0x24));
    makeVector((sead::Vector3f*)vectors, angleOf(*(sead::Vector3f*)((s32)vectors + 0x18)), 1.0f);
    field<f32>(vectors, 0x4) = 0.0f;
    makeVector((sead::Vector3f*)((s32)vectors + 0xC), mModelAngle, 1.0f);
    field<f32>(vectors, 0x10) = 0.0f;
    sead::Vector3f* vector3f3 = center;
    s32 turnsClockwise = field<f32>(vectors, 0x14) * field<f32>(vectors, 0x0) - field<f32>(vectors, 0xC) * field<f32>(vectors, 0x8) < 0.0f ? 1 : 0;
    mTurnsClockwise = turnsClockwise;
    if (turnsClockwise == 0) {
        ((sead::Vector3f*)((s32)vectors + 0x30))->setSub(mPosition, *vector3f3);
        copy<3>((void*)((s32)vectors + 0x24), (void*)((s32)vectors + 0x30));
        modelAngle = angleOf(*(sead::Vector3f*)((s32)vectors + 0x24)) + 0x40000000;
    } else {
        ((sead::Vector3f*)((s32)vectors + 0x30))->setSub(mPosition, *vector3f3);
        copy<3>((void*)((s32)vectors + 0x24), (void*)((s32)vectors + 0x30));
        modelAngle = angleOf(*(sead::Vector3f*)((s32)vectors + 0x24)) + (s32)(s32)0xC0000000;
    }
    mModelAngle = modelAngle;
    cancelVanish();
    mCollisionKind = 2;
    if (!mIsForShadowLink) {
        sPlayerMgr->addLife(0x14, 1);
        ShadowLinkMgr* shadowLinkMgr = sShadowLinkMgr;
        if (shadowLinkMgr) shadowLinkMgr->setMedalCondition(32);
    }
}

// The model hangs in the air above the position.
void ObjFairy::updateModelMatrix()
{
    sead::Vector3f modelPosition;
    f32 x;
    if ((u16)mArgs[1] == 3) {
        ActorModel* fairyModel = mFairyModel;
        fairyModel->mFlags |= 0x40000000;
        makeMatrixY(&fairyModel->mMatrix, mModelAngle, &mPosition);
        mFairyModel->updateMatrix();
        mFairyShadow->setPosition(&mPosition);
        return;
    }
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    modelPosition.x = mPosition.x;
    modelPosition.y = y;
    modelPosition.z = z;
    modelPosition.y = y + mHeightOffset + 0.8f;
    modelPosition.z = z + mDepthOffset;
    ActorModel* fairyModel2 = mFairyModel;
    fairyModel2->mFlags |= 0x40000000;
    makeMatrixY(&fairyModel2->mMatrix, mModelAngle, &modelPosition);
    mFairyModel->updateMatrix();
    mFairyShadow->setPosition(&modelPosition);
    CollisionShape* fairyShape = mFairyShape;
    f32 shapeX = mPosition.x;
    f32 shapeY = mPosition.y;
    f32 shapeZ = mPosition.z;
    modelPosition.x = shapeX;
    modelPosition.y = shapeY;
    f32 shapeCenterY = shapeY + mShapeHalfHeight;
    fairyShape->mPosition.x = shapeX;
    fairyShape->mPosition.y = shapeCenterY;
    fairyShape->mPosition.z = shapeZ;
    fairyShape->update();
}

bool ObjFairy::onShadowLinkTouch(EnemyShadowLink* shadowLink)
{
    if ((u8)mStateMachine.mState != cState_Fly || !shadowLink) return false;
    shadowLink->addLife(0x14);
    sSoundMgr->playShadowLinkSE("SE_PL_FAIRY_GET", NULL);
    if ((u16)mArgs[0] == 1) ((ActorParam*)&mParamProfile)->markRemoved();
    mIsForShadowLink = true;
    mTargetId = shadowLink->mId;
    mStateMachine.change(cState_Remedy);
    return true;
}

void ObjFairy::enterFlyAway()
{
    AnimRequest request;
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&request);
}

void ObjFairy::enterRevival()
{
    AnimRequest request;
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mAnim = 1;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&request);
}

void ObjFairy::onEventCalc(Event* event)
{
    if (mIsNetted && sPlayerMgr->startCatchInsect(cBottleContent_Fairy, mId)) {
        if ((u16)mArgs[0] == 1) ((ActorParam*)&mParamProfile)->markRemoved();
        mIsDead = true;
    }
}

// A placed fairy flies about its start position; the others fly on, and turn away from a wall that they meet.
void ObjFairy::chooseGoal()
{
    sead::Vector3f forwardOffset;
    sead::Vector3f wallOffset;
    sead::Vector3f offset;
    s32 isFar;
    s16 kind = mArgs[1];
    PadMgr* padMgr = sPadMgr;
    if (kind == 0) {
        f32 goalRange = mGoalRange;
        f32 distance = padMgr->mRandom.getF32() * goalRange;
        makeVector(&offset, degToAngle(sPadMgr->mRandom.getF32() * 360.0f), distance);
        offset.y = 0.0f;
        mGoalPosition.setAdd(mStartPosition, offset);
        mTurnsClockwise = mTurnsClockwise ? 0 : 1;
        if ((u16)mArgs[1] == 0) {
            f32 offsetX = mPosition.x - mStartPosition.x;
            f32 offsetZ = mPosition.z - mStartPosition.z;
            f32 turnRange = mTurnRange;
            if (offsetX * offsetX + offsetZ * offsetZ > turnRange * turnRange) {
                isFar = 1;
                goto L67;
            }
        }
        isFar = 0;
    L67:;
        mKeepsTurnDirection = isFar ^ 1;
    } else if (mIsAlongWall && !mWasAlongWall) {
        s32 movementAngle = angleOf(mMovement);
        makeVector(&wallOffset, (0xE38E38E >> 1) + sPadMgr->mRandom.getU32(0xE38E38E) + movementAngle + (s32)(s32)0xF1C71C72, 2.0f);
        wallOffset.y = 0.0f;
        mGoalPosition.x = 0.0f;
        mGoalPosition.y = 0.0f;
        mGoalPosition.z = 0.0f;
        mGoalPosition.setAdd(mPosition, wallOffset);
    } else if (kind == 2 || kind == 4) {
        u32 randomAngle = padMgr->mRandom.getU32(0x40000000);
        makeVector(&forwardOffset, mAngle + randomAngle + (s32)(s32)0xE0000000, 2.0f);
        forwardOffset.y = 0.0f;
        mGoalPosition.x = 0.0f;
        mGoalPosition.y = 0.0f;
        mGoalPosition.z = 0.0f;
        mGoalPosition.setAdd(mPosition, forwardOffset);
    }
    s32 goalFrames = (u16)mArgs[1] == 0 ? 0xB4 : 0x3C;
    mGoalTimer.mDuration = goalFrames;
    if (goalFrames == 0) {
        mGoalTimer.mRate = 0.0f;
    } else {
        mGoalTimer.mRate = 1.0f / (f32)(u32)goalFrames;
    }
    mGoalTimer.mTime = 0;
}

void ObjFairy::spawnForShadowLink(s32* shadowLinkId)
{
    s32 param[178];
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjFairy);
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mArgs[1] = 1;
    ((ActorParam*)param)->mArgs[3] = 1;
    ((ActorParam*)param)->mParentId = *shadowLinkId;
    sActorMgr->requestSpawn(((ActorParam*)param));
}

void ObjFairy::spawn(sead::Vector3f* position, s32* angle, ObjFairyKind kind, s16 room)
{
    s32 param[177];
    f32 x;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjFairy);
    if (room >= 0) {
        ((ActorParam*)param)->mRoom = room;
    } else {
        ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    }
    ((ActorParam*)param)->mArgs[1] = kind;
    ((ActorParam*)param)->mArgs[3] = -1;
    ((ActorParam*)param)->mPosition.x = position->x;
    ((ActorParam*)param)->mPosition.y = position->y;
    ((ActorParam*)param)->mPosition.z = position->z;
    ((ActorParam*)param)->mAngleY = *angle;
    sActorMgr->requestSpawn(((ActorParam*)param));
}

bool ObjFairy::onPlayerTouch(s32 hitKind)
{
    s32 isTaken;
    if ((u8)mStateMachine.mState != cState_Fly) {
        isTaken = 0;
    } else {
        sSoundMgr->playSystemSE("SE_PL_FAIRY_GET", NULL);
        if ((u16)mArgs[0] == 1) ((ActorParam*)&mParamProfile)->markRemoved();
        ShadowLinkMgr* shadowLinkMgr = sShadowLinkMgr;
        if (shadowLinkMgr) shadowLinkMgr->setMedalCondition(32);
        mStateMachine.change(cState_Remedy);
        isTaken = 1;
    }
    return isTaken;
}

void ObjFairy::calc()
{
    sead::Vector3f push;
    sead::Vector3f oldPosition;
    f32 x;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    mPosition.setAdd(mPosition, mVelocity);
    if ((u16)mArgs[1] != 3) {
        if ((u8)mStateMachine.mState != cState_Remedy) {
            push = *&sead::Vector3f::zero;
            bool isPushed = checkHitInRoom(&push, mFairyShape, NULL, 0x36, NULL, NULL);
            if (isPushed) {
                push.y = 0.0f;
                mPosition.setAdd(mPosition, push);
            }
        }
        oldPosition = mPosition;
        mWasAlongWall = mIsAlongWall;
        updateItem();
        mMovement.setSub(mPosition, oldPosition);
        mIsAlongWall = unk428 != 0 && (mMovement.x != 0.0f || mMovement.z != 0.0f) ? 1 : 0;
    }
    mAnimator->update();
    mAnimator->apply(mFairyModel, 0);
    updateModelMatrix();
}

void ObjFairy::onPullStart()
{
    if ((u8)mStateMachine.mState == cState_Fly) {
        s32 pullerId = mPullerId;
        if (pullerId != 0) {
            Actor* actor = sActorMgr->mTable.findById(pullerId);
            if (actor) {
                s32 actorId = actor->getActorId();
                if (actorId == cActorId_ObjBoomerang || actorId == cActorId_ObjBoomerangRental || actorId == cActorId_ObjBoomerangHypha) mCatcherId = actor->mParentId;
            }
        }
        mStateMachine.change(cState_Carry);
    }
}

void ObjFairy::executeFly()
{
    sead::Vector3f difference;
    sead::Vector3f lookPosition;
    sead::Vector3f toGoal;
    f32 y;
    f32 z;
    s32* turnSpeed;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 playerOffsetX = playerPosition->x - mStartPosition.x;
    f32 playerOffsetZ = playerPosition->z - mStartPosition.z;
    f32 range = mRange;
    if (playerOffsetX * playerOffsetX + playerOffsetZ * playerOffsetZ < range * range) {
        y = mPosition.y;
        z = mPosition.z;
        lookPosition.x = mPosition.x;
        lookPosition.y = y;
        lookPosition.z = z;
        lookPosition.y = y + 0.8f;
        sPlayerMgr->requestLookAt(&lookPosition, 2, 0.07f);
    }
    u32 time = mGoalTimer.mTime;
    if (time < mGoalTimer.mDuration) mGoalTimer.mTime = (s32)time + 1;
    difference.setSub(mGoalPosition, mPosition);
    toGoal = difference;
    s32 angleToGoal = angleOf(toGoal);
    s16 kind = mArgs[1];
    s32 goalAngle = angleToGoal;
    if (kind != 0) {
        turnSpeed = &sObjFairyTurnSpeed;
    } else {
        if (mKeepsTurnDirection) {
            s32 angle = mAngle;
            bool turnsClockwise = mTurnsClockwise;
            s32 turnStep = sObjFairyTurnSpeed;
            if (goalAngle - angle <= turnStep && -turnStep <= goalAngle - angle) {
                mAngle = goalAngle;
            } else {
                mAngle = turnsClockwise ? angle - turnStep : turnStep + angle;
            }
            mModelAngle = mAngle;
            goto L3D;
        }
        turnSpeed = &sObjFairyReturnTurnSpeed;
    }
    chase(&mAngle, goalAngle, *turnSpeed);
    mModelAngle = mAngle;
L3D:;
    setVelocity(mAngle, 0.032f);
    bool onGround = isOnGround();
    if (onGround) {
        mVelocity.y = -1e-6f;
    } else {
        f32 fallSpeed = -0.02f;
        if ((u16)mArgs[1] != 0 && isWithoutGround(&mPosition)) fallSpeed = 0.0f;
        mVelocity.y = fallSpeed;
    }
    chase(&mHeightOffset, 0.0f, 0.02f);
    u32 goalTime = mGoalTimer.mTime;
    u32 duration = mGoalTimer.mDuration;
    if (kind == 0) {
        if (goalTime < duration) {
            f32 goalOffsetX = mPosition.x - mGoalPosition.x;
            f32 goalOffsetZ = mPosition.z - mGoalPosition.z;
            if (goalOffsetX * goalOffsetX + goalOffsetZ * goalOffsetZ >= 0.0010240001f) return;
        }
    } else if (duration > goalTime) {
        f32 goalDistanceX = mPosition.x - mGoalPosition.x;
        f32 goalDistanceZ = mPosition.z - mGoalPosition.z;
        if (goalDistanceX * goalDistanceX + goalDistanceZ * goalDistanceZ >= 0.0010240001f) {
            if (!mIsAlongWall) return;
            if (mWasAlongWall) return;
        }
    }
    chooseGoal();
}

ObjFairy::ObjFairy(ActorParam* param)
    : PickupItem(param), mFairyShape(createShape(0)), mFairyShadow(createShadow(0))
{
    s32 bc8[37];
    f32 x;
    sead::Vector3f* vector3f2;
    sead::Vector3f* vector3f3;
    sead::Vector3f* vector3f;
    f32 turnChance;
    u32 angle;
    s32 z;
    f32 x51;
    f32 y;
    s32 v33;
    ActorModel* fairyModel;
    mFairyModel = NULL;
    mAnimator = NULL;
    mStateMachine.mOwner = NULL;
    mTargetId = 0;
    mCatcherId = 0;
    mModelAngle = mAngle;
    mCircleSpeed = sObjFairyCircleSpeedStart;
    mGoalTimer.mDuration = 0xFFFF;
    mGoalTimer.mRate = 0.000015259022f;
    mGoalTimer.mTime = 0;
    mShapeHalfHeight = getShapeHalfSize(0, 1);
    mGoalPosition = mPosition;
    mMovement = *&sead::Vector3f::zero;
    mHeightOffset = 0.0f;
    mDepthOffset = 0.0f;
    f32 range = (f32)param->mArgs[2];
    mRange = range;
    mGoalRange = range * 0.75f;
    mTurnRange = range * 0.6f;
    mCircleRadius = 0.9f;
    mCircleShrinkSpeed = 0.0f;
    mIsAlongWall = false;
    mWasAlongWall = false;
    mIsNetted = false;
    mTurnsClockwise = true;
    mKeepsTurnDirection = true;
    mHasRevivedPlayer = false;
    mIsFlyingAway = false;
    s32 isForShadowLink = (u16)param->mArgs[3];
    if (isForShadowLink != 1) isForShadowLink = 0;
    mIsForShadowLink = isForShadowLink;
    Course course = sStageMgr->mLocation.mCourse;
    mIsInCrossBattle = course == cCourse_CrossBattle || course == cCourse_TestCrossBattle ? 1 : 0;
    copy<2>((void*)mOwnContactDelegate.mFunction, (void*)data_006A12BC);
    mOwnContactDelegate.mOwner = this;
    field<s32>(bc8, 0x0) = 1;
    field<s32>(bc8, 0x4) = 0;
    field<s32>(bc8, 0x8) = 0;
    ActorModel* actorModel = createModel(0, 0, 0, field<s32>(bc8, 0x0), field<s32>(bc8, 0x4), field<s32>(bc8, 0x8));
    field<s32>(bc8, 0x84) = (s32)&mFairyModel;
    mFairyModel = actorModel;
    mModel = actorModel;
    mShadow = mFairyShadow;
    mOtherTouchShape = mFairyShape;
    mTouchDelegate = (ContactDelegate*)&mOwnContactDelegate;
    field<u16>(bc8, 0x4) = 7;
    field<s32>(bc8, 0x4) = 7;
    mFairyShape->mAttribute = field<u16>(bc8, 0x4);
    CollisionShape* fairyShape = mFairyShape;
    fairyShape->mFlags |= 0x200000;
    mAnimator = createAnimator(2, true);
    for (s32 i = 0; i < 2; i++) {
        mAnimator->loadResource_00169688(i, sObjFairyAnimNames[i], mProfile->mModelResources[0]);
        mAnimator->bind(i, mFairyModel);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    field<s32>(bc8, 0x28) = (s32)bc8 + 0x2C;
    field<s32>(bc8, 0x24) = 3;
    field<s32>(bc8, 0x20) = 1;
    field<s32>(bc8, 0x74) = 0xA;
    field<u8>(bc8, 0x78) = 0;
    field<s32>(bc8, 0x2C) = 0;
    field<f32>(bc8, 0x30) = 0.0f;
    field<f32>(bc8, 0x34) = 1.0f;
    field<f32>(bc8, 0x38) = -1.0f;
    field<f32>(bc8, 0x3C) = 1.0f;
    field<s8>(bc8, 0x40) = -1;
    mAnimator->play((AnimRequest*)((s32)bc8 + 32));
    s16 kind = param->mArgs[1];
    if (kind == 2) {
        makeVector((sead::Vector3f*)bc8, mAngle, 1.0f);
        field<f32>(bc8, 0x4) = 0.0f;
        mPosition.setAdd(mPosition, *(sead::Vector3f*)bc8);
    } else if (kind == 1) {
        makeVector((sead::Vector3f*)((s32)bc8 + 8), mAngle, 0.9f);
        field<f32>(bc8, 0xC) = 0.0f;
        if (!mIsForShadowLink) {
            vector3f = &mPosition;
            vector3f2 = (sead::Vector3f*)((s32)bc8 + 8);
            vector3f3 = vector3f;
        } else {
            s32 parentId = param->mParentId;
            mTargetId = parentId;
            if (parentId != 0) {
                Actor* actor = sActorMgr->mTable.findById(parentId);
                if (actor) {
                    vector3f2 = &actor->mPosition;
                    goto LDF;
                }
            }
            vector3f2 = &mPosition;
        LDF:;
            vector3f3 = (sead::Vector3f*)((s32)bc8 + 8);
            vector3f = &mPosition;
        }
        vector3f->setAdd(*vector3f3, *vector3f2);
    }
    if (mRange <= 0.0f) {
        mRange = 4.0f;
        mGoalRange = 3.0f;
        mTurnRange = 2.4f;
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Fly, "cState_Fly", &ObjFairy::enterFly, &ObjFairy::executeFly, NULL);
    mStateMachine.registerState(cState_Remedy, "cState_Remedy", &ObjFairy::enterRemedy, &ObjFairy::executeRemedy, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &ObjFairy::enterAppear, &ObjFairy::executeAppear, NULL);
    mStateMachine.registerState(cState_Revival, "cState_Revival", &ObjFairy::enterRevival, &ObjFairy::executeRevival, NULL);
    mStateMachine.registerState(cState_FlyAway, "cState_FlyAway", &ObjFairy::enterFlyAway, &ObjFairy::executeFlyAway, NULL);
    mStateMachine.registerState(cState_Carry, "cState_Carry", &ObjFairy::enterCarry, &ObjFairy::executeCarry, NULL);
    MapMgr* mapMgr = sMapMgr;
    switch (param->mArgs[1]) {
    case 0:
        angle = sPadMgr->mRandom.getU32((s32)(s32)0xFF49F49F);
        mAngle = angle;
        mModelAngle = angle;
        turnChance = sPadMgr->mRandom.getF32();
        mTurnsClockwise = turnChance * 1.0f < 0.5f ? 1 : 0;
        mStateMachine.change(cState_Fly);
        z = bits(mGoalPosition.z);
        x51 = mGoalPosition.x;
        y = mGoalPosition.y;
        mPosition.z = flt(z);
        mPosition.x = x51;
        mPosition.y = y;
        if (mapMgr) {
            s32 x52 = bits(mPosition.x);
            s32 y2 = bits(mPosition.y);
            field<s32>(bc8, 0x14) = z;
            field<s32>(bc8, 0xC) = x52;
            field<s32>(bc8, 0x10) = y2;
            field<f32>(bc8, 0x10) = flt(y2) + 5.0f;
            s32 y3 = bits(mPosition.y);
            s32 z2 = bits(mPosition.z);
            field<s32>(bc8, 0x7C) = bits(mPosition.x);
            field<s32>(bc8, 0x80) = y3;
            field<s32>(bc8, 0x84) = z2;
            field<f32>(bc8, 0x80) = flt(y3) - 10.0f;
            f32 groundHeight_ = mapMgr->getGroundHeight((sead::Vector3f*)((s32)bc8 + 0xC), (sead::Vector3f*)((s32)bc8 + 0x7C), -1);
            f32 heightAboveGround = mPosition.y - groundHeight_;
            if (heightAboveGround > 0.02f || heightAboveGround < -0.02f) mPosition = param->mPosition;
        }
        break;
    case 1:
        mStateMachine.change(cState_Remedy);
        sSoundMgr->playSystemSE("SE_PL_FAIRY_GET", NULL);
        break;
    case 2: case 4:
        if (mapMgr && !isWithoutGround(&mPosition)) {
            s32 y4 = bits(mPosition.y);
            s32 z3 = bits(mPosition.z);
            field<s32>(bc8, 0xC) = bits(mPosition.x);
            field<s32>(bc8, 0x10) = y4;
            field<s32>(bc8, 0x14) = z3;
            field<f32>(bc8, 0x10) = flt(y4) + 5.0f;
            s32 y5 = bits(mPosition.y);
            s32 z4 = bits(mPosition.z);
            field<s32>(bc8, 0x7C) = bits(mPosition.x);
            field<s32>(bc8, 0x80) = y5;
            field<s32>(bc8, 0x84) = z4;
            field<f32>(bc8, 0x80) = flt(y5) - 10.0f;
            s32 groundY = bits(mapMgr->getGroundHeight((sead::Vector3f*)((s32)bc8 + 0xC), (sead::Vector3f*)((s32)bc8 + 0x7C), -1));
            mPosition.y = flt(groundY);
            if (groundY + 0x800001 == 0) mPosition.y = param->mPosition.y;
        }
        mStateMachine.change(cState_Fly);
        playSE(sead::SafeString("SE_Fairy_UNMEW"), NULL);
        break;
    case 3:
        mFlags |= 2;
        mCollisionKind = 2;
        mStateMachine.change(cState_Appear);
        fairyModel = mFairyModel;
        fairyModel->mFlags |= 1;
        mFairyModel->setRegistered(true, -1);
        v33 = field<s32>(field<s32>(bc8, 0x84), 0x0);
        field<s32>(v33, 0x164) |= 0x200000;
        break;
    default:
        mStateMachine.change(cState_Fly);
        break;
    }
    mPrevPosition = mPosition;
    mAnimator->update();
    mAnimator->apply(mFairyModel, 0);
    updateModelMatrix();
    registerEventReceiver();
}

ObjFairy::~ObjFairy()
{

}

// How far the model leans because of the way the player faces.
s32 PlayerMgr::getModelTiltAngle()
{
    sead::Vector3f direction;
    makeVector(&direction, *mPlayerAngle, 1.0f);
    direction.y = 0.0f;
    f32 tiltFrontRate_ = mPlayer->mModel->getTiltFrontRate();
    return sWorldRenderer->getTiltAngle(&direction, mPlayer->mModel->getTiltBackRate(), tiltFrontRate_);
}

f32 PlayerModel::getTiltBackRate()
{
    return mModel->getTiltBackRate();
}

f32 PlayerModel::getTiltFrontRate()
{
    return mModel->getTiltFrontRate();
}
