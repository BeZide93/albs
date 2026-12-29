#include "Actor/Player/PlayerStateTornade.hpp"

#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MojTileTornado.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjTornade.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerCameraTarget.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerMagic.hpp"
#include "Actor/Player/PlayerMagicUpdate.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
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
#include "Actor/Player/PlayerTornadeRod.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Collision/HitKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Input/ControllerBase.hpp"
#include "Math/Angle.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

// The player's whirlwind.
void ObjTornade::create(sead::Vector3f* position, s32 angle, bool isLarge)
{
    s32 param[177];
    s32 playerId = sPlayerMgr->getPlayerId();
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjTornade);
    f32 x = position->x;
    f32 y = position->y;
    f32 z = position->z;
    ((ActorParam*)param)->mAngleY = angle;
    ((ActorParam*)param)->mPosition.x = x;
    ((ActorParam*)param)->mPosition.y = y;
    ((ActorParam*)param)->mPosition.z = z;
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mFloatArg = isLarge ? 1.0f : 0.0f;
    ((ActorParam*)param)->mParentId = playerId;
    sActorMgr->spawn(((ActorParam*)param), 0);
}

void PlayerStateTornade::enter(PlayerStateChange* change)
{
    sead::Vector3f noVelocity2;
    PlayerCameraTarget* cameraTarget;
    s32 holdFrames;
    f32 x;
    PlayerStateMgr* stateMgr;
    sead::Vector3f* position2;
    mStateMgr->mCanPlayIdleAnim = false;
    sead::Vector3f* position = mPosition;
    mPrevHeight = position->y;
    switch (change->mState - 0x3A) {
    case 0:
        mIsCameraFixed = false;
        mTargetAngle = mInput->getStickAngle(*mAngle);
        break;
    case 1:
        mIsCameraFixed = true;
        mTornadePosition.x = position->x;
        mTornadePosition.y = position->y;
        mTornadePosition.z = position->z;
        position2 = mPosition;
        mCameraPosition.x = position2->x;
        mCameraPosition.y = position2->y;
        mCameraPosition.z = position2->z;
        *mAngle = mTargetAngle;
        mStartHeight = mPosition->y;
        mRod->playAttack();
        mVelocity->x = 0.0f;
        mVelocity->z = 0.0f;
        stateMgr = mStateMgr;
        stateMgr->mTornadeCameraPosition = mCameraPosition;
        if (mPlayer->mItems.mLevels[10] == 3) {
            sSoundMgr->playSystemSE("SE_PL_TornadeRod_BLOWUP_Lv2", NULL);
            return;
        }
        sSoundMgr->playSystemSE("SE_PL_TornadeRod_BLOWUP", NULL);
        return;
    case 3:
        mIsCameraFixed = false;
        mTargetAngle = *mAngle;
        mNoWindTimer = 0;
        mIsFallKept = field<u8>(change, 0x8);
        noVelocity2.x = 0.0f;
        noVelocity2.y = 0.0f;
        noVelocity2.z = 0.0f;
        mPlayer->throwCarried(&noVelocity2, 0);
        mModel->setFace(1);
        return;
    case 4:
        mHasLanded = false;
        mIsFallingFast = mVelocity->y < -0.25f ? 1 : 0;
        cameraTarget = mPlayer->mCameraTarget;
        holdFrames = cameraTarget->mHoldFrames;
        if ((u32)holdFrames <= 1) holdFrames = 1;
        cameraTarget->mHoldFrames = holdFrames;
        return;
    case 2: default:
        break;
    }
}

// The wind of a fan turns the player to where it blows.
void PlayerStateTornade::execute(PlayerStateId state, bool isInEvent)
{
    s32 handle3[2];
    s32 handle2[2];
    s32 stateTimer;
    sead::Vector3f* velocity2;
    f32 speedY;
    PlayerMover* mover;
    u8 flags;
    PlayerMover* mover2;
    f32 windZ;
    f32 windX;
    s32 windAngle;
    bool isFalling;
    f32 x;
    bool isFalling3;
    bool isFalling2;
    mMover->mIsRadiusSmall = true;
    switch (state - 0x3A) {
    case 0:
        isFalling = checkFall();
        if (!isFalling) {
            s32* angle = mAngle;
            approach(angle, (u32)(degToAngle(22.5f) + *angle) >> 0x1D << 0x1D, 0.125f);
            moveByStick(1.0f);
            bool isReleased = mInput->isTornadeRodReleased();
            if (isReleased && (u32)mStateMgr->mStateTimer >= 4) {
                changeState(cPlayerState_TornadeAttack);
                return;
            }
        }
        break;
    case 1:
        isFalling2 = checkFall();
        if (!isFalling2) {
            bool isBlown = mModel->mLowerAnim.hasPassedFrame(10.0f);
            if (isBlown) {
                ObjTornade::create(&mTornadePosition, *mAngle, (u32)mPlayer->mItems.mLevels[10] >= 3 ? 1 : 0);
                mPlayer->mMagic->useTornadeRod();
            }
            mModel->mTiltRate = 0.0f;
            sead::Vector3f* velocity = mVelocity;
            velocity->y += 0.04f;
            if (mMover->mTouchesCeiling) {
                mVelocity->y = 0.0f;
                changeState(cPlayerState_TornadeLanding);
                sSoundMgr->playHitHeadSound();
                return;
            }
            bool isRisen = mModel->mLowerAnim.hasPassedFrame(15.0f);
            if (isRisen) {
                changeState(cPlayerState_TornadeFloat);
                return;
            }
        }
        break;
    case 2:
        stateTimer = mStateMgr->mStateTimer;
        if ((u32)stateTimer > 4) {
            if ((u32)stateTimer > 0x3C) goto L81;
            velocity2 = mVelocity;
            speedY = velocity2->y + 0.02f;
        } else {
            velocity2 = mVelocity;
            speedY = velocity2->y + 0.04f;
        }
        velocity2->y = speedY;
    L81:;
        mover = mMover;
        flags = mover->mGround.mFlags;
        if (((flags & 1) != 0 || (flags & 8) != 0 || mover->mCountsAsOnGround || mVelocity->y < -0.16f) && (u32)mStateMgr->mStateTimer > 0xA) {
            mModel->mTiltRate = 1.0f;
            changeState(cPlayerState_TornadeLanding);
            return;
        }
        mModel->mScaleRate = 0.25f * (mPosition->y - mStartHeight - 0.0f) / 5.0f + 1.0f;
        mModel->mTiltRate = 0.0f;
        if (mMover->mTouchesCeiling) {
            mVelocity->y = 0.0f;
            changeState(cPlayerState_TornadeLanding);
            sSoundMgr->playHitHeadSound();
            return;
        }
        break;
    case 3:
        approach(mAngle, mTargetAngle, 0.02f);
        mover2 = mMover;
        if (!mover2->mIsPushed) {
            sead::Vector3f* velocity3 = mVelocity;
            f32 fallSpeed = velocity3->y;
            if (fallSpeed > 0.0f) fallSpeed = 0.0f;
            velocity3->y = fallSpeed;
            PlayerMover* mover3 = mMover;
            u8 flags2 = mover3->mGround.mFlags;
            if (((flags2 & 1) == 0 && (flags2 & 8) == 0 && !mover3->mCountsAsOnGround && fallSpeed >= -0.32f) || (u32)mStateMgr->mStateTimer <= 0xA || (u32)mNoWindTimer <= 0x14) {
                mNoWindTimer++;
                mModel->mTiltRate = 0.0f;
                return;
            }
            mModel->mTiltRate = 1.0f;
            changeState(cPlayerState_Landing);
            return;
        }
        windZ = mover2->mAddedVelocity.z;
        windX = mover2->mAddedVelocity.x;
        if (windZ == 0.0f && windX == 0.0f) {
            windAngle = 0;
        } else if (!(windZ >= 0.0f)) {
            if (!(windX >= 0.0f)) {
                if (!(windZ <= windX)) {
                    windAngle = (s32)(s32)0xC0000000 - atanTable(windZ / windX);
                } else {
                    windAngle = atanTable(windX / windZ) + (s32)(s32)0x80000000;
                }
            } else if (!(-windZ >= windX)) {
                windAngle = atanTable(-windZ / windX) + 0x40000000;
            } else {
                windAngle = (s32)(s32)0x80000000 - atanTable(windX / -windZ);
            }
        } else if (!(windX >= 0.0f)) {
            if (!(windZ >= -windX)) {
                windAngle = atanTable(windZ / -windX) + (s32)(s32)0xC0000000;
            } else {
                windAngle = -atanTable(-windX / windZ);
            }
        } else if (!(windZ >= windX)) {
            windAngle = 0x40000000 - atanTable(windZ / windX);
        } else {
            windAngle = atanTable(windX / windZ);
        }
        mTargetAngle = windAngle;
        sSoundMgr->playPlayerSE("SE_PL_TornadeRod_FLY_WIND", NULL);
        mNoWindTimer = 0;
        if (!mIsFallKept) mVelocity->y = 0.0f;
        break;
    case 4:
        isFalling3 = checkFall();
        if (!isFalling3) {
            if (!(mStartHeight - 2.0f < mPosition->y)) {
                mIsCameraFixed = false;
            } else {
                PlayerCameraTarget* cameraTarget = mPlayer->mCameraTarget;
                s32 holdFrames = cameraTarget->mHoldFrames;
                if ((u32)holdFrames <= 1) holdFrames = 1;
                cameraTarget->mHoldFrames = holdFrames;
            }
            restoreModelScale();
            if (mVelocity->y < -0.25f) mIsFallingFast = true;
            PlayerMover* mover4 = mMover;
            u8 flags3 = mover4->mGround.mFlags;
            if ((flags3 & 1) == 0 && (flags3 & 8) == 0 && !mover4->mCountsAsOnGround) {
                if (mPosition->y != mPrevHeight || (u32)mStateMgr->mStateTimer <= 0xA) {
                    mModel->mAreAnimsPaused = 1;
                } else {
                    changeState((PlayerStateId)(mInput->mStickPower > 0.0f ? 1 : 0));
                    mHasLanded = true;
                    sSoundMgr->playLandingSound();
                    xlink::UserInstanceELink* effects = mPlayer->mEventPlayer.mEffects;
                    if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle2), effects, "Land");
                }
            } else {
                f32 frame_ = mModel->mLowerAnim.getFrame();
                if (frame_ >= 4.0f) {
                    changeState((PlayerStateId)(0.0f < mInput->mStickPower ? 1 : 0));
                } else if (!mHasLanded) {
                    sSoundMgr->playLandingSound();
                    xlink::UserInstanceELink* effects2 = mPlayer->mEventPlayer.mEffects;
                    if (effects2) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle3), effects2, "Land");
                }
                mHasLanded = true;
            }
            mPrevHeight = mPosition->y;
            return;
        }
        break;
    default:
        break;
    }
}

PlayerStateTornade::PlayerStateTornade(PlayerStateArg* arg)
    : PlayerState(arg)
{
    unk70.mPosition.x = 0.0f;
    unk70.mPosition.y = 0.0f;
    unk70.mPosition.z = 0.0f;
    unk70.mPrevPosition.x = 0.0f;
    unk70.mPrevPosition.y = 0.0f;
    unk70.mPrevPosition.z = 0.0f;
    unk70.mLastPosition.x = 0.0f;
    unk70.mLastPosition.y = 0.0f;
    unk70.mLastPosition.z = 0.0f;
    unk70.mAttribute = 0;
    unk70.mFlags = 0;
    unk70.mIsPlaced = false;
    unk70.mMin.x = 3.40282347e38f;
    unk70.mMin.y = 3.40282347e38f;
    unk70.mMin.z = 3.40282347e38f;
    unk70.mMax.x = -3.40282347e38f;
    unk70.mMax.y = -3.40282347e38f;
    unk70.mMax.z = -3.40282347e38f;
    unk70.unk4C = 0;
    unk70.unk50 = 0;
    unk70.mType = cCollisionShapeType_Sphere;
    unk70.mRadius = 0.0f;
    mIsCameraFixed = false;
    mIsFallKept = false;
    mCameraPosition.x = 0.0f;
    mCameraPosition.y = 0.0f;
    mCameraPosition.z = 0.0f;
    mStartHeight = 0.0f;
    mNoWindTimer = 0;
    mPrevHeight = mPosition->y;
    PlayerPart* parts = mPlayer->mParts[7];
    PlayerTornadeRod* playerTornadeRod = sead::DynamicCast<PlayerTornadeRod>(parts);
    mCollider.mShape = &unk70;
    mRod = playerTornadeRod;
    mCollider.mAttr.mHitKind = cHitKind_Hammer;
    mCollider.mAttr.mDamageKind = 0;
}

PlayerStateTornade::~PlayerStateTornade()
{
    mModel->mTiltRate = 1.0f;
    mStateMgr->mCanPlayIdleAnim = true;
}

void PlayerTornadeRod::playAttack()
{
    AnimRequest request(0, 0xA, false);
    mAnimator->play(&request);
}

bool PlayerInput::isTornadeRodReleased()
{
    s32 itemButtonMask = getItemButtonMask(cItem_TornadeRod);
    if (itemButtonMask != 0) itemButtonMask = (s32)(itemButtonMask & mPad->mPadHold) == 0 && !sSceneMgr->mIsJustUnpaused && !sEventMgr->mCurrent ? 1 : 0;
    return itemButtonMask;
}

// During the rise the camera stays at the place where it started.
s32 PlayerStateTornade::getCameraTarget(sead::Vector3f* outPosition)
{
    f32 z;
    if (!mIsCameraFixed) {
        sead::Vector3f* position = mPosition;
        outPosition->x = position->x;
        outPosition->y = position->y;
        z = position->z;
    } else {
        outPosition->x = mCameraPosition.x;
        outPosition->y = mCameraPosition.y;
        z = mCameraPosition.z;
    }
    outPosition->z = z;
    return 0;
}
