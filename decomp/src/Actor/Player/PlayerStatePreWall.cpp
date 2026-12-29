#include "Actor/Player/PlayerStatePreWall.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/SandDiverParts.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateChange.hpp"
#include "Actor/Player/PlayerStateDash.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMove.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Camera/SceneCameraParam.hpp"
#include "Collision/WallTracerPolygons.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/Event.hpp"
#include "Event/WaitEvent.hpp"
#include "Gfx/FilterMgrExtra.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Math/Angle.hpp"
#include "Math/InterpolateHermite.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern f32 data_00708B3C;
extern s32 data_00708B4C;

void PlayerObject::setPositions(sead::Vector3f* prevPosition, sead::Vector3f* position)
{
    f32 y = prevPosition->y;
    f32 z = prevPosition->z;
    f32 x = position->x;
    f32 y2 = position->y;
    f32 z2 = position->z;
    mPrevPosition.x = prevPosition->x;
    mPrevPosition.y = y;
    mPrevPosition.z = z;
    f32 y3 = prevPosition->y;
    f32 z3 = prevPosition->z;
    mPosition.x = prevPosition->x;
    mPosition.y = y3;
    mPosition.z = z3;
    mPosition.x = x;
    mPosition.y = y2;
    mPosition.z = z2;
}

void toggleCameraWallMode()
{
    MainCamera* camera = sCameraMgr->mCamera;
    camera->mHoldFlags &= ~1;
    camera->toggleWallMode();
}

void PlayerStatePreWall::enter(PlayerStateChange* change)
{
    s32 b70[17];
    xlink::HandleELink* handleELink;
    s32 v12;
    s32 v13;
    f32 x;
    mMover->mGravityRate = 0.0f;
    s16 state = change->mState;
    if (state == 0x67) {
        sSoundMgr->playSystemSE("SE_PL_WALL_IN", NULL);
        sEffectSystem->setGroupVisible(false, 0xB);
        mPlayer->throwCarried((sead::Vector3f*)&sead::Vector3f::zero, 0);
        sead::Vector3f* velocity = mVelocity;
        velocity->x = 0.0f;
        velocity->z = 0.0f;
        copy<3>(&mWallNormal, (void*)change->mArg);
        copy<3>(&mWallPosition, &change->mArg[3]);
        mWallActorId = change->mArg[6];
        PlayerObject* player = mPlayer;
        s32 levels = player->mItems.mLevels[31];
        if (levels != 2) {
            if (levels == 3) {
                handleELink = &mEffect;
                if (!player->mEventPlayer.mEffects) goto L7A;
                xlink::EventELink* event2 = handleELink->mEvent;
                if (event2 && event2->mId == handleELink->mId) event2->fade();
                xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)b70 + 8), player->mEventPlayer.mEffects, "ToImageB");
                v12 = field<s32>(b70, 0x8);
                v13 = field<s32>(b70, 0xC);
            } else {
                if (levels != 4) goto L7C;
                handleELink = &mEffect;
                if (!player->mEventPlayer.mEffects) goto L7A;
                xlink::EventELink* event3 = handleELink->mEvent;
                if (event3 && event3->mId == handleELink->mId) event3->fade();
                xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)b70, player->mEventPlayer.mEffects, "ToImageR");
                v12 = field<s32>(b70, 0x0);
                v13 = field<s32>(b70, 0x4);
            }
            handleELink->mEvent = (xlink::EventELink*)v12;
            handleELink->mId = v13;
            goto L7C;
        }
        handleELink = &mEffect;
        if (player->mEventPlayer.mEffects) {
            xlink::EventELink* event = handleELink->mEvent;
            if (event && event->mId == handleELink->mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)b70 + 8), player->mEventPlayer.mEffects, "ToImageG");
            copy<2>(handleELink, (void*)((s32)b70 + 8));
            goto L7C;
        }
    L7A:;
        handleELink->mEvent = NULL;
        handleELink->mId = 0;
    L7C:;
        mEffect.setMatrixFromNormal(&mWallNormal, &mWallPosition, 1.0f);
        if (0 == 0) {
            unk74 = 2;
            mNeedsCamera = true;
            mIsCameraOut = false;
            mIsCameraIn = true;
        }
        s32 wallAngle = angleOf(mWallNormal);
        mPlayer->mWallInfo.mNormal = mWallNormal;
        mPlayer->mWallInfo.mActorId = mWallActorId;
        u8 side = mStateMgr->mWallInSide;
        if (side == 0) {
            s32* angle = mAngle;
            mWallInfo->mIsFlipped = turnAlongWall(angle, wallAngle, *angle);
        } else {
            mWallInfo->mIsFlipped = side == 1 ? 1 : 0;
        }
        sFilterMgr->suspendExtraFilter(true, -1);
        return;
    }
    if (state == 0x68) {
        mIsOutByInput = true;
        s32 anim = mMover->mFresco->mModelIndex == 1 ? 0x85 : (mPlayer->mWallInfo.mIsFlipped ? 0x83 : 0x84);
        PlayerModel* model = mModel;
        field<s32>(b70, 0x0) = 6;
        model->mUpperAnim.play((PlayerAnimId)anim, true, true, field<s32>(b70, 0x0));
        field<s32>(b70, 0x0) = 6;
        model->mLowerAnim.play((PlayerAnimId)anim, true, true, field<s32>(b70, 0x0));
        mWallActorId = mPlayer->mWallInfo.mActorId;
    } else if (state != 0x69 && state != 0x6A) {
        return;
    }
    sSoundMgr->playSystemSE("SE_PL_WALL_OUT", NULL);
    if ((u16)change->mState == 0x69) {
        mModel->setFace(1);
        sSoundMgr->playRandomVoice("SE_PV_WALL_OUT_FORCE", NULL);
        new (b70) sead::SafeString("SE_PL_WALL_OUT_FORCE");
        sSoundMgr->playSystemSE("SE_PL_WALL_OUT_FORCE", NULL);
    }
    if ((u16)change->mState == 0x6A) {
        mModel->setFace(1);
        mPlayer->addLife(change->mArg[7], 1);
        mModel->stopGlow();
        mModel->startGlow();
        sSoundMgr->playSystemSE("SE_PL_DAMAGE", NULL);
        sSoundMgr->playRandomVoice("SE_PV_DAMAGE", NULL);
        new (b70) sead::SafeString("SE_PL_WALL_OUT_FORCE");
        sSoundMgr->playSystemSE("SE_PL_WALL_OUT_FORCE", NULL);
    }
    PlayerObject* player2 = mPlayer;
    mWallNormal = player2->mWallInfo.mNormal;
    mWallNormal.normalize();
    *mAngle = angleOf(mWallNormal);
    mPrevOffset.x = 0.0f;
    mPrevOffset.y = 0.0f;
    mPrevOffset.z = 0.0f;
    ((sead::Vector3f*)((s32)b70 + 4))->setMul(mWallNormal, (u16)change->mState != 0x6A ? 0.5f : 2.0f);
    copy<3>(&mOutOffset, (void*)((s32)b70 + 4));
    PlayerObject* player3 = mPlayer;
    if ((player3->mWallTracer->mAttribute & 0x7E0) == 0x2E0) {
        if (!player3->mEventPlayer.mEffects) {
            mEffect.mEvent = NULL;
            mEffect.mId = 0;
        } else {
            xlink::EventELink* event4 = mEffect.mEvent;
            if (event4 && event4->mId == mEffect.mId) event4->fade();
            xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)b70 + 8), player3->mEventPlayer.mEffects, "WallOutGrass");
            copy<2>(&mEffect, (void*)((s32)b70 + 8));
        }
        sSoundMgr->playSystemSE("SE_PL_WALL_OUT_GRASS", NULL);
    } else if (!player3->mEventPlayer.mEffects) {
        mEffect.mEvent = NULL;
        mEffect.mId = 0;
    } else {
        xlink::EventELink* event5 = mEffect.mEvent;
        if (event5 && event5->mId == mEffect.mId) event5->fade();
        xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)b70 + 8), player3->mEventPlayer.mEffects, "WallOut");
        copy<2>(&mEffect, (void*)((s32)b70 + 8));
    }
    mEffect.setMatrixFromNormal(&mWallNormal, mPosition, 1.0f);
    copy<3>((void*)((s32)b70 + 0x28), mPosition);
    ((sead::Vector3f*)b70)->setMul(mWallNormal, 0.5f);
    copy<3>((void*)((s32)b70 + 0x34), b70);
    ((sead::Vector3f*)b70)->setAdd(*(sead::Vector3f*)((s32)b70 + 0x28), *(sead::Vector3f*)((s32)b70 + 0x34));
    copy<3>((void*)((s32)b70 + 0xC), b70);
    mPlayer->setPositions((sead::Vector3f*)((s32)b70 + 0xC), (sead::Vector3f*)((s32)b70 + 0x28));
    mPlayer->mWallScaleGoal = 1.0f;
    mLandTimer = 0;
    if (field<u8>(mStateMgr, 0x96) == 0) {
        toggleCameraWallMode();
    } else {
        MainCamera* camera = sCameraMgr->mCamera;
        camera->mHoldFlags &= ~1;
        field<s32>(mStateMgr, 0x90) = 1;
    }
    PlayerObject* player4 = mPlayer;
    if (field<u8>(player4, 0x6BA) == 0) {
        field<u8>(player4, 0x6BA) = 1;
        mNeedsCamera = true;
        mIsCameraOut = true;
        mIsCameraIn = false;
    }
    sFilterMgr->resumeExtraFilter(-1);
}

void PlayerStatePreWall::onEventCalc(Event* event)
{
    if (mNeedsCamera) {
        requestCamera(mIsCameraOut, mIsCameraIn);
        mNeedsCamera = false;
        mIsCameraOut = false;
        mIsCameraIn = false;
    }
}

void PlayerStatePreWall::requestCamera(bool isOut, bool isIn)
{
    CameraParam cameraParam;
    sead::Vector3f lookAt;
    lookAt = *mPosition;
    f32 angleX = flt(sCameraParams[3].mAngleX);
    f32 angleY = flt(sCameraParams[3].mAngleY);
    f32 distance = sCameraParams[3].mDistance;
    f32 levelDistance = sCameraParams[3].mStereoParam.mLevelDistance;
    f32 factor = sCameraParams[3].mStereoParam.mFactor;
    f32 x = data_00708B3C;
    f32 x2 = sCameraParams[3].mAtOffset.x;
    cameraParam.mFovy = sCameraParams[3].mFovy;
    (f32&)cameraParam.mAngleX = angleX;
    (f32&)cameraParam.mAngleY = angleY;
    cameraParam.mDistance = distance;
    cameraParam.mStereoParam.mLevelDistance = levelDistance;
    cameraParam.mStereoParam.mFactor = factor;
    field<f32>(&cameraParam, 0x18) = x;
    cameraParam.mAtOffset.x = x2;
    f32 y = sCameraParams[3].mAtOffset.y;
    f32 z = sCameraParams[3].mAtOffset.z;
    field<s32>(&cameraParam, 0x28) = data_00708B4C;
    cameraParam.mAtOffset.y = y;
    cameraParam.mAtOffset.z = z;
    s32 v2 = isOut;
    s32 v3 = 0;
    cameraParam.mAngleY = angleOf(mWallNormal);
    if (v2 == v3) {
        v2 = isIn;
        v3 = 0;
        if (v2 == v3) {
            lookAt.y += 1.5f;
            lookAt.setAdd(lookAt, mCameraOffset);
            CameraMgr* sCameraMgr2 = sCameraMgr;
            SceneCameraParam* sceneParam = sCameraMgr2->mSceneParam;
            MainCamera* camera = sCameraMgr2->mCamera;
            cameraParam.mFovy = flt(sceneParam->mFovy);
            cameraParam.mAngleX = degToAngle(sceneParam->mAngleX);
            cameraParam.mDistance = camera->mDistance;
        }
    } else {
        lookAt.y += 0.7f;
    }
    PlayerStateMgr* stateMgr = mStateMgr;
    if ((isIn & ~isOut) == 0) {
        CameraEvent* cameraEvent = stateMgr->mStateCameraEvent;
        if (cameraEvent) cameraEvent->requestWithCamera(&lookAt, &cameraParam, false);
    } else {
        WaitEvent* waitEvent = stateMgr->mWaitEvent;
        if (waitEvent) waitEvent->request(0x28);
    }
}

void PlayerStatePreWall::execute(PlayerStateId state, bool isInEvent)
{
    s32 b6c[17];
    s32 nextState;
    f32 tiltRate;
    f32 x;
    if ((u32)mStateMgr->mStateTimer < 5) sWorldRenderer->mCanUseCullingThread = false;
    if (state == cPlayerState_PreWallIn) {
        mMover->mGravityRate = 0.0f;
        mVelocity->y = 0.0f;
        if (mStateMgr->mStateTimer == 3) sCameraMgr->mCamera->toggleWallMode();
        mModel->mTiltRate = 0.0f;
        mEffect.setMatrixFromNormal(&mWallNormal, &mWallPosition, 1.0f);
        ((sead::Vector3f*)b6c)->setMul(mWallNormal, 0.4f);
        copy<3>((void*)((s32)b6c + 0x1C), b6c);
        ((sead::Vector3f*)b6c)->setAdd(mWallPosition, *(sead::Vector3f*)((s32)b6c + 0x1C));
        f32 x16 = field<f32>(b6c, 0x0);
        f32 x17 = field<f32>(b6c, 0x4);
        f32 x18 = field<f32>(b6c, 0x8);
        s32 wallAngle = angleOf(mWallNormal);
        approach(mAngle, wallAngle + (s32)(s32)0x80000000, 0.2f);
        sead::Vector3f* position = mPosition;
        field<f32>(b6c, 0x28) = x16;
        field<f32>(b6c, 0x2C) = x17;
        field<f32>(b6c, 0x30) = x18;
        ((sead::Vector3f*)((s32)b6c + 0x34))->setSub(*(sead::Vector3f*)((s32)b6c + 0x28), *position);
        copy<3>((void*)((s32)b6c + 16), (void*)((s32)b6c + 0x34));
        ((sead::Vector3f*)((s32)b6c + 0x34))->setMul(*(sead::Vector3f*)((s32)b6c + 16), 0.2f);
        copy<3>(b6c, (void*)((s32)b6c + 0x34));
        position->setAdd(*position, *(sead::Vector3f*)b6c);
        s32 frame_ = toUInt(mModel->mUpperAnim.getFrame());
        if (frame_ == toUInt(mModel->mUpperAnim.getEndFrame() - 1.0f)) {
            unk76 = 1;
            mPlayer->mWallScaleGoal = 0.0f;
            mHasEnteredWall = true;
        }
        if (mModel->mUpperAnim.isFinished()) {
            sead::Matrix33f* matrix33f = &mPlayer->mWallTracer->mAxes;
            matrix33f->m[0][0] = -matrix33f->m[0][0];
            matrix33f->m[0][1] = -matrix33f->m[0][1];
            matrix33f->m[0][2] = -matrix33f->m[0][2];
            matrix33f->m[2][0] = -matrix33f->m[2][0];
            matrix33f->m[2][1] = -matrix33f->m[2][1];
            matrix33f->m[2][2] = -matrix33f->m[2][2];
            if (!(mInput->mStickPower > 0.0f)) goto L9C;
            goto L9A;
        }
    } else if ((state == cPlayerState_PreWallOut || state == cPlayerState_PreWallOutForce || state == cPlayerState_PreWallOutForceDamege) && !checkFall()) {
        if ((u32)mStateMgr->mStateTimer <= 0xF) mVelocity->y = 0.0f;
        PlayerMover* mover = mMover;
        u8 flags = mover->mGround.mFlags;
        if ((flags & 1) == 0 && (flags & 8) == 0 && !mover->mCountsAsOnGround) {
            s32 landTimer = mLandTimer;
            if (landTimer >= 0) mLandTimer = landTimer + 1;
        }
        *mAngle = angleOf(mWallNormal);
        if (!mIsOutByInput) {
            PlayerModel* model = mModel;
            if (model->mLowerAnim.getFrame() > 60.0f) {
                tiltRate = 1.0f;
            } else {
                tiltRate = 0.0f;
            }
            model->mTiltRate = tiltRate;
        }
        PlayerMover* mover2 = mMover;
        s32 v11 = degToAngle(22.5f) + *mAngle;
        s32 v12 = (u32)v11 >> 0x1D;
        if (v12 != 0) v12 = 1;
        mover2->mIsBodyCheckEnabled = v12;
        Actor* actor = sActorMgr->mTable.findById(mWallActorId);
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId == cActorId_ObjSandPillar) mMover->mIgnoredActorId = mWallActorId;
        }
        if ((u32)mStateMgr->mStateTimer <= 0xF) {
            Actor* actor2 = sActorMgr->mTable.findById(mWallActorId);
            Actor* actor3 = sead::DynamicCast<Actor>(actor2);
            if (actor3) {
                field<f32>(b6c, 0x0) = 0.0f;
                field<f32>(b6c, 0x4) = 0.0f;
                field<f32>(b6c, 0x8) = 0.0f;
                actor3->getMove((sead::Vector3f*)b6c, mPosition);
                sead::Vector3f* position2 = mPosition;
                position2->setAdd(*position2, *(sead::Vector3f*)b6c);
                mOutOffset.setAdd(mOutOffset, *(sead::Vector3f*)b6c);
            }
        }
        f32 outRate = (f32)(u32)mStateMgr->mStateTimer * 0.06666667f;
        field<f32>(b6c, 0x18) = 0.0f;
        field<f32>(b6c, 0x1C) = 0.0f;
        field<f32>(b6c, 0x20) = 0.0f;
        if (outRate > 1.0f) outRate = 1.0f;
        interpolateHermite((sead::Vector3f*)b6c, (sead::Vector3f*)((s32)b6c + 0x18), &mOutOffset, outRate, 0.0f, 0.0f, 1.0f, 0.0f);
        sead::Vector3f* position3 = mPosition;
        ((sead::Vector3f*)((s32)b6c + 0x28))->setSub(*(sead::Vector3f*)b6c, mPrevOffset);
        copy<3>((void*)((s32)b6c + 0xC), (void*)((s32)b6c + 0x28));
        position3->setAdd(*position3, *(sead::Vector3f*)((s32)b6c + 0xC));
        mPrevOffset.x = field<f32>(b6c, 0x0);
        mPrevOffset.y = field<f32>(b6c, 0x4);
        mPrevOffset.z = field<f32>(b6c, 0x8);
        PlayerMover* mover3 = mMover;
        u8 flags2 = mover3->mGround.mFlags;
        if (((flags2 & 1) != 0 || (flags2 & 8) != 0 || mover3->mCountsAsOnGround) && mLandTimer > 0x1E) {
            sSoundMgr->playLandingSound();
            mLandTimer = -1;
        }
        if (mInput->mStickPower > 0.0f && (u32)mStateMgr->mStateTimer > 0x19) changeState(cPlayerState_Move);
        if (mModel->mLowerAnim.isFinished()) {
            PlayerMover* mover4 = mMover;
            u8 flags3 = mover4->mGround.mFlags;
            if ((flags3 & 1) != 0 || (flags3 & 8) != 0 || mover4->mCountsAsOnGround) {
                if (!(mInput->mStickPower > 0.0f)) goto L9C;
                goto L9A;
            }
        }
    }
    return;
L9C:;
    nextState = 0;
    goto L9D;
L9A:;
    nextState = 1;
L9D:;
    changeState((PlayerStateId)nextState);
}

PlayerStatePreWall::PlayerStatePreWall(PlayerStateArg* arg)
    : PlayerState(arg)
{
    unk70 = 0;
    mHasEnteredWall = false;
    mIsOutByInput = false;
    unk74 = 0;
    unk76 = 0;
    unk78 = 0;
    mWallNormal.x = 0.0f;
    mWallNormal.y = 0.0f;
    mWallNormal.z = 0.0f;
    mWallPosition = *mPosition;
    mWallActorId = 0;
    mCameraOffset.x = 0.0f;
    mCameraOffset.y = 0.0f;
    mCameraOffset.z = 0.0f;
    mNeedsCamera = false;
    mIsCameraOut = false;
    mIsCameraIn = false;
    mEffect.mEvent = NULL;
    mLandTimer = -1;
    mOutOffset.x = 0.0f;
    mOutOffset.y = 0.0f;
    mOutOffset.z = 0.0f;
}

PlayerStatePreWall::~PlayerStatePreWall()
{
    mModel->mTiltRate = 1.0f;
    mMover->mIsBodyCheckEnabled = true;
    sEffectSystem->setGroupVisible(true, 0xB);
    if (mHasEnteredWall) {
        s32 wallAngle = angleOf(mWallNormal);
        mPlayer->mWallInfo.mNormal = mWallNormal;
        mPlayer->mWallInfo.mActorId = mWallActorId;
        u8 side = mStateMgr->mWallInSide;
        if (side == 0) {
            s32* angle = mAngle;
            mWallInfo->mIsFlipped = turnAlongWall(angle, wallAngle, *angle);
        } else {
            mWallInfo->mIsFlipped = side == 1 ? 1 : 0;
        }
    }
    PlayerStateMgr* stateMgr = mStateMgr;
    if ((u16)stateMgr->mState == 0x6A) stateMgr->startBlinking(0);
    WaitEvent* waitEvent = mStateMgr->mWaitEvent;
    if (waitEvent) waitEvent->requestEnd();
}

xlink::HandleELink* xlink::HandleELink::setMatrixFromNormal(sead::Vector3f* normal, sead::Vector3f* position, f32 scale)
{
    sead::Vector3f product2;
    sead::Vector3f yAxis;
    sead::Vector3f xAxis;
    sead::Matrix34f matrix;
    sead::Vector3f product;
    sead::Vector3f up;
    xlink::EventELink* event = mEvent;
    if (event && event->mId == mId) {
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        f32 cosine = normal->x * 0.0f + normal->y * 1.0f + normal->z * 0.0f;
        if (!(cosine > 0.0f)) cosine = -cosine;
        if (cosine > 0.999f) {
            up.x = 1.0f;
            up.y = 0.0f;
        }
        crossProduct(&product, &up, normal);
        xAxis = product;
        xAxis.normalize();
        crossProduct(&product2, normal, &xAxis);
        yAxis = product2;
        yAxis.normalize();
        matrix.m[0][0] = xAxis.x;
        matrix.m[1][0] = xAxis.y;
        matrix.m[2][0] = xAxis.z;
        matrix.m[0][1] = yAxis.x;
        matrix.m[1][1] = yAxis.y;
        matrix.m[2][1] = yAxis.z;
        matrix.m[0][2] = normal->x;
        matrix.m[1][2] = normal->y;
        matrix.m[2][2] = normal->z;
        matrix.m[0][3] = position->x;
        matrix.m[1][3] = position->y;
        matrix.m[2][3] = position->z;
        mEvent->setMatrix(&matrix, scale);
    }
    return this;
}

// Sets the angle to the direction along the wall that is nearer to it; true for the one at -90 degrees.
bool turnAlongWall(s32* outAngle, s32 wallAngle, s32 angle)
{
    s32 isReversed;
    s32 difference = angle - (wallAngle + 0x40000000);
    if (angle - (wallAngle + 0x40000000) < 0) {
        if (difference == (s32)(s32)0x80000000) goto LA;
        difference = -difference;
    }
    if ((u32)difference <= 0x40000000) {
        *outAngle = wallAngle + 0x40000000;
        isReversed = 0;
        return isReversed;
    }
LA:;
    *outAngle = wallAngle + (s32)(s32)0xC0000000;
    isReversed = 1;
    return isReversed;
}

// Turns from one angle to another the short way, along a curve with the given slopes at its ends.
void hermiteAngle(s32* out, s32 from, s32 to, f32 startSlope, f32 endSlope, f32 rate)
{
    f32 fromDegrees = (f32)(u32)from * 8.381903e-8f;
    f32 x2 = (f32)(u32)to * 8.381903e-8f;
    f32 x3 = x2 - fromDegrees;
    if (x3 > 180.0f) {
        fromDegrees += 360.0f;
    } else if (x3 < -180.0f) {
        x2 += 360.0f;
    }
    f32 x4 = rate / 1.0f;
    f32 x5 = x4 * x4 - x4;
    f32 x6 = x4 * x4 - x5 * x4 * 2.0f;
    *out = degToAngle(fromDegrees - x6 * fromDegrees + x6 * x2 + (x5 * x4 - x5) * startSlope + x5 * x4 * endSlope);
}

bool chase(s32* value, s32 target, s32 step)
{
    if (step == (s32)(s32)0x80000000) {
        *value = target;
        return true;
    }
    s32 value2 = *value;
    s32 isReached = 0;
    s32 difference = target - value2;
    if (difference > step) {
        *value = value2 + step;
    } else {
        if (-step > difference) {
            target = value2 - step;
        } else {
            isReached = 1;
        }
        *value = target;
    }
    return isReached;
}

void approach(s32* value, s32 target, f32 rate)
{
    s32 value2 = *value;
    *value = toInt((f32)(target - value2) * rate) + value2;
}
