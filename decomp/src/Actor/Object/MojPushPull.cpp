#include "Actor/Object/MojPushPull.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/SandDiverParts.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MojWaterMoveStatue.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/PushPullActor.hpp"
#include "Actor/Object/PushPullActorParts.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Camera/CameraFocusEvent.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern s32 data_007268E0;

void PushPullActor::setMoveVelocity(s32 direction, f32 speed)
{
    f32 velocityZ;
    f32 velocityX;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    if (direction != 0) {
        if (direction == 1) {
            velocityX = 0.0f + speed;
        } else {
            if (direction == 2) {
                velocityZ = 0.0f - speed;
                goto L11;
            }
            if (direction != 3) return;
            velocityX = 0.0f - speed;
        }
        mVelocity.x = velocityX;
        return;
    }
    velocityZ = 0.0f + speed;
L11:;
    mVelocity.z = velocityZ;
}

bool PushPullActor::isMoveBlocked()
{
    s32 b64[13];
    f32 x;
    f32 nextZ;
    f32 nextX;
    if (!isPushed()) {
        if (!isPulled()) return false;
        copy<3>((void*)((s32)b64 + 0x1C), (void*)&sead::Vector3f::zero);
        s8 moveDirection = mMoveDirection;
        f32 sweepRadius = mSweepRadius;
        s32 pullCodeMask = getPullCodeMask();
        s32 x9 = bits(mTargetPosition.x);
        s32 y = bits(mTargetPosition.y);
        s32 z = bits(mTargetPosition.z);
        field<s32>(b64, 0x0) = x9;
        field<s32>(b64, 0x4) = y;
        field<s32>(b64, 0x8) = z;
        if (moveDirection != 0) {
            if (moveDirection == 1) {
                nextX = flt(x9) + 1.0f;
            } else {
                if (moveDirection == 2) {
                    nextZ = flt(z) - 1.0f;
                    goto L5C;
                }
                if (moveDirection != 3) goto L5F;
                nextX = flt(x9) - 1.0f;
            }
            field<f32>(b64, 0x0) = nextX;
            goto L5F;
        }
        nextZ = flt(z) + 1.0f;
    L5C:;
        field<f32>(b64, 0x8) = nextZ;
    L5F:;
        if (!sweep((sead::Vector3f*)((s32)b64 + 0x1C), (sead::Vector3f*)b64, &mTargetPosition, sweepRadius, &mSweepOffset, pullCodeMask, false)) return false;
        f32 pullCorrectionX = field<f32>(b64, 0x1C);
        if (!(pullCorrectionX > 0.0f)) pullCorrectionX = -pullCorrectionX;
        if (pullCorrectionX <= 0.1f) {
            f32 x17 = field<f32>(b64, 0x20);
            f32 heightTolerance = mHeightTolerance;
            if (!(x17 > 0.0f)) x17 = -x17;
            if (!(x17 > heightTolerance)) {
                f32 pullCorrectionZ = field<f32>(b64, 0x24);
                if (!(pullCorrectionZ > 0.0f)) pullCorrectionZ = -pullCorrectionZ;
                if (pullCorrectionZ <= 0.1f) return false;
            }
        }
    } else {
        copy<3>((void*)((s32)b64 + 4), (void*)&sead::Vector3f::zero);
        if (!sweep((sead::Vector3f*)((s32)b64 + 4), &mTargetPosition, &mPosition, mSweepRadius, &mSweepOffset, getPushCodeMask(), true)) return false;
        f32 correctionX = field<f32>(b64, 0x4);
        if (!(correctionX > 0.0f)) correctionX = -correctionX;
        if (correctionX <= 0.1f) {
            f32 correctionY = field<f32>(b64, 0x8);
            f32 heightTolerance2 = mHeightTolerance;
            if (!(correctionY > 0.0f)) correctionY = -correctionY;
            if (!(correctionY > heightTolerance2)) {
                f32 correctionZ = field<f32>(b64, 0xC);
                if (!(correctionZ > 0.0f)) correctionZ = -correctionZ;
                if (correctionZ <= 0.1f) return false;
            }
        }
    }
    return true;
}

bool MojPushPull::canMove(s32 direction)
{
    return PushPullActor::canMove(direction);
}

void MojPushPull::postCalc(s32 result)
{
    Actor::postCalc(result);
    Course course = sStageMgr->mLocation.mCourse;
    if (course == cCourse_DungeonDokuro && result == 0) {
        Event* current = sEventMgr->mCurrent;
        course = (Course)data_007268E0;
        CameraFocusEvent* cameraFocusEvent = sead::DynamicCast<CameraFocusEvent>(current);
        if (cameraFocusEvent) {
            course = (Course)(mFlags | 2);
            mFlags = course;
        }
    }
}

bool MojPushPull::onHit(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (!otherAttr || mHitCooldown > 0) return false;
    HitKind hitKind = otherAttr->mHitKind;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (hitKind == cHitKind_Sword) {
        sPlayerMgr2->startSwordRecoil(&mPosition, false, 0.15f);
    } else if (hitKind == cHitKind_Hammer) {
        sPlayerMgr2->startHammerRecoil(&mPosition, 0.15f);
    } else if (hitKind == cHitKind_Net) {
        sPlayerMgr2->startNetRecoil(&mPosition, 0.15f);
    }
    mHitCooldown = 0x1E;
    return true;
}

void MojPushPull::exitWait(s32 next)
{
    mFlags |= 2;
}

void MojPushPull::enterMove()
{
    mReleasesPlayer = false;
    mIsFallSoundPlayed = false;
    setMoveVelocity(mMoveDirection, mMoveSpeed);
    playSE(sead::SafeString("SE_PushPullStatue_MOVE"), NULL);
}

void MojPushPull::enterWait()
{
    f32 x;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    mFlags &= ~2;
    if (mIsFallSoundPending) {
        playSE(sead::SafeString("SE_OBJ_FALL"), NULL);
        mIsFallSoundPending = false;
        mIsFallSoundPlayed = true;
    }
}

bool MojPushPull::onSweepContact(ContactInfo* contact)
{
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_ObjSandPillar) {
            f32 x = contact->mNormal.x;
            if (!(x > 0.0f)) x = -x;
            if (x == 0.0f) {
                f32 z = contact->mNormal.z;
                if (!(z > 0.0f)) z = -z;
                if (z == 0.0f) return onContact(contact);
            }
            return false;
        }
    }
    return onContact(contact);
}

void MojPushPull::enterSlope()
{
    getNextPosition(&mTargetPosition, mMoveDirection, 1.0f);
    setMoveVelocity(mMoveDirection, mMoveSpeed);
    playSE(sead::SafeString("SE_PushPullStatue_MOVE"), NULL);
}

void MojPushPull::enterAppear()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void MojPushPull::enterValley()
{
    if (mIsFallSoundPlayed) return;
    playSE(sead::SafeString("SE_OBJ_FALL"), NULL);
}

bool MojPushPull::onBodyContact(ContactInfo* contact)
{
    f32 z;
    s32 direction;
    Actor* actor;
    s32 actorId;
    if ((u8)mStateMachine.mState == cState_Wait) {
        if ((lsl(1, contact->mAttribute & 0x1F) & 7) != 0 && mPrevPosition.y > mPosition.y) {
            f32 normalX = contact->mNormal.x;
            if (normalX != 0.0f || contact->mNormal.z != 0.0f) {
                f32 absNormalX = !(normalX > 0.0f) ? -normalX : normalX;
                f32 normalZ = contact->mNormal.z;
                f32 absNormalZ = normalZ;
                if (!(normalZ > 0.0f)) absNormalZ = -absNormalZ;
                s32 slopeDirection = !(absNormalX > absNormalZ) ? (normalZ > 0.0f ? 0 : 2) : (normalX > 0.0f ? 1 : 3);
                if (mMoveDirection != slopeDirection) {
                    if (sStageMgr->mLocation.mCourse == cCourse_DungeonDokuro) goto LCF;
                    goto LD1;
                }
                bool isHeld = isHeldByPlayer();
                if (isHeld && slopeDirection != (s32)((u32)(*sPlayerMgr->mPlayerAngle + 0x20000000) >> 0x1E)) goto LD1;
                goto L40;
            }
        }
        actor = sActorMgr->mTable.findById(contact->mOtherId);
        if (!actor) goto LD1;
        actorId = actor->getActorId();
        if (actorId != cActorId_MojPushPullStatue && actorId != cActorId_MojPushPullLowralStatue) {
            if (actorId != cActorId_MapFloatRoom) goto LD1;
            Course course = sStageMgr->mLocation.mCourse;
            if (course != cCourse_DungeonHagure) {
                if (course == cCourse_DungeonDokuro) goto LCF;
                goto LD1;
            }
            f32 x2 = actor->mPosition.x;
            s32 isRoomStill = x2 == actor->mPrevPosition.x && actor->mPosition.y == actor->mPrevPosition.y && actor->mPosition.z == actor->mPrevPosition.z ? 1 : 0;
            if ((isRoomStill ^ 1) == 0) goto LD1;
            f32 heightDiff = actor->mPosition.y - mStartPosition.y;
            if (!(heightDiff > 0.0f)) heightDiff = -heightDiff;
            if (heightDiff >= 4.0f) goto LD1;
            f32 x4 = mPosition.x;
            f32 roomOffset = actor->mAngle == 0x40000000 ? -0.5f : 0.5f;
            direction = x2 + roomOffset > x4 ? 3 : 1;
        } else {
            if (bits(contact->mNormal.y) == 0x3F800000) {
                s8 statueState = field<s8>(actor, 0x508);
                if (statueState != 1 && statueState != 5) goto L40;
                mMoveDirection = field<u8>(actor, 0x490);
                goto L40;
            }
            f32 x6 = contact->mNormal.x;
            f32 signedNormalX = x6;
            if (!(x6 > 0.0f)) x6 = -x6;
            if (bits(x6) == 0x3F800000) {
                direction = signedNormalX > 0.0f ? 1 : 3;
            } else {
                z = contact->mNormal.z;
                f32 signedNormalZ = z;
                if (!(z > 0.0f)) z = -z;
                if (bits(z) != 0x3F800000) goto LD1;
                direction = signedNormalZ > 0.0f ? 0 : 2;
            }
            if (field<s8>(actor, 0x490) != direction) goto LD1;
            s8 statueState2 = field<s8>(actor, 0x508);
            if (statueState2 != 1 && statueState2 != 5) goto LD1;
        }
        mMoveDirection = direction;
        goto L40;
    LCF:;
        mMoveDirection = 2;
    L40:;
        mStateMachine.change(cState_Slope);
    }
LD1:;
    s32 actorId2 = getActorId();
    if (actorId2 == cActorId_MojPushPullLowralStatue) {
        u16 attribute = contact->mAttribute;
        if (((lsl(1, attribute & 0x1F) & 0xC00) != 0 || (s32)((u32)(attribute & 0x7E0) >> 5) == 16) && mCurrentRoom != 0) return false;
    }
    return onContact(contact);
}

bool MojPushPull::canMoveTo(sead::Vector3f* position)
{
    f32 x = mPosition.y - mPrevPosition.y;
    f32 heightTolerance = mHeightTolerance;
    if (!(x > 0.0f)) x = -x;
    if (x > heightTolerance && (u8)mStateMachine.mState == cState_Wait) return false;
    return PushPullActor::canMoveTo(position);
}

void MojPushPull::calc()
{
    sead::Vector3f correction;
    s32 handle[2];
    f32 y;
    f32 x;
    bool hasLanded;
    s32 hitCooldown = mHitCooldown - 1;
    if (hitCooldown < 0) hitCooldown = 0;
    mHitCooldown = hitCooldown;
    checkHitInRoom(mBodyShape, (ContactDelegate*)&mHitDelegate, 0x1600, NULL, NULL);
    s32 actorId = getActorId();
    if (actorId == cActorId_MojPushPullLowralStatue) {
        MapMgr* sMapMgr2 = sMapMgr;
        if (sMapMgr2) {
            s32 currentRoom = sMapMgr2->getCurrentRoom();
            s32 currentRoom3 = mCurrentRoom;
            if (currentRoom3 != currentRoom) {
                if (currentRoom3 > 4 && currentRoom == 4) mStateMachine.mTimer = 0;
                mCurrentRoom = currentRoom;
            }
        }
        s32 isShown = mCurrentRoom != 4 && !mHasAppeared ? 0 : 1;
        mModel->setVisible(isShown);
        mShadow->setVisible(isShown);
    }
    mStateMachine.execute();
    bool hasAppeared = mHasAppeared;
    bool isGrounded = isOnGround();
    if (!isGrounded || (u8)mStateMachine.mState == cState_Valley) {
        s32 actorId2 = getActorId();
        if (actorId2 == cActorId_MojPushPullLowralStatue) {
            if (mCurrentRoom != 4 && !mHasAppeared) {
                mVelocity.y = 0.0f;
                goto L79;
            }
            if ((s32)mStateMachine.mTimer > 1) mHasAppeared = true;
        }
        f32 fallSpeed = mVelocity.y - 0.1f;
        if (fallSpeed < -0.35f) fallSpeed = -0.35f;
        mVelocity.y = fallSpeed;
    } else {
        mVelocity.y = -0.00001f;
    }
L79:;
    updateMove();
    f32 x15 = mPosition.x;
    y = mPosition.y;
    f32 z = mPosition.z;
    f32 topY = y + getShapeHalfSize(0, 1) * 2.0f;
    sead::Vector3f* topPosition = &mTopShape->mPosition;
    topPosition->x = x15;
    topPosition->y = topY;
    topPosition->z = z;
    mTopBody->update();
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    correction.x = sead::Vector3f::zero.x;
    correction.y = y2;
    correction.z = z2;
    s32 hasCollided = moveAndCollide(&correction, &mSweepOffset, 0xDDF, mSweepRadius);
    if (hasCollided != 0 && (u8)mStateMachine.mState != cState_Valley) {
        f32 correctionY = correction.y;
        if (correctionY != 0.0f) mPosition.y += correctionY;
    }
    if (!hasAppeared && mHasAppeared) mIsFallSoundPending = true;
    if (!mIsFalling) {
        bool isGroundedNow = isOnGround();
        if (!isGroundedNow) {
            f32 groundHeight = findGroundHeight(&mPosition, -1, 0.0f, 10.0f);
            f32 y4 = mPosition.y;
            if (y4 - groundHeight > 1.0f && mPrevPosition.y - y4 > 0.1f && !isWithoutGround(&mPosition)) {
                mIsFalling = true;
                goto LC6;
            }
        }
        if (!mIsFalling) goto LD9;
    }
LC6:;
    hasLanded = isOnGround();
    if (hasLanded) {
        mIsFalling = false;
        xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
        if (effects) xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)handle, effects, "Land");
        playSE(sead::SafeString("SE_PushPullStatue_LAND"), NULL);
    }
LD9:;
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

void MojPushPull::executeMove()
{
    s32 releasesPlayer;
    if (isHeldByPlayer() && isPlayerHeightWrong()) {
        releasesPlayer = 1;
    } else {
        releasesPlayer = 0;
    }
    mReleasesPlayer = releasesPlayer;
    if (!isAtTarget()) {
        if (isMoveBlocked() && !isWithoutGround(&mPosition)) mStateMachine.change(cState_Revert);
    } else {
        mStateMachine.change(cState_Wait);
    }
}

void MojPushPull::executeWait()
{
    if (isHeldByPlayer() && isPlayerHeightWrong()) {
        mReleasesPlayer = true;
    } else {
        mReleasesPlayer = false;
    }
    if (!isOnGround()) {
        if (isWithoutGround(&mPosition)) goto L28;
    } else {
        if (touchesValley()) goto L28;
        if ((mContactFlags.mFlags & 128) != 0) {
            u8 groundMaterial = mGroundMaterial;
            if (groundMaterial == 0xB || groundMaterial == 6 || groundMaterial == 0xC) goto L28;
        }
    }
    if (!isHeldByPlayer() || !PushPullActor::isPlayerPushingOrPulling()) return;
    setTargetFromPlayer();
    if (canMoveTo(&mTargetPosition)) {
        mStateMachine.change(cState_Move);
        return;
    }
    mReleasesPlayer = true;
    mTargetPosition = mPrevTargetPosition;
    return;
L28:;
    s32 actorId = getActorId();
    if (actorId != cActorId_MojPushPullLowralStatue || mCurrentRoom == 0) mStateMachine.change(cState_Valley);
}

MojPushPull::MojPushPull(ActorParam* param)
    : PushPullActor(param),
      mModel(NULL),
      mAnimator(NULL),
      mShadow(createShadow(0)),
      mTopBody(new CollisionBody()),
      mTopShape(createShape(1)),
      mCurrentRoom(0),
      mHitCooldown(0),
      mIsFalling(false),
      mHasAppeared(false),
      mIsFallSoundPending(false),
      mIsFallSoundPlayed(false),
      mHitDelegate(this, &MojPushPull::onHit),
      mBodyDelegate(this, &MojPushPull::onBodyContact),
      mOwnSweepDelegate(this, &MojPushPull::onSweepContact)
{

    mModel = createModel(1, 0, 0, true, 0, 0);
    mAnimator = new Animator(1, sEmptyString, 1);
    mAnimator->loadResource(0, "Gimos", mProfile->mModelResources[0]);
    mAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 10, false);
    mAnimator->play(&request);
    AnimTrack* track = mAnimator->mTracks;
    if (track->mFrame != 1.0f) {
        track->mFrame = 1.0f;
        track->mIsFrameSet = true;
    }
    mAnimator->apply(mModel, 0);

    createShapes(0);
    createCollisionBody();
    mBodyShape->mAttribute = 0xA4;

    // Another body on top.
    sead::Vector3f topPosition = mPosition;
    topPosition.y += getShapeHalfSize(0, 1) * 2.0f;
    mTopShape->mPosition = topPosition;
    mTopShape->mAttribute = 0xA4;
    mTopShape->update();
    mTopBody->mShape = mTopShape;
    mTopBody->update();
    s32 ownerId = mId;
    mTopBody->setOwner(&ownerId);
    mTopBody->mRoom = param->mRoom;
    sCollisionMgr->addBody(mTopBody, 2);

    mMoveSpeed = 0.04f;
    mMinFacingDot = 0.7f;
    mMaxAxisAngle = sMojPushPullMaxAxisAngle;
    mHeightTolerance = 0.1f;
    mContactDelegate = (ContactDelegate*)&mBodyDelegate;
    mSweepDelegate = (ContactDelegate*)&mOwnSweepDelegate;
    if (getActorId() == cActorId_MojPushPullLowralStatue && sMapMgr != NULL) mCurrentRoom = sMapMgr->getCurrentRoom();
    mContactOptions |= 1;

    mStateMachine.initialize(this, 6);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojPushPull::enterWait, &MojPushPull::executeWait, &MojPushPull::exitWait);
    mStateMachine.registerState(cState_Move, "cState_Move", &MojPushPull::enterMove, &MojPushPull::executeMove, NULL);
    mStateMachine.registerState(cState_Revert, "cState_Revert", &MojPushPull::enterRevert, &MojPushPull::executeRevert, NULL);
    mStateMachine.registerState(cState_Valley, "cState_Valley", &MojPushPull::enterValley, &MojPushPull::executeValley, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &MojPushPull::enterAppear, &MojPushPull::executeAppear, NULL);
    mStateMachine.registerState(cState_Slope, "cState_Slope", &MojPushPull::enterSlope, &MojPushPull::executeSlope, NULL);
    mStateMachine.change(cState_Wait);

    mModel->mFlags |= 0x40000000;
    makeRotation(&mModel->mMatrix, 0, mAngle, 0);
    mModel->mFlags |= 0x40000000;
    mModel->mMatrix.m[0][3] = mPosition.x;
    mModel->mMatrix.m[1][3] = mPosition.y;
    mModel->mMatrix.m[2][3] = mPosition.z;
    mModel->updateMatrix();
    mShadow->setPosition(&mPosition);
}

MojPushPull::~MojPushPull()
{

}

void PushPullActor::getNextPosition(sead::Vector3f* outPosition, s32 direction, f32 distance)
{
    f32 nextZ;
    f32 nextX;
    sead::Vector3f* movePosition = getMovePosition();
    f32 x = movePosition->x;
    f32 y = movePosition->y;
    f32 z = movePosition->z;
    outPosition->z = z;
    outPosition->x = x;
    outPosition->y = y;
    if (direction != 0) {
        if (direction == 1) {
            nextX = x + distance;
        } else {
            if (direction == 2) {
                nextZ = z - distance;
                goto L1F;
            }
            if (direction != 3) return;
            nextX = x - distance;
        }
        outPosition->x = nextX;
        return;
    }
    nextZ = z + distance;
L1F:;
    outPosition->z = nextZ;
}

f32 PushPullActor::findGroundHeight(sead::Vector3f* position, s32 mask, f32 above, f32 below)
{
    sead::Vector3f start;
    sead::Vector3f end;
    f32 groundHeight_;
    MapMgr* sMapMgr2 = sMapMgr;
    if (!sMapMgr2) {
        groundHeight_ = position->y;
    } else {
        f32 y2 = position->y;
        f32 z = position->z;
        start.x = position->x;
        start.y = y2;
        start.z = z;
        start.y = y2 + above;
        f32 y3 = position->y;
        f32 z2 = position->z;
        end.x = position->x;
        end.y = y3;
        end.z = z2;
        end.y = y3 - below;
        groundHeight_ = sMapMgr2->getGroundHeight(&start, &end, mask);
    }
    return groundHeight_;
}

bool PushPullActor::isPlayerPushingOrPulling()
{
    bool v2;
    if (!sPlayerMgr->isPushing()) {
        v2 = sPlayerMgr->isPullStarting();
        if (!v2) return v2;
    }
    v2 = true;
    return v2;
}

void PushPullActor::getHoldPosition(sead::Vector3f* outPosition, s32* outAngle)
{
    sead::Vector3f holdOffset;
    sead::Vector3f playerOffset;
    sead::Vector3f vector;
    sead::Vector3f* vector3f = Actor::getPlayerPosition();
    vector.setSub(*vector3f, *getMovePosition());
    playerOffset = vector;
    s32 side = (u32)(angleOf(playerOffset) + 0x20000000) >> 0x1E << 0x1E;
    makeVector(&holdOffset, side, 1.0f);
    holdOffset.y = 0.0f;
    outPosition->setAdd(*getMovePosition(), holdOffset);
    *outAngle = side + (s32)(s32)0x80000000;
}

bool PushPullActor::isPlayerHeightWrong()
{
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 playerY = playerPosition->y;
    sead::Vector3f* movePosition = getMovePosition();
    f32 ownY = movePosition->y;
    f32 heightTolerance = mHeightTolerance;
    return !(ownY + heightTolerance < playerY) && !(ownY - heightTolerance > playerY) ? 0 : 1;
}

bool MojPushPull::isPushHeightWrong(f32 groundHeight, f32 height, f32 tolerance)
{
    return isHigher(groundHeight, height, tolerance);
}

s32 MojPushPull::getAction(ActionInfo* info)
{
    sead::Vector3f middlePosition;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f holdPosition;
    sead::Vector3f vector;
    s32 holdAngle;
    f32 heightDiff = mPosition.y - mPrevPosition.y;
    f32 heightTolerance = mHeightTolerance;
    if (!(heightDiff > 0.0f)) heightDiff = -heightDiff;
    if (!(heightDiff > heightTolerance) && (u8)mStateMachine.mState != cState_Slope && !isPlayerHeightWrong()) {
        holdAngle = 0;
        getHoldPosition(&holdPosition, &holdAngle);
        if (!isHeightDifferent(getGroundHeight(&holdPosition, -1), mPosition.y, mHeightTolerance)) {
            if (sStageMgr->mLocation.mCourse == cCourse_DungeonSand) {
                vector.setMul(mPosition, 0.4f);
                vector2 = vector;
                vector4.setMul(holdPosition, 0.6f);
                vector3 = vector4;
                middlePosition.setAdd(vector2, vector3);
                if (isHeightDifferent(getGroundHeight(&middlePosition, -1), mPosition.y, mHeightTolerance)) return 0;
            }
            return PushPullActor::getAction(info);
        }
    }
    return 0;
}
