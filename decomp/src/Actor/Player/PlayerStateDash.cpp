#include "Actor/Player/PlayerStateDash.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerActionKind.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerPart.hpp"
#include "Actor/Player/PlayerStateChange.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Collision/GroundContact.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/Material.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Input/ControllerBase.hpp"
#include "Math/Angle.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern s32 data_006A33A0;
extern s32 data_006A33A4;
extern u8 data_006A33A8[];

void PlayerStateDash::enter(PlayerStateChange* change)
{
    sead::Vector3f pushBack;
    sead::Vector3f* position;
    s32 swordDamage;
    Course course;
    Course currentCourse;
    s32 v7;
    sead::Vector3f* velocity2;
    f32 x;
    sead::Vector3f* velocity;
    s32 v = 1;
    switch (change->mState - 0x44) {
    case 0:
        mHitCollider.mIsEnabled = false;
        v = (u32)(degToAngle(22.5f) + *mAngle) >> 0x1D << 0x1D;
        mTargetAngle = v;
        break;
    case 1:
        mHitCollider.mIsEnabled = v;
        mStateMgr->holdSword();
        mStateMgr->mIsSwordPutAway = false;
        sCollisionMgr->addGlobalCollider(&mHitCollider, 9);
        mHitCollider.mUserData = 0x30000000 | mPlayer->mItems.getSwordKind() << 0x1A;
        mStuckFrames = 0;
        position = mPosition;
        mPrevPosition.x = position->x;
        mPrevPosition.y = position->y;
        mPrevPosition.z = position->z;
        swordDamage = (mPlayer->mItems.getSwordKind() + 1) * 4;
        course = sStageMgr->mLocation.mCourse;
        currentCourse = course;
        v7 = 7;
        if (currentCourse != v7) {
            currentCourse = course;
            v7 = 0x25;
        }
        if (currentCourse == v7) swordDamage = (u32)swordDamage >> 1;
        mHitCollider.mAttr.mDamage = swordDamage;
        return;
    case 2:
        mHitCollider.mIsEnabled = false;
        mModel->setFace(2);
        velocity = mVelocity;
        velocity->x = 0.0f;
        velocity->y = 0.0f;
        velocity->z = 0.0f;
        mGroundHeight = mPosition->y;
        makeVector(&pushBack, *mAngle + (s32)(s32)0x80000000, 0.08f);
        pushBack.y = 0.0f;
        velocity2 = mVelocity;
        velocity2->setAdd(*velocity2, pushBack);
        limitLength(mVelocity, 0.11f);
        mBounceVelocity = mVelocity->y + 0.45f;
        mBounceHeight = mGroundHeight;
        mMover->mGripRate = 0.0f;
        sCameraMgr->shake(7);
        sSoundMgr->playSystemSE("SE_PL_HIT_WALL", NULL);
        sSoundMgr->playRandomVoice("SE_PV_DAMAGE", NULL);
        return;
    case 3:
        mModel->setFace(0);
        return;
    case 4:
        sCameraMgr->shake(7);
        sSoundMgr->playSystemSE("SE_PL_HIT_WALL", NULL);
        sSoundMgr->playRandomVoice("SE_PV_DAMAGE", NULL);
        mModel->setFace(2);
        return;
    case 5:
        mIsBrakeSoundOn = v;
        return;
    default:
        break;
    }
}

void PlayerStateDash::onEventCalc(Event* event)
{
    if ((u16)mNextState != 0x5F) return;
    sSoundMgr->stopSndObjs(0);
    sSoundMgr->updatePlayer();
}

// Checks the ceiling above the head and the ground behind the player while they are thrown back.
bool PlayerStateDash::checkBounceContact()
{
    s32 sphereQuery[15];
    s32 correction[3];
    s32 query[11];
    s32 end[3];
    sead::Vector3f behindPosition;
    s32 start[3];
    sead::Vector3f behindOffset;
    f32 x = 0.0f;
    field<f32>(correction, 0x0) = x;
    field<f32>(correction, 0x4) = x;
    field<f32>(correction, 0x8) = x;
    sead::Matrix34f* headMatrix = mPlayer->mModel->getHeadMatrix();
    s32 headX = bits(headMatrix->m[0][3]);
    field<s32>(end, 0x0) = headX;
    f32 headY = headMatrix->m[1][3];
    field<f32>(end, 0x4) = headY;
    f32 endHeight = headY + 0.5f;
    field<s32>(end, 0x8) = bits(headMatrix->m[2][3]);
    field<f32>(end, 0x4) = endHeight;
    s32 v = field<s32>(end, 0x8);
    field<s32>(start, 0x0) = headX;
    field<f32>(start, 0x4) = endHeight;
    field<s32>(start, 0x8) = v;
    field<f32>(start, 0x4) = endHeight - 0.2f;
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x14) = 0xFF;
    field<s32>(query, 0x4) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x18) = 0;
    field<s32>(query, 0x1C) = 0;
    field<s32>(query, 0x20) = 0;
    field<f32>(query, 0x24) = x;
    field<u8>(query, 0x28) = 0;
    field<u8>(query, 0x29) = 1;
    memcpy(sphereQuery, query, 0x2A);
    field<f32>(sphereQuery, 0x2C) = 0.4f;
    copy<3>((void*)((s32)sphereQuery + 0x30), (void*)&sead::Vector3f::zero);
    field<s32>(sphereQuery, 0x20) = (s32)start;
    field<s32>(sphereQuery, 0x1C) = (s32)end;
    field<s32>(sphereQuery, 0x4) = (s32)&mHitDelegate;
    field<s32>(sphereQuery, 0x0) = (s32)correction;
    field<s32>(sphereQuery, 0xC) = mPlayer->mId;
    field<s32>(sphereQuery, 0x14) = 0x18;
    if (sCollisionMgr->checkSphere((SphereSweepQuery*)sphereQuery, 0xFF, 2.0f, 4.0f)) {
        f32 bounceVelocity = mBounceVelocity;
        f32 newBounceHeight = mBounceHeight + field<f32>(correction, 0x4);
        mBounceHeight = newBounceHeight;
        if (!(bounceVelocity > x)) x = bounceVelocity;
        mBounceVelocity = x;
        mPlayer->mModelOffsetY = newBounceHeight - mGroundHeight;
        return true;
    }
    behindPosition = *mPosition;
    makeVector(&behindOffset, *mAngle + (s32)(s32)0x80000000, 1.0f);
    behindOffset.y = x;
    behindPosition.setAdd(behindPosition, behindOffset);
    f32 heightAboveGround = mBounceHeight - mGroundHeight;
    behindPosition.y += heightAboveGround;
    if (heightAboveGround > 0.2f && !mPlayer->hasNoGround(&behindPosition, true, heightAboveGround - 0.2f) && mBounceVelocity > x) {
        mBounceVelocity = x;
        mVelocity->x = x;
        mVelocity->z = x;
    }
    return false;
}

bool PlayerStateDash::onHit(ContactInfo* contact)
{
    s32 isHeadHit;
    f32 x;
    if (contact->mNormal.x * 0.0f + contact->mNormal.y * -1.0f + contact->mNormal.z * 0.0f <= -0.05f) {
        isHeadHit = 0;
    } else {
        f32 otherId = flt(contact->mOtherId);
        u16 attribute = contact->mAttribute;
        GroundContact* groundContact = &mMover->mGround;
        groundContact->mCodes = lsl(1, attribute & 0x1F);
        (f32&)groundContact->mActorId = otherId;
        groundContact->mMaterial = (Material)((u32)(attribute & 0x7E0) >> 5);
        sSoundMgr->playHitHeadSound();
        isHeadHit = 1;
    }
    return isHeadHit;
}

void PlayerStateDash::execute(PlayerStateId state, bool isInEvent)
{
    s32 b88[21];
    PlayerMover* mover2;
    u8 flags2;
    sead::Vector3f* moveInput2;
    f32 x;
    bool isFalling;
    f32 gravity5;
    sead::Vector3f* velocity2;
    f32 hitY;
    f32 hitZ;
    sead::Matrix34f* headMatrix;
    bool isDashHeld;
    bool isMovingIntoLedge;
    sead::Vector3f* position;
    PlayerMover* mover3;
    f32 moveX;
    f32 moveZ;
    f32 minMove;
    sead::Vector3f* position2;
    f32 gravity8;
    sead::Vector3f* velocity4;
    PlayerMover* mover4;
    PlayerMover* mover5;
    bool hasFlippers;
    PlayerObject* player2;
    bool isFalling3;
    s32 nextState;
    PlayerStateMgr* stateMgr;
    bool canEnterWall;
    bool isFalling4;
    sead::Vector3f* velocity5;
    f32 velocityX;
    f32 velocityZ;
    f32 speed;
    bool isFalling2;
    PlayerMover* mover;
    u8 flags;
    switch (state - 0x44) {
    case 0:
        approach(mAngle, mTargetAngle, 0.2f);
        isFalling = checkFall();
        if (isFalling) return;
        isDashHeld = mInput->isDashHeld();
        if (!isDashHeld) {
            changeState((PlayerStateId)(mInput->mStickPower > 0.0f ? 1 : 0));
            return;
        }
        sSoundMgr->playPlayerSE("SE_PL_DASH", NULL);
        sSoundMgr->playPlayerSE("SE_PL_DASH_WAIT", NULL);
        if ((u32)mStateMgr->mStateTimer < 0x1E) return;
        *mAngle = mTargetAngle;
        changeState(cPlayerState_DashShot);
        return;
    case 1:
        isFalling2 = checkFall();
        if (isFalling2) return;
        if (sEventMgr->mCurrent) {
            sead::Vector3f* velocity3 = mVelocity;
            velocity3->x = 0.0f;
            velocity3->y = 0.0f;
            velocity3->z = 0.0f;
            changeState(cPlayerState_Wait);
            return;
        }
        mover = mMover;
        flags = mover->mGround.mFlags;
        if ((flags & 1) == 0) {
            if ((flags & 8) != 0) {
                mover->mIgnoresMaterial = 1 ^ 1;
                mover2 = mMover;
                flags2 = mover2->mGround.mFlags;
                if ((flags2 & 1) != 0) goto L72;
            } else {
                bool countsAsOnGround = mover->mCountsAsOnGround;
                if (!countsAsOnGround) {
                    mover->mIgnoresMaterial = countsAsOnGround ^ 1;
                    mover2 = mMover;
                    flags2 = mover2->mGround.mFlags;
                    if ((flags2 & 1) != 0) goto L72;
                } else {
                    mover->mIgnoresMaterial = 1 ^ 1;
                    mover2 = mMover;
                    flags2 = mover2->mGround.mFlags;
                    if ((flags2 & 1) != 0) goto L72;
                }
            }
        } else {
            mover->mIgnoresMaterial = 1 ^ 1;
            mover2 = mMover;
            flags2 = mover2->mGround.mFlags;
            if ((flags2 & 1) != 0) goto L72;
        }
        if ((flags2 & 8) == 0 && !mover2->mCountsAsOnGround) {
            PlayerObject* player = mPlayer;
            bool hasNoGround = player->hasNoGround(&player->mPosition, false, 1.5f);
            if (!hasNoGround) goto LDC;
            makeVector((sead::Vector3f*)((s32)b88 + 8), *mAngle + 0x40000000, 0.2f);
            field<f32>(b88, 0xC) = 0.0f;
            ((sead::Vector3f*)((s32)b88 + 0x3C))->setAdd(*mPosition, *(sead::Vector3f*)((s32)b88 + 8));
            copy<3>((void*)((s32)b88 + 0x14), (void*)((s32)b88 + 0x3C));
            ((sead::Vector3f*)((s32)b88 + 0x3C))->setSub(*mPosition, *(sead::Vector3f*)((s32)b88 + 8));
            copy<3>((void*)((s32)b88 + 0x30), (void*)((s32)b88 + 0x3C));
            bool hasNoGroundRight = mPlayer->hasNoGround((sead::Vector3f*)((s32)b88 + 0x14), false, 1.5f);
            if (!hasNoGroundRight || !mPlayer->hasNoGround((sead::Vector3f*)((s32)b88 + 0x30), false, 1.5f)) goto LDC;
            sead::Vector3f* moveInput = mMoveInput;
            moveInput->x = 0.0f;
            moveInput->y = 0.0f;
            moveInput->z = 0.0f;
            f32 gravity2 = mMover->getGravity();
            sead::Vector3f* velocity = mVelocity;
            velocity->y = velocity->y - gravity2 * 4.0f;
            mMover->mIgnoresMaterial = false;
            changeState(cPlayerState_Landing);
            return;
        }
    L72:;
        makeVector((sead::Vector3f*)((s32)b88 + 0x14), *mAngle, 0.125f);
        field<f32>(b88, 0x18) = 0.0f;
        moveInput2 = mMoveInput;
        ((sead::Vector3f*)((s32)b88 + 0x30))->setMul(*(sead::Vector3f*)((s32)b88 + 0x14), 2.25f);
        copy<3>((void*)((s32)b88 + 8), (void*)((s32)b88 + 0x30));
        moveInput2->setAdd(*moveInput2, *(sead::Vector3f*)((s32)b88 + 8));
    LDC:;
        gravity5 = mMover->getGravity();
        velocity2 = mVelocity;
        velocity2->y = velocity2->y - gravity5 * 2.0f;
        headMatrix = mModel->getHeadMatrix();
        field<s32>(b88, 0x30) = bits(headMatrix->m[0][3]);
        field<s32>(b88, 0x34) = bits(headMatrix->m[1][3]);
        field<s32>(b88, 0x38) = bits(headMatrix->m[2][3]);
        field<s32>(b88, 0x34) = bits(mPosition->y);
        makeVector((sead::Vector3f*)((s32)b88 + 0x3C), *mAngle, 0.7f);
        field<f32>(b88, 0x40) = 0.0f;
        ((sead::Vector3f*)((s32)b88 + 0x48))->setAdd(*mPosition, *(sead::Vector3f*)((s32)b88 + 0x30));
        copy<3>((void*)((s32)b88 + 0x18), (void*)((s32)b88 + 0x48));
        ((sead::Vector3f*)((s32)b88 + 0x48))->setDiv(*(sead::Vector3f*)((s32)b88 + 0x18), 2.0f);
        copy<3>((void*)((s32)b88 + 0xC), (void*)((s32)b88 + 0x48));
        ((sead::Vector3f*)((s32)b88 + 0x48))->setAdd(*(sead::Vector3f*)((s32)b88 + 0x3C), *(sead::Vector3f*)((s32)b88 + 0xC));
        hitY = field<f32>(b88, 0x4C);
        hitZ = field<f32>(b88, 0x50);
        mHitShape.mPosition.x = field<f32>(b88, 0x48);
        mHitShape.mPosition.y = hitY;
        mHitShape.mPosition.z = hitZ;
        mHitShape.mPosition.y = hitY + 0.25f;
        mHitShape.mSize.x = 1.2f;
        mHitShape.mSize.y = 0.5f;
        mHitShape.mSize.z = 1.2f;
        mHitShape.update();
        if ((u32)mStateMgr->mStateTimer > 0xA) {
            sead::ControllerBase* pad = mInput->mPad;
            f32 stickX = pad->mLeftStick.x;
            f32 stickZ = -pad->mLeftStick.y;
            makeVector((sead::Vector3f*)((s32)b88 + 16), *mAngle, 1.0f);
            field<f32>(b88, 0x14) = 0.0f;
            if (0.0f > stickX * field<f32>(b88, 0x10) + 0.0f * 0.0f + stickZ * field<f32>(b88, 0x18) && __builtin_sqrtf(stickX * stickX + 0.0f * 0.0f + stickZ * stickZ) > 0.9f) {
                mMover->mGripRate = 0.175f;
                changeState(cPlayerState_DashBrake);
                return;
            }
        }
        if ((u32)mStateMgr->mStateTimer >= 5 && (mMover->isDashStopped() || mStuckFrames > 1)) {
            sead::Vector3f* moveInput4 = mMoveInput;
            moveInput4->x = 0.0f;
            moveInput4->y = 0.0f;
            moveInput4->z = 0.0f;
            changeState(cPlayerState_DashBreak);
            sCollisionMgr->removeCollider(&mHitCollider);
            return;
        }
        isMovingIntoLedge = mMover->isMovingIntoLedge(0.8f);
        if (isMovingIntoLedge && mMover->getLedgeJumpAngle(mAngle)) {
            sead::Vector3f* moveInput3 = mMoveInput;
            moveInput3->x = 0.0f;
            moveInput3->y = 0.0f;
            moveInput3->z = 0.0f;
            changeState(cPlayerState_Jump);
            return;
        }
        position = mPosition;
        mover3 = mMover;
        moveX = position->x - mPrevPosition.x;
        moveZ = position->z - mPrevPosition.z;
        minMove = (mover3->mGround.mCodes & 2) != 0 && mover3->mGround.mMaterial == cMaterial_Ice ? 0.025f : 0.075f;
        if (__builtin_sqrtf(moveX * moveX + moveZ * moveZ) < minMove) {
            u8 flags3 = mover3->mGround.mFlags;
            if ((flags3 & 1) != 0 || (flags3 & 8) != 0 || mover3->mCountsAsOnGround) {
                mStuckFrames++;
                goto L194;
            }
        }
        mStuckFrames = 0;
    L194:;
        position2 = mPosition;
        mPrevPosition.x = position2->x;
        mPrevPosition.y = position2->y;
        mPrevPosition.z = position2->z;
        sSoundMgr->playPlayerSE("SE_PL_DASH", NULL);
        sSoundMgr->playPlayerSE("SE_PL_DASH_FOOTSTEPS", NULL);
        return;
    case 2:
        mModel->mTiltRate = 0.75f;
        mMover->mGripRate = 0.0f;
        gravity8 = mMover->getGravity();
        velocity4 = mVelocity;
        velocity4->y -= gravity8;
        if ((u32)mStateMgr->mStateTimer <= 5 || !(mGroundHeight > mBounceHeight)) {
            checkBounceContact();
            f32 gravity11 = mMover->getGravity();
            f32 newBounceVelocity = mBounceVelocity - gravity11;
            mBounceVelocity = newBounceVelocity;
            f32 newBounceHeight = mBounceHeight + newBounceVelocity;
            mBounceHeight = newBounceHeight;
            mPlayer->mModelOffsetY = newBounceHeight - mGroundHeight;
            f32 scaleRate = 0.39999998f * (mBounceHeight - mGroundHeight - 0.0f) / 5.0f + 1.0f;
            if (scaleRate < 1.0f) scaleRate = 1.0f;
            mModel->mScaleRate = scaleRate;
            return;
        }
        mover4 = mMover;
        mover4->mHasExtraCheck = false;
        mover4->mExtraCheckHeight = 0.0f;
        mover4->mExtraCheckScale = 1.0f;
        mMover->mIsJumping = false;
        mPlayer->mModelOffsetY = 0.0f;
        mover5 = mMover;
        if ((mover5->mGround.mCodes & 128) == 0 || mover5->mGround.mMaterial != cMaterial_Water) {
            PlayerObject* player3 = mPlayer;
            if (!player3->mEventPlayer.mEffects) {
                mEffect.mEvent = NULL;
                mEffect.mId = 0;
            } else {
                xlink::EventELink* event2 = mEffect.mEvent;
                if (event2 && event2->mId == mEffect.mId) event2->fade();
                xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)b88 + 8), player3->mEventPlayer.mEffects, "Land");
                copy<2>(&mEffect, (void*)((s32)b88 + 8));
            }
            mModel->mTiltRate = 1.0f;
            mModel->mScaleRate = 1.0f;
            changeState((PlayerStateId)(mInput->mStickPower > 0.0f ? 1 : 0));
            sSoundMgr->playLandingSound();
            return;
        }
        hasFlippers = mPlayer->hasFlippers();
        if (!hasFlippers) {
            changeState(cPlayerState_DamageDrown);
            return;
        }
        player2 = mPlayer;
        if (!player2->mEventPlayer.mEffects) {
            mEffect.mEvent = NULL;
            mEffect.mId = 0;
        } else {
            xlink::EventELink* event = mEffect.mEvent;
            if (event && event->mId == mEffect.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)b88 + 8), player2->mEventPlayer.mEffects, "Plop");
            copy<2>(&mEffect, (void*)((s32)b88 + 8));
        }
        mModel->mTiltRate = 1.0f;
        mModel->mScaleRate = 1.0f;
        changeState(cPlayerState_SwimWait);
        return;
    case 3:
        isFalling3 = checkFall();
        if (isFalling3 || !mModel->mUpperAnim.isFinished()) return;
        mModel->mTiltRate = 1.0f;
        if (mInput->mStickPower > 0.0f) goto L267;
        break;
    case 4:
        mVelocity->y = 0.0f;
        mMover->mIsBodyCheckEnabled = false;
        mModel->mTiltRate = 0.0f;
        stateMgr = mStateMgr;
        if ((u32)stateMgr->mStateTimer <= 0xF) return;
        canEnterWall = mPlayer->canEnterWall(true);
        if (canEnterWall) stateMgr->mAction.mKind = cPlayerAction_EnterWall;
        if ((s32)(mInput->mPad->mPadTrig & 1) != 0 && stateMgr->mAction.mKind == cPlayerAction_EnterWall && mPlayer->enterOrLeaveWall(false, false)) {
            sCameraMgr->mCamera->release();
            mModel->mTiltRate = 1.0f;
            return;
        }
        if (mStateMgr->mStateTimer != 0x2D) return;
        sCameraMgr->mCamera->release();
        mModel->mTiltRate = 1.0f;
        if (mInput->mStickPower > 0.0f) goto L267;
        break;
    case 5:
        isFalling4 = checkFall();
        if (isFalling4) return;
        velocity5 = mVelocity;
        velocityX = velocity5->x;
        velocityZ = velocity5->z;
        speed = __builtin_sqrtf(velocityX * velocityX + 0.0f * 0.0f + velocityZ * velocityZ);
        if (speed < 0.03f && 0.0f < mInput->mStickPower) {
            changeState(cPlayerState_DashStagger);
            return;
        }
        if (speed >= 0.02f) {
            mMover->mGripRate = 0.175f;
            if (mIsBrakeSoundOn) {
                if ((u32)mStateMgr->mStateTimer > 0xA) {
                    PlayerMover* mover6 = mMover;
                    u8 flags4 = mover6->mGround.mFlags;
                    if ((flags4 & 1) == 0 && (flags4 & 8) == 0 && !mover6->mCountsAsOnGround) goto L2EE;
                }
                sSoundMgr->playPlayerSE("SE_PL_DASH_BRAKE", NULL);
                return;
            }
        L2EE:;
            mIsBrakeSoundOn = false;
            return;
        }
        if (mInput->mStickPower > 0.0f) goto L267;
        break;
    default:
        return;
    }
    nextState = 0;
    goto L26A;
L267:;
    nextState = 1;
L26A:;
    changeState((PlayerStateId)nextState);
    return;
}

PlayerStateDash::PlayerStateDash(PlayerStateArg* arg)
    : PlayerState(arg)
{
    s32 b20[1];
    f32 x;
    mSword = mPlayer->mParts[0];
    mHitJoint = -1;
    sead::Vector3f* position = mPosition;
    mGroundHeight = position->y;
    mBounceVelocity = 0.0f;
    mBounceHeight = position->y;
    mHitShape.mPosition.x = 0.0f;
    mHitShape.mPosition.y = 0.0f;
    mHitShape.mPosition.z = 0.0f;
    mHitShape.mPrevPosition.x = 0.0f;
    mHitShape.mPrevPosition.y = 0.0f;
    mHitShape.mPrevPosition.z = 0.0f;
    mHitShape.mLastPosition.x = 0.0f;
    mHitShape.mLastPosition.y = 0.0f;
    mHitShape.mLastPosition.z = 0.0f;
    field<s32>(b20, 0x0) = 0;
    mHitShape.mAttribute = field<u16>(b20, 0x0);
    mHitShape.mFlags = 0;
    mHitShape.mIsPlaced = false;
    mHitShape.mMin.x = 3.40282347e38f;
    mHitShape.mMin.y = 3.40282347e38f;
    mHitShape.mMin.z = 3.40282347e38f;
    mHitShape.mMax.x = -3.40282347e38f;
    mHitShape.mMax.y = -3.40282347e38f;
    mHitShape.mMax.z = -3.40282347e38f;
    mHitShape.unk4C = 0;
    mHitShape.unk50 = 0;
    mHitShape.mType = cCollisionShapeType_Cylinder;
    mHitShape.mRadius = 1.0f;
    mHitShape.mHalfHeight = 1.0f;
    mEffect.mEvent = NULL;
    mHitDelegate.mOwner = NULL;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_006A33A8);
    mStuckFrames = 0;
    mPrevPosition = *mPosition;
    mIsBrakeSoundOn = false;
    mHitShape.mFlags |= 8;
    sead::Vector3f* position2 = mPosition;
    mHitShape.mPosition.x = position2->x;
    mHitShape.mPosition.y = position2->y;
    mHitShape.mPosition.z = position2->z;
    mHitShape.mSize.x = 0.0f;
    mHitShape.mSize.y = 0.0f;
    mHitShape.mSize.z = 0.0f;
    mHitCollider.mShape = &mHitShape;
    mHitCollider.mAttr.mHitKind = cHitKind_Sword;
    mHitCollider.mAttr.mDamageKind = 0;
    mHitCollider.mAttr.mDamage = 0;
    mHitShape.update();
    mHitCollider.mIsEnabled = false;
    mHitJoint = mSword->mModel->findJoint("Hit");
    s32 v4 = data_006A33A0;
    s32 v5 = data_006A33A4;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v4;
    mHitDelegate.mFunction[1] = v5;
}

PlayerStateDash::~PlayerStateDash()
{
    PlayerMover* mover = mMover;
    mover->mHasExtraCheck = false;
    mover->mExtraCheckHeight = 0.0f;
    mover->mExtraCheckScale = 1.0f;
    mMover->mIsJumping = false;
    mPlayer->mModelOffsetY = 0.0f;
}

void SoundMgr::stopSndObjs(s32 fadeFrames)
{
    mSndObjPool->stopSE(fadeFrames);
}

void SoundMgr::updatePlayer()
{
    mPlayer->update();
}

s32 PlayerStateDash::getCameraTarget(sead::Vector3f* outPosition)
{
    s16 state = mStateMgr->mState;
    if (state != 0x45) {
        if (state == 0x46) {
            sead::Vector3f* position = mPosition;
            if (position->y > mGroundHeight) {
                outPosition->x = position->x;
                outPosition->y = position->y;
                outPosition->z = position->z;
                outPosition->y = mGroundHeight;
                return 0;
            }
        } else if (state == 0x49) {
            goto L19;
        }
        return PlayerState::getCameraTarget(outPosition);
    }
L19:;
    sead::Vector3f* position2 = mPosition;
    outPosition->x = position2->x;
    outPosition->y = position2->y;
    outPosition->z = position2->z;
    return 4;
}

bool PlayerInput::isDashHeld()
{
    return (mPad->mPadHold & 0x2000) >> 0xD;
}

bool PlayerMover::isMovingIntoLedge(f32 rate)
{
    u8 flags = mGround.mFlags;
    if ((flags & 1) != 0 || (flags & 8) != 0) {
        if (!(0.0f > rate)) {
            if (mLedgeContact == 0.0f) return false;
            sead::Vector3f* velocity = mVelocity;
            f32 x = velocity->x;
            f32 y = velocity->y;
            f32 z = velocity->z;
            if (__builtin_sqrtf(x * x + y * y + z * z) <= 0.048f) return false;
        }
        return true;
    }
    return false;
}

f32 PlayerMover::getGravity()
{
    u8 flags = mGround.mFlags;
    return ((flags & 1) == 0 || ((flags & 2) != 0 && (flags & 4) == 0) ? mGravityRate : 1.0f) * 0.025f;
}

bool PlayerMover::isDashStopped()
{
    bool stopsDash = mWalls.mStopsDash;
    if (stopsDash) stopsDash = true;
    return stopsDash;
}

bool PlayerMover::getLedgeJumpAngle(s32* angle)
{
    s32 b18;
    s32 v2;
    s32 angle2 = *angle;
    f32 x = mLedgeNormal.x;
    f32 z = mLedgeNormal.z;
    if (x != 0.0f || z != 0.0f) {
        s32 v = getAngle(x, z);
        b18 = v - angle2;
        if (0x638E38E3 > (u32)absAngle(&b18)) {
            v2 = 0;
            return v2;
        }
        angle2 = v + (s32)(s32)0x80000000;
    }
    v2 = 1;
    *angle = angle2;
    return v2;
}
