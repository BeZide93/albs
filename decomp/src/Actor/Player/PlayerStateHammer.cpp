#include "Actor/Player/PlayerStateHammer.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/ActorCallbacks3.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Object/ObjShockWave.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerHammer.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerMagic.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateChange.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Input/ControllerBase.hpp"
#include "Math/Angle.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern u8 data_006EA6CC[];

void ObjShockWave::create(sead::Vector3f* position, s32 angle, bool isLarge)
{
    s32 param[177];
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjShockWave);
    f32 x = position->x;
    f32 y = position->y;
    f32 z = position->z;
    ((ActorParam*)param)->mAngleY = angle;
    ((ActorParam*)param)->mParentId = 0;
    ((ActorParam*)param)->mPosition.x = x;
    ((ActorParam*)param)->mPosition.y = y;
    ((ActorParam*)param)->mPosition.z = z;
    ((ActorParam*)param)->mFloatArg = isLarge ? 1.0f : 0.0f;
    sActorMgr->spawn(((ActorParam*)param), 0);
}

void PlayerStateHammer::enter(PlayerStateChange* change)
{
    f32 x;
    mAnimRate = 0.0f;
    mPrevAnimRate = 0.0f;
    mIsButtonReleased = false;
    mHitFrames = 0;
    s16 state = change->mState;
    if (state == 0x37) {
        mIsSwinging = false;
        mTargetAngle = mInput->getStickAngle(*mAngle);
        sSoundMgr->playSystemSE("SE_PL_Hammer_SET", NULL);
    } else {
        if (state == 0x38) {
            mIsSwinging = true;
            sead::Vector3f* position = mPosition;
            mStartPosition.x = position->x;
            mStartPosition.y = position->y;
            mStartPosition.z = position->z;
            *mAngle = mTargetAngle;
            mIsBodyCheckOn = true;
            mStateMgr->mCanPlayIdleAnim = false;
            return;
        }
        if (state == 0x39) {
            mIsSwinging = true;
            sead::Vector3f* position2 = mPosition;
            mStartPosition.x = position2->x;
            mStartPosition.y = position2->y;
            mStartPosition.z = position2->z;
            *mAngle = mTargetAngle;
            mModel->setFace(1);
        }
    }
}

bool PlayerStateHammer::startRecoil(sead::Vector3f* position, f32 speed)
{
    sead::Vector3f fromHit;
    sead::Vector3f direction;
    sead::Vector3f difference;
    f32 x;
    f32 z;
    if (mRecoilTimer != 0 || !(speed > 0.0f)) return false;
    fromHit.setSub(*mPosition, mShape.mPosition);
    if (!position) {
        f32 x5 = fromHit.x;
        if (x5 != 0.0f || fromHit.z != 0.0f) {
            fromHit.y = 0.0f;
            z = fromHit.z;
            f32 length = __builtin_sqrtf(x5 * x5 + 0.0f * 0.0f + z * z);
            if (length > 0.0f) {
                f32 x11 = speed * 0.4f / length;
                fromHit.x = x5 * x11;
                fromHit.y = 0.0f * x11;
                fromHit.z = z * x11;
            }
            sead::Vector3f* velocity = mVelocity;
            velocity->setAdd(*velocity, fromHit);
        } else {
            moveByAngle(mVelocity, *mAngle + (s32)(s32)0x80000000, speed * 0.4f);
        }
    } else {
        difference.setSub(*mPosition, *position);
        direction = difference;
        direction.normalize();
        direction.setMul(direction, speed * 0.4f);
        sead::Vector3f* velocity2 = mVelocity;
        velocity2->setAdd(*velocity2, direction);
    }
    f32 speed3 = mModel->mUpperAnim.getSpeed();
    mModel->mUpperAnim.setSpeed(speed3 * 0.5f);
    f32 speed5 = mModel->mLowerAnim.getSpeed();
    mModel->mLowerAnim.setSpeed(speed5 * 0.5f);
    mRecoilTimer = 0x14;
    mHasRecoiled = true;
    mIsSwinging = false;
    mStartY = mPosition->y;
    return true;
}

void PlayerStateHammer::execute(PlayerStateId state, bool isInEvent)
{
    s32 bd0[37];
    s32 z;
    s32 x;
    s32 y;
    PlayerModel* model;
    bool isFinished;
    s32 nextState;
    s32 hitFrames = mHitFrames;
    if (hitFrames > 0) mHitFrames = hitFrames - 1;
    if (!mMover->mTouchesWall && !isWallAhead(1.2f)) {
        z = bits(mHammerScale.z);
        x = bits(mHammerScale.x);
        y = bits(mHammerScale.y);
    } else {
        ((sead::Vector3f*)bd0)->setMul(mHammerScale, 0.9f);
        z = field<s32>(bd0, 0x8);
        x = field<s32>(bd0, 0x0);
        y = field<s32>(bd0, 0x4);
    }
    field<s32>(bd0, 0x34) = z;
    field<s32>(bd0, 0x2C) = x;
    field<s32>(bd0, 0x30) = y;
    ((sead::Vector3f*)((s32)bd0 + 32))->setSub(*(sead::Vector3f*)((s32)bd0 + 0x2C), mCurrentScale);
    copy<3>((void*)((s32)bd0 + 16), (void*)((s32)bd0 + 32));
    ((sead::Vector3f*)((s32)bd0 + 0x1C))->setMul(*(sead::Vector3f*)((s32)bd0 + 16), 0.08f);
    copy<3>(bd0, (void*)((s32)bd0 + 0x1C));
    mCurrentScale.setAdd(mCurrentScale, *(sead::Vector3f*)bd0);
    mHammer->setModelScale(&mCurrentScale);
    bool isOnButton = mPlayer->hasItemOnButton(cItem_Hammer);
    if (!isOnButton) {
        changeState((PlayerStateId)(mInput->mStickPower > 0.0f ? 1 : 0));
        return;
    }
    f32 x16 = 1.0f;
    if (state == cPlayerState_HammerWait) {
        bool hasFallen = checkFall();
        if (!hasFallen && !checkDrop()) {
            s32* angle = mAngle;
            approach(angle, (u32)(degToAngle(22.5f) + *angle) >> 0x1D << 0x1D, 0.5f);
            moveByStick(x16);
            if (!mIsButtonReleased) {
                bool isReleased = mInput->isHammerReleased();
                if (!isReleased) {
                    if (!mIsButtonReleased) goto L2C3;
                } else {
                    mIsButtonReleased = true;
                }
            }
            if ((u32)mStateMgr->mStateTimer >= 0xA) {
                ActorMgr* sActorMgr2 = sActorMgr;
                ActorBase** nextTogegoma = sActorMgr2->findNextActor(cActorId_EnemyTogegoma, sActorMgr2->mTable.mActors);
                if (nextTogegoma == sActorMgr->mTable.mEnd) {
                    sead::Vector3f* position = mPosition;
                    s32 y2 = bits(position->y);
                    s32 z2 = bits(position->z);
                    field<s32>(bd0, 0x88) = bits(position->x);
                    field<s32>(bd0, 0x8C) = y2;
                    field<s32>(bd0, 0x90) = z2;
                    field<f32>(bd0, 0x8C) = flt(y2) + 0.5f;
                    copy<3>((void*)((s32)bd0 + 4), mPosition);
                    moveByAngle((sead::Vector3f*)((s32)bd0 + 4), *mAngle, x16);
                    field<s32>(bd0, 0x4C) = 0;
                    field<s32>(bd0, 0x50) = 0;
                    field<s32>(bd0, 0x54) = 0;
                    field<s16>(bd0, 0x5C) = -1;
                    field<s32>(bd0, 0x58) = 0;
                    field<s32>(bd0, 0x60) = 0xFF;
                    field<s32>(bd0, 0x64) = 0;
                    field<s32>(bd0, 0x68) = 0;
                    field<s32>(bd0, 0x6C) = 0;
                    field<f32>(bd0, 0x70) = 0.0f;
                    field<u8>(bd0, 0x74) = 0;
                    field<u8>(bd0, 0x75) = 1;
                    memcpy((void*)((s32)bd0 + 16), (void*)((s32)bd0 + 0x4C), 0x2A);
                    copy<3>((void*)((s32)bd0 + 64), (void*)&sead::Vector3f::zero);
                    field<s32>(bd0, 0x30) = (s32)bd0 + 0x88;
                    field<s32>(bd0, 0x2C) = (s32)bd0 + 4;
                    field<f32>(bd0, 0x3C) = 0.1f;
                    field<s32>(bd0, 0x24) = 0x3F;
                    bool hasGround = sCollisionMgr->checkSphere((SphereSweepQuery*)((s32)bd0 + 16), 0xF, 2.0f, 4.0f);
                    if (hasGround) {
                        field<f32>(bd0, 0x8) = mPosition->y + x16;
                        field<f32>(bd0, 0x8C) = mPosition->y + x16;
                        field<s32>(bd0, 0x24) = 0x78;
                        bool isBlocked = sCollisionMgr->checkSphere((SphereSweepQuery*)((s32)bd0 + 16), 3, 2.0f, 4.0f);
                        if (!isBlocked) goto L107;
                        sead::Vector3f* position2 = mPosition;
                        s32 x43 = bits(position2->x);
                        s32 y3 = bits(position2->y);
                        field<s32>(bd0, 0xC) = bits(position2->z);
                        field<s32>(bd0, 0x4) = x43;
                        field<s32>(bd0, 0x8) = y3;
                        moveByAngle((sead::Vector3f*)((s32)bd0 + 4), *mAngle + (s32)(s32)0x80000000, x16);
                        field<f32>(bd0, 0x8) = mPosition->y + x16;
                        bool isBlockedBehind = sCollisionMgr->checkSphere((SphereSweepQuery*)((s32)bd0 + 16), 3, 2.0f, 4.0f);
                        if (!isBlockedBehind) goto L107;
                    }
                    changeState(cPlayerState_HammerMiss);
                    goto L2C3;
                }
            L107:;
                changeState(cPlayerState_HammerAttack);
            }
        }
    } else if (state == cPlayerState_HammerAttack) {
        bool hasFallenInAttack = checkFall();
        if (!hasFallenInAttack) {
            s32 recoilTimer = mRecoilTimer;
            if (recoilTimer != 0) {
                mRecoilTimer = recoilTimer - 1;
                if (recoilTimer != 1) goto L16E;
            }
            model = mModel;
            if (model->mLowerAnim.mAnim == cPlayerAnim_HammerAttack) {
                bool isAtGround = model->mLowerAnim.hasPassedFrame(20.0f);
                if (isAtGround) {
                    if ((u32)mPlayer->mItems.mLevels[6] < 3) {
                        sSoundMgr->playSystemSE("SE_PL_Hammer_HIT_GROUND", NULL);
                    } else {
                        sSoundMgr->playSystemSE("SE_PL_Hammer_HIT_GROUND_Lv2", NULL);
                    }
                }
                bool isWaveFrame = mModel->mLowerAnim.hasPassedFrame(22.0f);
                if (isWaveFrame) {
                    s32 hitJoint = mHitJoint;
                    sead::Matrix34f* matrix34f = &mHammer->mModel->mSkeletonState->mMatrices[hitJoint];
                    field<s32>(bd0, 0x18) = bits(matrix34f->m[0][3]);
                    field<s32>(bd0, 0x20) = bits(matrix34f->m[2][3]);
                    field<s32>(bd0, 0x1C) = bits(mPosition->y);
                    ObjShockWave::create((sead::Vector3f*)((s32)bd0 + 0x18), *mAngle, (u32)mPlayer->mItems.mLevels[6] >= 3 ? 1 : 0);
                    sCameraMgr->shake(7);
                }
                f32 animRate = mAnimRate;
                f32 checkAheadRate = 0.0f;
                if (animRate >= 0.3f) {
                    if (!(animRate <= 0.3f)) x16 = animRate >= x16 ? checkAheadRate : -1.0f * (animRate - 0.3f) / 0.7f + x16;
                } else {
                    if (animRate <= checkAheadRate) goto L16B;
                    if (!(animRate >= 0.3f)) {
                        checkAheadRate = x16 * (animRate - checkAheadRate) / 0.3f + checkAheadRate;
                        goto L16B;
                    }
                }
                checkAheadRate = x16;
            L16B:;
                mMover->mBodyCheckAhead = checkAheadRate * 0.5f;
            }
        L16E:;
            bool isMagicFrame = mModel->mLowerAnim.hasPassedFrame(22.0f);
            if (isMagicFrame && mModel->mLowerAnim.mAnim == cPlayerAnim_HammerAttack) mPlayer->mMagic->useHammer();
            if (mRecoilTimer != 0) mMover->mGripRate = 0.1f;
            if (mHasRecoiled) {
                PlayerMover* mover = mMover;
                u8 flags = mover->mGround.mFlags;
                if ((flags & 1) == 0 && (flags & 8) == 0 && !mover->mCountsAsOnGround) {
                    mVelocity->y = 0.0f;
                    mModel->mLowerAnim.setSpeed(6.0f);
                    PlayerModel* model2 = mModel;
                    field<s32>(bd0, 0x0) = 6;
                    model2->mLowerAnim.play(cPlayerAnim_Dash, true, true, field<s32>(bd0, 0x0));
                    if (mRecoilTimer == 0) changeState(cPlayerState_Flutter);
                }
            }
            if (!isInEvent) {
                f32 upperFrame = mModel->mUpperAnim.getFrame();
                f32 newAnimRate = upperFrame / mModel->mUpperAnim.getEndFrame();
                mAnimRate = newAnimRate;
                if ((u32)(bits(newAnimRate) + (s32)(s32)0xC1B33333) >= 0x800000) {
                    if (newAnimRate > 0.4f) newAnimRate = 0.4f;
                    mAnimRate = newAnimRate;
                } else {
                    mHitFrames = 16;
                }
                if (mHitFrames > 0) {
                    s32 hitJoint2 = mHitJoint;
                    sead::Matrix34f* matrix34f2 = &mHammer->mModel->mSkeletonState->mMatrices[hitJoint2];
                    f32 hitY = matrix34f2->m[1][3];
                    f32 hitZ = matrix34f2->m[2][3];
                    mShape.mPosition.x = matrix34f2->m[0][3];
                    mShape.mPosition.y = hitY;
                    mShape.mPosition.z = hitZ;
                    mShape.mRadius = 0.6f;
                    if (hitY - mPosition->y <= 1.0f) {
                        field<s32>(bd0, 0x0) = *mAngle;
                        s32 angleFromFront = absAngle((s32*)bd0);
                        mShape.mPosition.y = mShape.mPosition.y + ((f32)(u32)angleFromFront * 4.656613e-10f - 0.5f) * 0.75f;
                        mShape.update();
                        if (mIsColliderOn) goto L227;
                        mIsColliderOn = true;
                        sCollisionMgr->addGlobalCollider((Collider*)((u8*)this + 0xD0), 0xA);
                        goto L227;
                    }
                }
                if (mIsColliderOn) {
                    mIsColliderOn = false;
                    sCollisionMgr->removeCollider((Collider*)((u8*)this + 0xD0));
                }
            }
        L227:;
            if (mInput->mStickPower > 0.0f) {
                f32 lowerEndFrame = mModel->mLowerAnim.getEndFrame();
                f32 frame3 = mModel->mLowerAnim.getFrame();
                if (lowerEndFrame - frame3 <= 12.0f) {
                    if (mRecoilTimer == 0) {
                        changeState(cPlayerState_Move);
                        goto L2C3;
                    }
                    PlayerMover* mover2 = mMover;
                    u8 flags2 = mover2->mGround.mFlags;
                    if ((flags2 & 1) == 0 && (flags2 & 8) == 0 && !mover2->mCountsAsOnGround) changeState(cPlayerState_Landing);
                }
            }
            isFinished = mModel->mLowerAnim.isFinished();
            if (isFinished || (mRecoilTimer == 0 && mHasRecoiled)) {
                bool isHeld = mInput->isHammerHeld();
                if (!isHeld) {
                    PlayerMover* mover3 = mMover;
                    u8 flags3 = mover3->mGround.mFlags;
                    if ((flags3 & 1) == 0 && (flags3 & 8) == 0 && !mover3->mCountsAsOnGround) goto L28E;
                    if (!(mInput->mStickPower > 0.0f)) goto L28C;
                } else {
                    bool canUse = mPlayer->mMagic->canUseHammer();
                    if (canUse) {
                        changeState(cPlayerState_HammerWait);
                        goto L28E;
                    }
                    sSoundMgr->playSE(sead::SafeString("SE_S_NG"), NULL);
                    if (!(mInput->mStickPower > 0.0f)) goto L28C;
                }
                nextState = 1;
                goto L278;
            L28C:;
                nextState = 0;
            L278:;
                changeState((PlayerStateId)nextState);
            }
        L28E:;
            if (field<u8>(mMover, 0x4BC) != 0 && (u32)mStateMgr->mStateTimer > 16) mIsBodyCheckOn = false;
            mMover->mIsBodyCheckEnabled = mIsBodyCheckOn;
        }
    } else if (state == cPlayerState_HammerMiss && !checkFall()) {
        s32 isMissFinished = mModel->mLowerAnim.isFinished();
        if (mRecoilTimer == 0) {
            f32 upperEndFrame = mModel->mUpperAnim.getEndFrame();
            f32 frame5 = mModel->mUpperAnim.getFrame();
            if (upperEndFrame - frame5 <= 12.0f) goto L2B4;
        }
        if (isMissFinished == 0) goto L2C3;
    L2B4:;
        PlayerMover* mover4 = mMover;
        u8 flags4 = mover4->mGround.mFlags;
        if ((flags4 & 1) != 0 || (flags4 & 8) != 0 || mover4->mCountsAsOnGround) changeState((PlayerStateId)(mInput->mStickPower > 0.0f ? 1 : 0));
    }
L2C3:;
    mPrevAnimRate = mAnimRate;
}

PlayerStateHammer::PlayerStateHammer(PlayerStateArg* arg)
    : PlayerState(arg)
{
    s32 b2c[3];
    f32 x;
    f32 y;
    f32 z;
    mHammer = (PlayerHammer*)mPlayer->mParts[6];
    mShape.mPosition.x = 0.0f;
    mShape.mPosition.y = 0.0f;
    mShape.mPosition.z = 0.0f;
    mShape.mPrevPosition.x = 0.0f;
    mShape.mPrevPosition.y = 0.0f;
    mShape.mPrevPosition.z = 0.0f;
    mShape.mLastPosition.x = 0.0f;
    mShape.mLastPosition.y = 0.0f;
    mShape.mLastPosition.z = 0.0f;
    field<s32>(b2c, 0x4) = 0;
    mShape.mAttribute = field<u16>(b2c, 0x4);
    mShape.mFlags = 0;
    mShape.mIsPlaced = false;
    mShape.mMin.x = 3.40282347e38f;
    mShape.mMin.y = 3.40282347e38f;
    mShape.mMin.z = 3.40282347e38f;
    mShape.mMax.x = -3.40282347e38f;
    mShape.mMax.y = -3.40282347e38f;
    mShape.mMax.z = -3.40282347e38f;
    mShape.unk4C = 0;
    mShape.unk50 = 0;
    mShape.mType = cCollisionShapeType_Sphere;
    mShape.mRadius = 0.0f;
    new ((u8*)this + 0xD0) Collider();
    mAnimRate = 0.0f;
    mPrevAnimRate = 0.0f;
    mIsColliderOn = false;
    mIsButtonReleased = false;
    mIsSwinging = false;
    mHasRecoiled = false;
    mIsBodyCheckOn = true;
    mRecoilTimer = 0;
    mHitFrames = 0;
    mStartPosition.x = 0.0f;
    mStartPosition.y = 0.0f;
    mStartPosition.z = 0.0f;
    sead::Vector3f* modelScale = mHammer->getModelScale();
    x = modelScale->x;
    y = modelScale->y;
    z = modelScale->z;
    mHammerScale.x = x;
    mHammerScale.y = y;
    mHammerScale.z = z;
    mCurrentScale.x = x;
    mCurrentScale.y = y;
    mCurrentScale.z = z;
    mStartY = mPosition->y;
    mShape.mFlags |= 8;
    field<s32>(this, 0xE0) = (s32)&mShape;
    field<s32>(b2c, 0x0) = mPlayer->mId;
    ((Collider*)((u8*)this + 0xD0))->setOwner((s32*)b2c);
    s32 damage = 8;
    field<u8>(this, 0xF1) = damage;
    field<u8>(this, 0xF2) = 0;
    field<u8>(this, 0xF0) = 0xC;
    Course course = sStageMgr->mLocation.mCourse;
    if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) {
        if (mPlayer->mItems.mLevels[6] != 3) damage = 4;
    } else {
        unk100 = 0xC;
        if (mPlayer->mItems.mLevels[6] != 3) goto L67;
        damage = 0x18;
    }
    unk100 = damage;
L67:;
    mHitJoint = mHammer->mModel->findJoint("Hit");
}

PlayerStateHammer::~PlayerStateHammer()
{
    mHammer->setModelScale(&mHammerScale);
    mMover->mBodyCheckAhead = 0.0f;
    mMover->mIsBodyCheckEnabled = true;
    mStateMgr->mCanPlayIdleAnim = true;
    (((Collider*)(Collider*)((u8*)this + 0xD0)))->Collider::~Collider();
}

bool PlayerStateHammer::isWallAhead(f32 distance)
{
    s32 b18;
    ContactDelegate noDelegate;
    field<s32>(&noDelegate, 0x0) = (s32)data_006F4D7C;
    s32 v = data_006A3390;
    s32 v2 = data_006A3394;
    noDelegate.mOwner = &b18;
    noDelegate.mFunction[0] = v;
    noDelegate.mFunction[1] = v2;
    b18 = (s32)data_006EA6CC;
    return checkWallAhead(&noDelegate, distance);
}

bool PlayerInput::isHammerReleased()
{
    s32 itemButtonMask = getItemButtonMask(cItem_Hammer);
    if (itemButtonMask != 0) itemButtonMask = (s32)(itemButtonMask & mPad->mPadHold) == 0 && !sSceneMgr->mIsJustUnpaused ? 1 : 0;
    return itemButtonMask;
}

bool PlayerInput::isHammerHeld()
{
    s32 itemButtonMask = getItemButtonMask(cItem_Hammer);
    s32 v = itemButtonMask;
    if (v != 0) {
        itemButtonMask &= mPad->mPadHold;
        if (itemButtonMask != 0) itemButtonMask = 1;
    }
    return itemButtonMask;
}

s32 PlayerStateHammer::getCameraTarget(sead::Vector3f* outPosition)
{
    sead::Vector3f* position = mPosition;
    outPosition->x = position->x;
    outPosition->y = position->y;
    outPosition->z = position->z;
    return 0;
}
