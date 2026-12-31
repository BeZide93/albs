#include "Actor/Object/MassShrubUnit.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/MassShrubBase.hpp"
#include "Actor/Object/MassShrubState.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/ConstantColor.hpp"
#include "Gfx/ConstantColorHook.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MaterialHook.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersObjArrow.hpp"
#include "Types.hpp"

extern f32 data_0069E83C;
extern s32 data_0069E840;
extern f32 data_0069E844;
extern f32 data_0069E848;

bool MassShrubUnit::onHit(ContactInfo* contact)
{
    mHitInfo->add(NULL, contact);
    CollisionShape* shape = mBody->mShape;
    s32 flags = shape->mFlags;
    shape->mFlags = 1 == (s32)((u32)contact->mOtherUserData >> 0x1C) ? flags | 16 : flags & ~16;
    return false;
}

void MassShrubUnit::updateFly()
{
    sead::Matrix34f matrix4;
    sead::Matrix34f matrix3;
    sead::Matrix34f matrix2;
    sead::Matrix34f matrix;
    s32* angle;
    s32 nextAngle;
    f32 x;
    f32 y;
    s32 angleX;
    s32* rollSpeed;
    s32 nextRollSpeed;
    s32 flyDelay = mFlyDelay;
    if (flyDelay > 0) {
        mFlyDelay = flyDelay - 1;
    } else {
        s32 angleZ = mAngleZ;
        s32 sMassShrubTurnSpeed2 = sMassShrubTurnSpeed;
        if (!mRollsReversed) {
            mAngleZ = angleZ - sMassShrubTurnSpeed2;
            mAngleY = sMassShrubTurnSpeed + mAngleY;
        } else {
            mAngleZ = sMassShrubTurnSpeed2 + angleZ;
            mAngleY = sMassShrubTurnSpeed + mAngleY;
        }
        s32 directionAngle = angleOf(mDirection);
        f32 velocityY = mVelocity.y + -0.06f;
        s32 isFacingFront = (u32)(directionAngle + 0x3FFFFFFF) < 0x7FFFFFFF ? 1 : 0;
        mVelocity.y = velocityY;
        y = mStartPosition.y;
        if (velocityY <= -0.1f) velocityY = -0.1f;
        f32 y2 = mPosition.y;
        mVelocity.y = velocityY;
        f32 groundY = y - 0.3f;
        if (y2 < groundY) {
            s32 bounceSpeed = bits(mBounceSpeed);
            mPosition.y = groundY;
            if (bounceSpeed == 0x3E99999A) {
                s32 v4 = mAngleY + 0x3FFFFFFF;
                if (isFacingFront == 0) {
                    if ((u32)v4 < 0x7FFFFFFF) goto L52;
                } else if ((u32)v4 >= 0x7FFFFFFF) {
                    goto L52;
                }
                rollSpeed = &mRollSpeed;
                nextRollSpeed = mRollSpeed + 0x16C16C1;
                goto L41;
            L52:;
                rollSpeed = &mRollSpeed;
                nextRollSpeed = mRollSpeed + (s32)(s32)0xFE93E93F;
            L41:;
                *rollSpeed = nextRollSpeed;
            }
            f32 bounceSpeed2 = mBounceSpeed;
            mVelocity.y = bounceSpeed2;
            mBounceSpeed = bounceSpeed2 * 0.5f;
        }
        s32 turnedAngle = mAngleY + 0x3FFFFFFF;
        if (isFacingFront == 0) {
            angleX = mAngleX;
            if ((u32)turnedAngle >= 0x7FFFFFFF) {
                if ((u32)angleX <= (u32)(s32)(s32)0xC0000000) goto L6E;
                goto L6A;
            }
            if ((u32)angleX >= 0x40000000) goto L6E;
        } else {
            angleX = mAngleX;
            if ((u32)turnedAngle < 0x7FFFFFFF) {
                if ((u32)angleX > (u32)(s32)(s32)0xC0000000) goto L6A;
                goto L6E;
            }
            if ((u32)angleX >= 0x40000000) goto L6E;
        }
        angle = &mAngleX;
        nextAngle = mRollSpeed + angleX;
        goto L5D;
    L6A:;
        angle = &mAngleX;
        nextAngle = angleX - mRollSpeed;
    L5D:;
        *angle = nextAngle;
    L6E:;
        chase(&mRollSpeed, 0, 0);
        chase(&mAngleY, mTargetAngle, 0x15555555);
        f32 deceleration = -mSpeed * 0.1f;
        if (!(deceleration > 0.0f)) deceleration = -deceleration;
        if (deceleration < 0.005f) {
            deceleration = 0.005f;
        } else if (deceleration > 3.40282347e38f) {
            deceleration = 3.40282347e38f;
        }
        chase(&mSpeed, 0.0f, deceleration);
        f32 speed = mSpeed;
        mVelocity.x = mDirection.x * speed;
        mVelocity.z = mDirection.z * speed;
        mPosition.setAdd(mPosition, mVelocity);
        mTopModel->mTiltBackRate = 0.0f;
        ActorModel* topModel = mTopModel;
        topModel->mFlags |= 0x40000000;
        makeMatrixY(&topModel->mMatrix, mAngleY, &mPosition);
        matrix.m[0][0] = 1.0f;
        matrix.m[0][1] = 0.0f;
        matrix.m[0][2] = 0.0f;
        matrix.m[1][0] = 0.0f;
        matrix.m[1][1] = 1.0f;
        matrix.m[1][2] = 0.0f;
        matrix.m[2][0] = 0.0f;
        matrix.m[2][1] = 0.0f;
        matrix.m[2][2] = 1.0f;
        matrix.m[0][3] = 0.0f;
        matrix.m[1][3] = 0.5f;
        matrix.m[2][3] = 0.0f;
        multiplyMatrix(&topModel->mMatrix, &topModel->mMatrix, &matrix);
        makeRotation(&matrix2, mAngleX, 0, 0);
        multiplyMatrix(&topModel->mMatrix, &topModel->mMatrix, &matrix2);
        makeRotation(&matrix3, 0, 0, mAngleZ);
        multiplyMatrix(&topModel->mMatrix, &topModel->mMatrix, &matrix3);
        matrix4.m[0][0] = 1.0f;
        matrix4.m[0][1] = 0.0f;
        matrix4.m[0][2] = 0.0f;
        matrix4.m[1][0] = 0.0f;
        matrix4.m[1][1] = 1.0f;
        matrix4.m[1][2] = 0.0f;
        matrix4.m[2][0] = 0.0f;
        matrix4.m[2][1] = 0.0f;
        matrix4.m[2][2] = 1.0f;
        matrix4.m[0][3] = 0.0f;
        matrix4.m[1][3] = -0.5f;
        matrix4.m[2][3] = 0.0f;
        multiplyMatrix(&topModel->mMatrix, &topModel->mMatrix, &matrix4);
        mTopModel->updateMatrix();
        mTopModel->mAlpha = mAlpha;
        chase(&mFadeSpeed, 0.04f, 0.001f);
        bool isFadedOut = chase(&mAlpha, 0.0f, mFadeSpeed);
        if (isFadedOut) {
            mTopModel->setVisible(false);
            mState = cMassShrubState_Gone;
        }
    }
}

void MassShrubUnit::checkHit(HitKind* kind, sead::Vector3f* position)
{
    sead::Matrix34f matrix34f2;
    sead::Matrix34f matrix34f;
    sead::Vector3f toPlayer;
    sead::Matrix34f twistMatrix2;
    sead::Vector3f toPlayer2;
    sead::Matrix34f twistMatrix;
    f32 x;
    ConstantColor* constantColor2;
    s32 topColor0;
    ConstantColorHook* topColorHook;
    u8* iceColor;
    ActorModel* topModel;
    s32 topColor1;
    ConstantColor* constantColor;
    ActorModel* baseModel;
    u8* iceColor02;
    s32 baseColor0;
    ConstantColorHook* baseColorHook;
    u8* iceColor2;
    u8* iceColor0;
    s32 baseColor1;
    if (!mSwordCheck.isCut(*kind, (u32)mHitInfo->mSwordBits >> 0x1C, position, true)) {
        s32 waitFrames = mWaitFrames;
        if (waitFrames != 0) mWaitFrames = waitFrames - 1;
        bool isPlayerDashing = sPlayerMgr->isDashing();
        CollisionBody* touchBody = mTouchBody;
        if (isPlayerDashing) {
            touchBody->mIsEnabled = false;
        } else {
            touchBody->mIsEnabled = true;
        }
        if (mSwordCheck.mPushFrames == 0) {
            if (mTouchInfo->mKindMask != 0 && mWaitFrames == 0) {
                sead::Vector3f* playerVelocity = sPlayerMgr->mPlayerVelocity;
                if (playerVelocity->x != 0.0f || playerVelocity->y != 0.0f || playerVelocity->z != 0.0f) {
                    mWaitFrames = 0x14;
                    mTiltSpeed = (s32)(s32)0xF6C16C17;
                    mIsShaking = true;
                }
            }
        } else {
            mIsShaking = true;
            mTiltSpeed = (s32)(s32)0xF82D82D9;
            toPlayer2.x = 0.0f;
            toPlayer2.y = 0.0f;
            toPlayer2.z = 0.0f;
            toPlayer2.setSub(*sPlayerMgr->mPlayerPosition, *position);
            mTiltDirection = angleOf(toPlayer2);
        }
        switch (*kind) {
        case cHitKind_Fire: case cHitKind_Lantern:
            mState = cMassShrubState_Burn;
            break;
        case cHitKind_Ice:
            attachMaterialHook(mTopModel, 0, (MaterialHook*)mTopColorHook);
            topModel = mTopModel;
            iceColor0 = getIceColor0(vcall<s32>(topModel, 0x10, 0xC5));
            topColor0 = (((iceColor0[3] | (s32)kind & ~0xFF) & ~0xFF00 | iceColor0[2] << 8 & 0xFF00) & ~0xFF0000 | iceColor0[1] << 16 & 0xFF0000) & 0xFFFFFF | *iceColor0 << 0x18;
            topColorHook = mTopColorHook;
            topColorHook->mColors[0].mIsUsed = true;
            field<s32>(topColorHook, 0x39) = topColor0;
            iceColor = getIceColor((s32)topColorHook);
            topColor1 = *iceColor << 0x18 | (((iceColor[3] | (s32)&sPlayerMgr & ~0xFF) & ~0xFF00 | iceColor[2] << 8 & 0xFF00) & ~0xFF0000 | iceColor[1] << 16 & 0xFF0000) & 0xFFFFFF;
            constantColor = &mTopColorHook->mColors[1];
            constantColor->mIsUsed = true;
            field<s32>(constantColor, 0x0) = topColor1;
            attachMaterialHook(mBaseModel, 0, (MaterialHook*)mBaseColorHook);
            baseModel = mBaseModel;
            iceColor02 = getIceColor0(vcall<s32>(baseModel, 0x10, 0xC5));
            baseColor0 = (((iceColor02[3] | (s32)kind & ~0xFF) & ~0xFF00 | iceColor02[2] << 8 & 0xFF00) & ~0xFF0000 | iceColor02[1] << 16 & 0xFF0000) & 0xFFFFFF | *iceColor02 << 0x18;
            baseColorHook = mBaseColorHook;
            baseColorHook->mColors[0].mIsUsed = true;
            field<s32>(baseColorHook, 0x39) = baseColor0;
            iceColor2 = getIceColor((s32)baseColorHook);
            baseColor1 = *iceColor2 << 0x18 | (((iceColor2[3] | (s32)&sPlayerMgr & ~0xFF) & ~0xFF00 | iceColor2[2] << 8 & 0xFF00) & ~0xFF0000 | iceColor2[1] << 16 & 0xFF0000) & 0xFFFFFF;
            constantColor2 = &mBaseColorHook->mColors[1];
            constantColor2->mIsUsed = true;
            field<s32>(constantColor2, 0x0) = baseColor1;
            mFreezeFramesMax = 0x78;
            mFreezeStep = 0.008333334f;
            mFreezeFrames = 0;
            mState = cMassShrubState_Frozen;
            goto L94;
        case cHitKind_SwordBeam: case cHitKind_Bomb:
            mState = cMassShrubState_Cut;
            break;
        case cHitKind_Arrow: case cHitKind_Hammer: case cHitKind_HookShot: case cHitKind_Tornado: case cHitKind_ShockWave:
            if ((u32)(mTiltSpeed + 0xB60B5F) >= 0x16C16BF) goto L94;
            if (*kind == cHitKind_Body) {
                if (mWaitFrames != 0) goto L94;
                sead::Vector3f* playerVelocity2 = sPlayerMgr->mPlayerVelocity;
                if (playerVelocity2->x == 0.0f && playerVelocity2->y == 0.0f && playerVelocity2->z == 0.0f) goto L94;
            }
            mWaitFrames = 0x3C;
            mIsShaking = true;
            mTiltSpeed = (s32)(s32)0xF6C16C17;
            toPlayer.setSub(*sPlayerMgr->mPlayerPosition, mStartPosition);
            mTiltDirection = angleOf(toPlayer);
            goto L94;
        case cHitKind_Object: case cHitKind_Rod: case cHitKind_Shield: case cHitKind_Sword: case cHitKind_Boomerang: case cHitKind_Net: default:
            goto L94;
        }
        mIsShaking = false;
    L94:;
        if (mIsShaking) {
            if (!updateShake() && mSwordCheck.mPushFrames == 0) mIsShaking = false;
            ActorModel* topModel2 = mTopModel;
            topModel2->mFlags |= 0x40000000;
            ActorModel* baseModel2 = mBaseModel;
            baseModel2->mFlags |= 0x40000000;
            makeMatrixY(&baseModel2->mMatrix, mTiltDirection, position);
            makeMatrixY(&topModel2->mMatrix, mTiltDirection, position);
            makeRotation(&matrix34f, mTiltAngle, 0, 0);
            multiplyMatrix(&baseModel2->mMatrix, &baseModel2->mMatrix, &matrix34f);
            makeRotation(&twistMatrix, 0, mTwistAngle - mTiltDirection, 0);
            multiplyMatrix(&baseModel2->mMatrix, &baseModel2->mMatrix, &twistMatrix);
            makeRotation(&matrix34f2, mTiltAngle, 0, 0);
            multiplyMatrix(&topModel2->mMatrix, &topModel2->mMatrix, &matrix34f2);
            makeRotation(&twistMatrix2, 0, mTwistAngle - mTiltDirection, 0);
            multiplyMatrix(&topModel2->mMatrix, &topModel2->mMatrix, &twistMatrix2);
            mTopModel->updateMatrix();
            mBaseModel->updateMatrix();
        }
    } else if (sPlayerMgr->isBracingSword()) {
        mWaitFrames = 5;
        mState = cMassShrubState_CutWait;
    } else {
        mState = cMassShrubState_Cut;
    }
}

bool MassShrubUnit::onTouch(ContactInfo* contact)
{
    mTouchInfo->add(NULL, contact);
    return false;
}

bool MassShrubUnit::updateShake()
{
    s32 tiltSpeed = mTiltSpeed;
    if (tiltSpeed != 0) {
        s32 nextSpeed = toInt((f32)-mTargetTilt * 0.3f) + tiltSpeed;
        mTiltSpeed = nextSpeed;
        f32 dampedSpeed = (f32)nextSpeed * 0.75f;
        s32 roundedSpeed = toInt(dampedSpeed);
        if ((f32)roundedSpeed != dampedSpeed && !(0.0f <= dampedSpeed)) roundedSpeed--;
        mTiltSpeed = roundedSpeed;
        s32 nextTilt = roundedSpeed + mTargetTilt;
        mTargetTilt = nextTilt;
        mTargetTwist = nextTilt;
    }
    s32 isMoving = 0;
    if (mTiltAngle != mTargetTilt || (u32)absAngle(&mTiltAngle) > 0x2222222) {
        isMoving = 1;
        chaseRate(&mTiltAngle, mTargetTilt, 0x5B05B0, 0x16C16C1, 0.1f);
    }
    s32 targetTwist = mTargetTwist;
    if (mTwistAngle != targetTwist) {
        isMoving = 1;
        chaseRate(&mTwistAngle, targetTwist, 0x16C16C1, 0x4444444, 0.001f);
    }
    return isMoving;
}

MassShrubUnit::MassShrubUnit()
{
    f32 x;
    mState = cMassShrubState_Idle;
    unk4 = 0;
    mBaseModel = NULL;
    mTopModel = NULL;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mStartPosition.x = sead::Vector3f::zero.x;
    mStartPosition.y = y;
    mStartPosition.z = z;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mPosition.x = sead::Vector3f::zero.x;
    mPosition.y = y2;
    mPosition.z = z2;
    f32 y3 = sead::Vector3f::zero.y;
    f32 z3 = sead::Vector3f::zero.z;
    mVelocity.x = sead::Vector3f::zero.x;
    mVelocity.y = y3;
    mVelocity.z = z3;
    f32 y4 = sead::Vector3f::zero.y;
    f32 z4 = sead::Vector3f::zero.z;
    mDirection.x = sead::Vector3f::zero.x;
    mBounceSpeed = 0.0f;
    mSpeed = 0.0f;
    mFadeSpeed = 0.001f;
    mAlpha = 1.0f;
    mDirection.y = y4;
    mDirection.z = z4;
    mTargetAngle = 0;
    mAngleX = 0;
    mAngleY = 0;
    mAngleZ = 0;
    mRollSpeed = 0;
    mTiltSpeed = 0;
    mTargetTilt = 0;
    mTargetTwist = 0;
    mTiltDirection = 0;
    mTiltAngle = 0;
    mTwistAngle = 0;
    mBody = NULL;
    mTouchBody = NULL;
    mFlyDelay = 3;
    mWaitFrames = 0;
    mFreezeFrames = 0;
    mFreezeFramesMax = 0;
    mFreezeStep = 1.0f;
    mSwordCheck.mPushFrames = 0;
    mSwordCheck.mIsHit = false;
    mTopColorHook = NULL;
    mBaseColorHook = NULL;
    mOriginalColor = -1;
    mOriginalColor2 = -1;
    s32 v = data_0069E840;
    x = data_0069E83C;
    mHitDelegate.mOwner = this;
    (f32&)mHitDelegate.mFunction[0] = x;
    mHitDelegate.mFunction[1] = v;
    f32 x2 = data_0069E844;
    f32 x3 = data_0069E848;
    mTouchDelegate.mOwner = this;
    (f32&)mTouchDelegate.mFunction[0] = x2;
    (f32&)mTouchDelegate.mFunction[1] = x3;
    mHitInfo = NULL;
    mTouchInfo = NULL;
    mRollsReversed = false;
    mIsShaking = false;
}

void MassShrubBase::calc()
{
    sead::Vector3f work;
    s32 string[3];
    s32 v29;
    s32 nextState;
    s32 unit;
    s32 v26;
    MassShrubUnit* cutUnit;
    s32 nextState2;
    s32 i = 0;
    s32 blockIndex = i;
    s32 size = mUnits.mSize;
    MassShrubUnit* buffer = mUnits.mBuffer;
    if (size != 0) {
        do {
            s32 v2 = i * 9;
            s32 ptrNum = mBlocks.mPtrNum;
            s32 v3 = v2 * 3;
            sead::Vector3f* cameraPosition = &sCameraMgr->mCamera->mPosition;
            MassBlock* block = mBlocks.at(blockIndex);
            f32 distanceX = block->mPosition.x - cameraPosition->x;
            f32 distanceZ = block->mPosition.z - cameraPosition->z;
            if (distanceX >= -20.0f && distanceX <= 20.0f && distanceZ >= -20.0f && distanceZ <= 20.0f) {
                MassShrubUnit* massShrubUnit = (MassShrubUnit*)((u8*)buffer + v3 * 8);
                MassShrubState state = massShrubUnit->mState;
                if (state == cMassShrubState_Idle) {
                    CollisionShape* collisionShape = massShrubUnit->mBody->mShape;
                    massShrubUnit->mSwordCheck.update(&((u32)ptrNum > (u32)blockIndex ? mBlocks.unsafeAt(blockIndex) : NULL)->mPosition);
                    s32 v6 = i * 9;
                    checkHitInRoom(collisionShape, (ContactDelegate*)((u8*)buffer + v6 * 24 + 0xAC), 0x1F00, NULL, NULL);
                    s32 v9 = i * 9;
                    s32 v10 = (s32)((u8*)buffer + v9 * 24);
                    checkHitInRoom((CollisionShape*)field<s32>(field<s32>(v10, 0x80), 0x18), (ContactDelegate*)(v10 + 0xBC), 0x100, NULL, NULL);
                    s32 v13 = i * 9;
                    MassShrubUnit* massShrubUnit2 = (MassShrubUnit*)((u8*)buffer + v13 * 24);
                    field<u8>(&work, 0x0) = massShrubUnit2->mHitInfo->mKind;
                    massShrubUnit2->checkHit((HitKind*)&work, &(mBlocks.at(blockIndex))->mPosition);
                    s32 v16 = i * 9;
                    s32 v17 = (s32)((u8*)buffer + v16 * 24);
                    if (field<u8>(v17, 0x0) == 2) {
                        s8 hitKind = field<s8>(&work, 0x0);
                        if (hitKind != 1) {
                            if (hitKind == 5 || hitKind == 6) {
                                new (((sead::SafeString*)string)) sead::SafeString("SE_Shrub_CUT");
                                playSEAt("SE_Shrub_CUT", (sead::Vector3f*)(v17 + 0x1C), NULL);
                                goto L1CB;
                            }
                            if (hitKind != 0xF) goto L1CB;
                        }
                        new (((sead::SafeString*)string)) sead::SafeString("SE_Shrub_BREAK");
                        playSEAt("SE_Shrub_BREAK", (sead::Vector3f*)(v17 + 0x1C), NULL);
                    }
                } else {
                    if (state != cMassShrubState_CutWait) {
                        if (state == cMassShrubState_Cut) {
                            cutUnit = massShrubUnit;
                            sCollisionMgr->removeBody(massShrubUnit->mBody);
                            sCollisionMgr->removeBody(cutUnit->mTouchBody);
                            cutUnit->mDirection.setSub(cutUnit->mStartPosition, *sPlayerMgr->mPlayerPosition);
                            cutUnit->mDirection.normalize();
                            cutUnit->mVelocity.y = 0.3f;
                            cutUnit->mBounceSpeed = 0.3f;
                            cutUnit->mSpeed = 0.2f;
                            f32 x39 = -cutUnit->mDirection.y;
                            f32 x40 = -cutUnit->mDirection.z;
                            work.x = -cutUnit->mDirection.x;
                            work.y = x39;
                            work.z = x40;
                            cutUnit->mTargetAngle = angleOf(work);
                            cutUnit->mRollSpeed = sMassShrubRollSpeed;
                            u32 roll = sPadMgr->mRandom.getU32();
                            if ((s32)(roll & 1) != 0) cutUnit->mRollsReversed = true;
                            ActorModel* baseModel = cutUnit->mBaseModel;
                            baseModel->setPriority(0x25);
                            nextState2 = 3;
                        } else {
                            if (state == cMassShrubState_Fly) {
                                massShrubUnit->updateFly();
                                goto L1CB;
                            }
                            if (state == cMassShrubState_Frozen) {
                                checkHitInRoom(massShrubUnit->mBody->mShape, (ContactDelegate*)&massShrubUnit->mHitDelegate, 0x1F00, NULL, NULL);
                                s32 v46 = i * 9;
                                unit = (s32)((u8*)buffer + v46 * 24);
                                s8 hitKind2 = field<s8>(field<s32>(unit, 0xCC), 0x21);
                                if (hitKind2 != 6) {
                                    if (hitKind2 > 6) {
                                        if (hitKind2 != 8 && hitKind2 != 0xD && hitKind2 != 0xF) goto L123;
                                    } else if (hitKind2 != 1 && hitKind2 != 3 && hitKind2 != 5) {
                                        goto L123;
                                    }
                                }
                                field<u8>(unit, 0x0) = 5;
                            L123:;
                                s32 freezeFrames = field<s32>(unit, 0x8C);
                                if ((u32)freezeFrames < (u32)field<s32>(unit, 0x90)) {
                                    field<s32>(unit, 0x8C) = freezeFrames + 1;
                                    goto L1CB;
                                }
                                nextState = 5;
                                goto LBB;
                            }
                            if (state == cMassShrubState_BreakIce) {
                                ((EventPlayer*)((u8*)((u32)mBlockEvents.mPtrNum > (u32)blockIndex ? mBlockEvents.mPtrs[blockIndex] : NULL) + 0x4))->setVariation(0);
                                void* p = (u32)mBlockEvents.mPtrNum > (u32)blockIndex ? mBlockEvents.mPtrs[blockIndex] : NULL;
                                vcall<void>(p, 0x40);
                                s32 v52 = i * 9;
                                (s32&)work.y = (s32)"SE_Shrub_BREAK_ICE";
                                playSEAt("SE_Shrub_BREAK_ICE", (sead::Vector3f*)((u8*)buffer + v52 * 24 + 0x1C), NULL);
                                s32 v55 = i * 9;
                                s32 brokenUnit = (s32)((u8*)buffer + v55 * 24);
                                s32 v57 = field<s32>(brokenUnit, 0xA0);
                                field<u8>(v57, 0x3D) = 1;
                                field<s32>(v57, 0x39) = field<s32>(brokenUnit, 0xA4);
                                s32 v58 = field<s32>(brokenUnit, 0xA0) + 0x3E;
                                field<u8>(v58, 0x4) = 1;
                                field<s32>(v58, 0x0) = field<s32>(brokenUnit, 0xA8);
                                sCollisionMgr->removeBody((CollisionBody*)field<s32>(brokenUnit, 0x7C));
                                sCollisionMgr->removeBody((CollisionBody*)field<s32>(brokenUnit, 0x80));
                                ((ActorModel*)field<s32>(brokenUnit, 0xC))->setVisible(false);
                                ((ActorModel*)field<s32>(brokenUnit, 0x8))->setVisible(false);
                                field<u8>(brokenUnit, 0x0) = 8;
                                goto L1CB;
                            }
                            if (state != cMassShrubState_Burn) {
                                if (state == cMassShrubState_BurnFade) {
                                    massShrubUnit->mTopModel->updateMatrix();
                                    massShrubUnit->mTopModel->mAlpha = massShrubUnit->mAlpha;
                                    massShrubUnit->mBaseModel->updateMatrix();
                                    massShrubUnit->mBaseModel->mAlpha = massShrubUnit->mAlpha;
                                    bool isFadedOut = chase(&massShrubUnit->mAlpha, 0.0f, 0.01f);
                                    if (!isFadedOut) goto L1CB;
                                    massShrubUnit->mTopModel->setVisible(false);
                                    massShrubUnit->mBaseModel->setVisible(false);
                                    massShrubUnit->mState = cMassShrubState_Gone;
                                    goto L1CB;
                                }
                                if (state != cMassShrubState_Gone) goto L1CB;
                                xlink::UserInstanceELink* userInstanceELink2 = (xlink::UserInstanceELink*)field<s32>((u32)mBlockEvents.mPtrNum > (u32)blockIndex ? mBlockEvents.mPtrs[blockIndex] : NULL, 0x24);
                                if (userInstanceELink2) userInstanceELink2->fadeAll();
                                s32 v87 = i * 9;
                                s32 goneUnit = (s32)((u8*)buffer + v87 * 24);
                                s32 v89 = field<s32>(goneUnit, 0x9C);
                                field<u8>(v89, 0x3D) = 1;
                                field<s32>(v89, 0x39) = field<s32>(goneUnit, 0xA4);
                                s32 v90 = i * 9;
                                s32 v91 = (s32)((u8*)buffer + v90 * 24);
                                s32 v92 = field<s32>(v91, 0x9C) + 0x3E;
                                field<u8>(v92, 0x4) = 1;
                                field<s32>(v92, 0x0) = field<s32>(v91, 0xA8);
                                goto L1CB;
                            }
                            (s32&)work.y = (s32)"SE_Shrub_BURN";
                            playSEAt("SE_Shrub_BURN", &massShrubUnit->mPosition, NULL);
                            xlink::UserInstanceELink* userInstanceELink = (xlink::UserInstanceELink*)field<s32>((u32)mBlockEvents.mPtrNum > (u32)blockIndex ? mBlockEvents.mPtrs[blockIndex] : NULL, 0x24);
                            if (userInstanceELink) xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((sead::SafeString*)string), userInstanceELink, "Burn");
                            s32 v71 = i * 9;
                            cutUnit = (MassShrubUnit*)((u8*)buffer + v71 * 24);
                            sCollisionMgr->removeBody(cutUnit->mBody);
                            sCollisionMgr->removeBody(cutUnit->mTouchBody);
                            nextState2 = 7;
                        }
                        cutUnit->mState = (MassShrubState)nextState2;
                        goto L1CB;
                    }
                    if (field<s32>(buffer, v3 * 8 + 0x88) != 0) {
                        massShrubUnit->mWaitFrames--;
                        s32 v23 = i * 9;
                        if (field<s32>(buffer, v23 * 24 + 0x88) != 0) goto L1CB;
                    }
                    sPlayerMgr->startSwordCompete();
                    v26 = i * 9;
                    (s32&)work.y = (s32)"SE_Shrub_CUT";
                    playSEAt("SE_Shrub_CUT", (sead::Vector3f*)((u8*)buffer + v26 * 24 + 0x1C), NULL);
                    v29 = i * 9;
                    nextState = 2;
                    unit = (s32)((u8*)buffer + v29 * 24);
                LBB:;
                    field<u8>(unit, 0x0) = nextState;
                }
            L1CB:;
                s32 v93 = i * 9;
                ((HitInfo*)field<s32>(buffer, v93 * 24 + 0xCC))->reset();
                s32 v95 = i * 9;
                ((HitInfo*)field<s32>(buffer, v95 * 24 + 0xD0))->reset();
            }
            i++;
            blockIndex++;
        } while (i != size);
    }
}
