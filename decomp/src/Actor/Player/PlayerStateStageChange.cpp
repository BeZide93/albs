#include "Actor/Player/PlayerStateStageChange.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/AreaChangeScene.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Object/DoorBase.hpp"
#include "Actor/Object/InteractDoorBase.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerCameraTarget.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateChange.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMove.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Actor/TagSwitchSoundPlayer.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraRequest.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Camera/StairsCamera.hpp"
#include "Collision/ClipTriangle.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/DynamicMeshTriangle.hpp"
#include "Collision/WallTracerPolygons.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/BellEvent.hpp"
#include "Event/Event.hpp"
#include "Event/GameOverEvent.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Event/RoomChangeKind.hpp"
#include "Field/Course.hpp"
#include "Field/MapEntrance.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/DynamicMeshModel.hpp"
#include "Gfx/FilterMgrExtra.hpp"
#include "Gfx/GlassFilter.hpp"
#include "Gfx/H3dAnimPrimitive.hpp"
#include "Gfx/H3dCurve.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightFollower.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Layout/GameDrawVisitor.hpp"
#include "Layout/InOutWidget.hpp"
#include "Library/FaderTaskBaseTypes.hpp"
#include "Library/MathFrustumRotation.hpp"
#include "Library/OffsetListConstruct.hpp"
#include "Math/Angle.hpp"
#include "Math/FloatFunctions.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/BgmMgrTalkRestore.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/SequenceSoundHandleDetach.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "Sound/SoundSourceMgrFree.hpp"
#include "System/Container.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern u8 data_006A3490[];
extern f32 data_006A349C[];
extern f32 data_006A34A0[];
extern u8 data_006A3630[];
extern f32 data_006A363C[];
extern f32 data_006A3640[];
extern u8 data_00726954[];

s32 CameraMgr::requestStairs(CameraRequest* request, bool isUp, bool isArrival)
{
    return mCamera->requestStairs(request, isUp, isArrival);
}

void evaluateBone(H3dBoneTransform* out, H3dAnimation* animation, s32 element, f32 frame)
{
    f32 x = frame;
    f32 frameNum = animation->mFrameNum;
    if ((animation->mFlags & 1) == 0) {
        if (frameNum < x) {
            x = frameNum;
        } else if (x < 0.0f) {
            x = 0.0f;
        }
    } else {
        if (x < 0.0f) x = x + (floorF(-x / frameNum) + 1.0f) * frameNum;
        x = fmodF(x, frameNum);
    }
    evaluateBoneElement(animation, out, element, x);
}

void FaderMgr::pauseFaders(bool isPaused)
{
    for (s32 i = 0; (u32)i < 0xF; i++) {
        if (mFaders[i]->mFadeState != 0) {
            sead::FaderTaskBase* faders = mFaders[i];
            faders->pauseCalc(isPaused);
        }
    }
}

void GlassFilter::playMaterialAnim(s32 index)
{
    AnimRequest animRequest;
    Animator* animator = mAnimator;
    if (!animator || animator->mResourceNum <= index) return;
    animRequest.mTrackNum = 0;
    animRequest.mTrackNumMax = 3;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mTrackBuffer[0].mAnim = index;
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mAnimator->playIfChanged(&animRequest);
}

// Turns the flat model on the wall by half a turn around the wall's normal, to show it from the other side.
void WallTracer::turnModelOver(DynamicMeshModel* model)
{
    sead::Matrix34f matrix2;
    sead::Matrix34f matrix;
    sead::Quatf quatf;
    f32 x = -mTracePosition.x;
    f32 x2 = -mTracePosition.y;
    f32 x3 = -mTracePosition.z;
    matrix2.m[0][0] = 1.0f;
    matrix2.m[0][1] = 0.0f;
    matrix2.m[0][2] = 0.0f;
    matrix2.m[1][0] = 0.0f;
    matrix2.m[1][1] = 1.0f;
    matrix2.m[1][2] = 0.0f;
    matrix2.m[2][0] = 0.0f;
    matrix2.m[0][3] = x;
    matrix2.m[1][3] = x2;
    matrix2.m[2][1] = 0.0f;
    matrix2.m[2][2] = 1.0f;
    matrix2.m[2][3] = x3;
    matrix.m[0][3] = sead::Vector3f::zero.x;
    matrix.m[1][3] = sead::Vector3f::zero.y;
    matrix.m[2][3] = sead::Vector3f::zero.z;
    makeQuat(&quatf, (sead::Vector3f*)mTraceAxes.m[1], (s32)(s32)0x80000000);
    makeRotation(&matrix, &quatf);
    multiplyMatrix(&matrix2, &matrix, &matrix2);
    matrix2.m[0][3] += mTracePosition.x;
    matrix2.m[1][3] += mTracePosition.y;
    matrix2.m[2][3] += mTracePosition.z;
    DynamicMesh* dynamicMesh = model->swapBuffers();
    if (dynamicMesh->mTriangleNum != 0) transformTriangles(dynamicMesh, &matrix2);
}

void func_00296090(SoundMgr* a0)
{
    a0->mBgmMgr->stopFlag10000();
}

void BgmMgr::stopForStage(s32 fadeFrames)
{
    if (mPlaying.mCount != 0) {
        s32 offset = mPlaying.mOffset;
        Bgm* bgm = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset);
        s32 v = field<s32>(bgm, offset + 0x4);
        s32 v2 = (s32)((u8*)this + -offset + 0x14);
        while ((u32)(s32)bgm != (u32)v2) {
            if ((bgm->mFlags & 128) == 0 || bgm->mIsLoop) {
                bgm->stop(fadeFrames);
                ((sead::ListNode*)((u8*)bgm + mPlaying.mOffset))->erase();
                mPlaying.mCount--;
                if (fadeFrames != 0) {
                    mStopping.mStartEnd.insertFront((sead::ListNode*)((u8*)bgm + mStopping.mOffset));
                    mStopping.mCount++;
                } else {
                    bgm->reset();
                    mFree.mStartEnd.insertFront((sead::ListNode*)((u8*)bgm + mFree.mOffset));
                    mFree.mCount++;
                }
            }
            bgm = (Bgm*)(v - offset);
            v = field<s32>(v, 0x4);
        }
    }
    if (mPreparing.mCount != 0) {
        s32 offset2 = mPreparing.mOffset;
        Bgm* bgm2 = (Bgm*)((u8*)mPreparing.mStartEnd.mNext + -offset2);
        s32 v8 = (s32)((u8*)this + -offset2 + 0x24);
        s32 v9 = field<s32>(bgm2, offset2 + 0x4);
        while ((u32)(s32)bgm2 != (u32)v8) {
            if (bgm2->isStarting()) {
                bgm2->stop(0);
                bgm2->reset();
                ((sead::ListNode*)((u8*)bgm2 + mPreparing.mOffset))->erase();
                mPreparing.mCount--;
                mFree.mStartEnd.insertFront((sead::ListNode*)((u8*)bgm2 + mFree.mOffset));
                mFree.mCount++;
            }
            bgm2 = (Bgm*)(v9 - offset2);
            v9 = field<s32>(v9, 0x4);
        }
    }
    sead::OffsetListHead* offsetListHead = &mPrepared;
    if (mPrepared.mCount != 0) {
        s32 offset3 = offsetListHead->mOffset;
        Bgm* bgm3 = (Bgm*)((u8*)offsetListHead->mStartEnd.mNext + -offset3);
        s32 v15 = (s32)((u8*)offsetListHead + -offset3);
        s32 v16 = field<s32>(bgm3, offset3 + 0x4);
        while ((u32)(s32)bgm3 != (u32)v15) {
            offsetListHead = (sead::OffsetListHead*)bgm3->isStarting();
            if (offsetListHead) {
                bgm3->stop(0);
                bgm3->reset();
                ((sead::ListNode*)((u8*)bgm3 + mPrepared.mOffset))->erase();
                mPrepared.mCount--;
                mFree.mStartEnd.insertFront((sead::ListNode*)((u8*)bgm3 + mFree.mOffset));
                offsetListHead = (sead::OffsetListHead*)(mFree.mCount + 1);
                mFree.mCount = (s32)offsetListHead;
            }
            bgm3 = (Bgm*)(v16 - offset3);
            v16 = field<s32>(v16, 0x4);
        }
    }
}

void SoundMgr::updateFissureBgm(s32 frame)
{
    mSEPlayer->mIsEnabled = false;
    mBgmMgr->updateFissureBgm(frame);
}

void PlayerFresco::setHidden(bool isHidden)
{
    ActorModel* model3;
    s32 v4;
    ActorModel* model = mModel;
    if (!isHidden) {
        model->setMeshLayer(0);
        mModel->setRegistered(false, -1);
        ActorModel* model2 = mModel;
        s32 v3 = model2->mFlags & ~1;
        model2->mFlags = v3;
        model3 = mModel;
        v4 = v3 & ~0x8000;
    } else {
        model->mFlags |= 1;
        mModel->setMeshLayer(1);
        mModel->setRegistered(true, -1);
        model3 = mModel;
        v4 = model3->mFlags | 0x8000;
    }
    model3->mFlags = v4;
}

void FissureModel::start(s32 isOpening, s32 duration, sead::Matrix34f* matrix)
{
    s8 state = mStateMachine.mState;
    s32 v = isOpening != 0 ? 1 : 3;
    if (state == v) return;
    if (state != -1) {
        StateMachine<FissureModel>::Exit* exit = mStateMachine.mExit;
        if (field<s32>(exit, state * 8) == 0) {
            s32 v2 = field<s32>(exit, state * 8 + 0x4);
            if ((v2 & 1) == 0 || v2 == 0) goto L1E;
        }
        (mStateMachine.mOwner->*exit[state])(v);
    }
L1E:;
    EventPlayer* events = mStateMachine.mEvents;
    s32 state2 = (u8)mStateMachine.mState;
    mStateMachine.mState = v;
    mStateMachine.mTimer = 0;
    mStateMachine.mPrevState = state2;
    if (events) {
        s8 state3 = mStateMachine.mState;
        const char* p = ((u32)field<s32>(this, 0x8) <= (u32)state3 ? (sead::SafeString*)field<s32>(this, 0xC) : (sead::SafeString*)(field<s32>(this, 0xC) + state3 * 0x24))->cstr();
        mStateMachine.mEvents->start(p);
    }
    s8 state4 = mStateMachine.mState;
    StateMachine<FissureModel>::Enter* enter = mStateMachine.mEnter;
    if (field<s32>(enter, state4 * 8) == 0) {
        s32 v7 = field<s32>(enter, state4 * 8 + 0x4);
        if ((v7 & 1) == 0 || v7 == 0) goto L56;
    }
    (mStateMachine.mOwner->*enter[state4])();
L56:;
    mDuration = duration;
    if (duration == 0) {
        mRate = 0.0f;
    } else {
        mRate = 1.0f / (f32)(u32)duration;
    }
    mFrames = 0;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    copyMatrix(&model->mMatrix, matrix);
    mModel->updateMatrix();
}

void FissureModel::setMatrix(sead::Matrix34f* matrix)
{
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    copyMatrix(&model->mMatrix, matrix);
    mModel->updateMatrix();
}

void FissureModel::calc(f32 speed)
{
    if (!mIsPaused) {
        mStateMachine.execute();
    }
    H3dMaterialState* states = mModel->mMaterialStates->mStates;
    s32 i = 1;
    s32 v6 = (i << 0x15) + 0x40800000;
    s32 v7 = v6 | i << 0x1F;
    do {
        f32 x6 = speed * 25.0f;
        s32 v8 = (s32)((u8*)states + i * 24 + 0xE8);
        if (x6 < -1.0f) {
            x6 = -1.0f;
        } else if (x6 > 1.0f) {
            x6 = 1.0f;
        }
        f32 x7 = field<f32>(v8, 0x10) + x6 * (i == 1 ? -0.003f : -0.0025f);
        if (bits(x7) > v6) {
            x7 -= 5.0f;
        } else if ((u32)bits(x7) > (u32)v7) {
            x7 += 5.0f;
        }
        i++;
        field<f32>(v8, 0x10) = x7;
        states->mFlags |= 0x6000;
    } while (i < 3);
    if ((u8)mStateMachine.mState == 0) return;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
}

void SoundMgr::stopSoundsForStageChange()
{
    mSndObjPool->stopForStageChange(0x1E);
}

bool EventMgr::requestEvent(Event* event)
{
    s32 v2;
    EventMgr* sEventMgr2 = sEventMgr;
    if (sEventMgr2 && sEventMgr2->request(event, false)) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}

void DoorBase::open()
{
    playAnim(1);
    removeInteractCollider();
    sCollisionMgr->removeBody(mCollisionBody);
}

void DoorBase::close()
{
    field<u8>(this, 0x4A8) = 2;
    s32 actorId = getActorId();
    if (actorId != cActorId_MojDoorHyruleSmall) {
        playSE(sead::SafeString("SE_DoorHouse_CLOSE"), NULL);
    } else {
        playSE(sead::SafeString("SE_DoorHyruleSmall_CLOSE"), NULL);
    }
    field<u8>(this, 0x4AA) = 1;
    playAnim(1);
}

AreaChangeScene* PlayerStateStageChange::findStairs(s32 kind)
{
    ActorBase** p3;
    ActorBase* stairs = NULL;
    ActorMgr* sActorMgr2 = sActorMgr;
    f32 nearestSquared = 9999.9f;
    ActorBase** p = sActorMgr2->findNextActor(cActorId_AreaChangeScene, sActorMgr2->mTable.mActors);
    ActorBase** end = sActorMgr->mTable.mEnd;
    if (p != end) {
        do {
            ActorBase* areaChange = *p;
            areaChange = sead::DynamicCast<AreaChangeScene>(areaChange);
            if (areaChange && areaChange->mArgs[1] == kind) {
                if (stairs) {
                    sead::Vector3f* position = mPosition;
                    f32 x6 = position->x - field<f32>(areaChange, 0x3D0);
                    f32 x7 = position->y - field<f32>(areaChange, 0x3D4);
                    f32 x8 = position->z - field<f32>(areaChange, 0x3D8);
                    if (!(nearestSquared > x6 * x6 + x7 * x7 + x8 * x8)) goto L57;
                }
                stairs = areaChange;
                sead::Vector3f* position2 = mPosition;
                f32 x9 = position2->x - field<f32>(areaChange, 0x3D0);
                f32 x10 = position2->y - field<f32>(areaChange, 0x3D4);
                f32 x11 = position2->z - field<f32>(areaChange, 0x3D8);
                nearestSquared = x9 * x9 + x10 * x10 + x11 * x11;
            }
        L57:;
            p3 = sActorMgr->findNextActor(cActorId_AreaChangeScene, &p[1]);
            p = p3;
        } while (p3 != end);
    }
    return (AreaChangeScene*)stairs;
}

void PlayerStateStageChange::enter(PlayerStateChange* change)
{
    s32 b108[53];
    f32 x;
    f32 x171;
    f32 x172;
    f32 x186;
    f32 x187;
    f32 x188;
    PlayerWallInfo* wallInfo;
    Actor* actor3;
    Actor* actor4;
    s32 arg;
    f32 x205;
    sead::ListImpl** p6;
    StageMgr* sStageMgr3;
    s32 v99;
    s32 v100;
    f32 x206;
    f32 y3;
    f32 z;
    Actor* actor5;
    Actor* actor6;
    s32 arg2;
    s32 v112;
    s32 v117;
    f32 y4;
    f32 x259;
    s32 v119;
    s32 v124;
    f32 y5;
    f32 x280;
    sead::Vector3f* velocity;
    s32 angle;
    f32 x48;
    f32 x49;
    sead::Vector3f* position4;
    MapMgr* sMapMgr2;
    sead::Vector3f* position5;
    f32* p2;
    f32 y;
    f32 x50;
    s32 walkAngle;
    Actor* actor;
    AreaChangeScene* areaChangeScene;
    sead::Vector3f* position;
    LightMgr* sLightMgr2;
    s8 v37;
    sead::Vector3f* position6;
    sead::Vector3f* position7;
    PlayerStateMgr* stateMgr;
    f32* p3;
    f32 y2;
    f32 x70;
    s32 walkAngle2;
    f32 walkDistance;
    s32 carriedId;
    sead::Vector3f* position2;
    ActorMgr* sActorMgr2;
    ActorBase** p4;
    ActorBase* actorBase;
    f32 x87;
    s32 v64;
    PlayerObject* player;
    WallTracer* wallTracer;
    PlayerFresco* fresco;
    s32 v65;
    s32 v66;
    s32 v71;
    s32 v72;
    s32 v73;
    f32 x129;
    f32 x130;
    f32 x131;
    f32 x132;
    f32 x133;
    f32 x134;
    f32 x152;
    f32 x153;
    f32 x154;
    bool v82;
    s32 v89;
    s32 v90;
    s32 v91;
    s32 v92;
    sead::Vector3f* vector3f;
    s32 v85;
    s32 v86;
    s32 v87;
    s32 v88;
    sEventMgr->cancel(mStateMgr->mBellEvent);
    mStateMgr->mIsCameraEventWanted = false;
    mIsJumping = false;
    mMover->mIsBodyCheckEnabled = false;
    s32 isWalkingIn = change->mState - 0x58;
    switch (isWalkingIn) {
    case 0:
        mModel->resetTilt();
        position = mPosition;
        sLightMgr2 = sLightMgr;
        for (s32 i = 0; sLightMgr2->mTransitions.mPtrNum > i; i++) {
            void* p = (u32)sLightMgr2->mTransitions.mPtrNum > (u32)i ? sLightMgr2->mTransitions.mPtrs[i] : NULL;
            LightFollower* lightFollower = (LightFollower*)field<s32>(p, 0x20);
            if (lightFollower) lightFollower->jumpTo(position);
            LightFollower* lightFollower2 = (LightFollower*)field<s32>(p, 0x24);
            if (lightFollower2) lightFollower2->jumpTo(position);
        }
        position2 = mPosition;
        mTarget.x = position2->x;
        mTarget.y = position2->y;
        mTarget.z = position2->z;
        if (!mIsWalkingIn) {
            bool v8 = isEnemyAttackLobby();
            mIsWalkingIn = v8;
            if (!v8) {
                PlayerModel* model = mModel;
                PlayerAnimId v10 = mStateMgr->getIdleAnim();
                field<s32>(b108, 0x0) = 6;
                model->mUpperAnim.play(v10, true, true, field<s32>(b108, 0x0));
                field<s32>(b108, 0x0) = 6;
                model->mLowerAnim.play(v10, true, true, field<s32>(b108, 0x0));
                goto L78;
            }
        }
        makeVector((sead::Vector3f*)((s32)b108 + 0xC), *mAngle + (s32)(s32)0x80000000, 3.0f);
        field<f32>(b108, 0x10) = 0.0f;
        ((sead::Vector3f*)((s32)b108 + 0x18))->setAdd(*mPosition, *(sead::Vector3f*)((s32)b108 + 0xC));
        copy<3>(b108, (void*)((s32)b108 + 0x18));
        mPlayer->setPosition((sead::Vector3f*)b108, *mAngle);
    L78:;
        isWalkingIn = mIsWalkingIn;
        mHasHeightOffset = false;
        if (isWalkingIn != 0) {
            s32 v19 = 0;
            StageMgr* sStageMgr2 = sStageMgr;
            Course course = sStageMgr2->mLocation.mCourse;
            do {
                s32 v20 = (v19 << 5) + (s32)data_006A3490;
                if (course == field<s8>(v20, 0x0) && sStageMgr2->mLocation.mStage == field<s32>(v20, 0x4) && sStageMgr2->mLocation.mEntrance == field<s32>(v20, 0x8)) {
                    mHeightOffset = v19;
                    mHasHeightOffset = true;
                    break;
                }
                v19 = (u16)(v19 + 1);
            } while ((u32)v19 < 0xD);
            isWalkingIn = mHasHeightOffset;
            if (isWalkingIn != 0) {
                sead::Vector3f* position3 = mPosition;
                ((sead::Vector3f*)((s32)b108 + 0x1C))->setMul(sead::Vector3f::ey, data_006A349C[mHeightOffset * 8]);
                copy<3>((void*)((s32)b108 + 4), (void*)((s32)b108 + 0x1C));
                ((sead::Vector3f*)((s32)b108 + 0x1C))->setAdd(*position3, *(sead::Vector3f*)((s32)b108 + 4));
                copy<3>((void*)((s32)b108 + 16), (void*)((s32)b108 + 0x1C));
                mPlayer->setPosition((sead::Vector3f*)((s32)b108 + 16), *mAngle);
            }
        }
        mFrames = 0;
        return;
    case 1:
        mModel->resetTilt();
        mHasLanded = false;
        mStateMgr->holdSword();
        return;
    case 2:
        velocity = mVelocity;
        velocity->x = 0.0f;
        velocity->y = 0.0f;
        velocity->z = 0.0f;
        mModel->resetTilt();
        mModel->mUpperAnim.setSpeed(1.0f);
        mModel->mLowerAnim.setSpeed(1.0f);
        return;
    case 3:
        mModel->resetTilt();
        sMapMgr2 = sMapMgr;
        mTarget = sMapMgr2->mEntrance.mPosition;
        angle = sMapMgr2->mEntrance.mAngle;
        *mAngle = angle;
        makeVector((sead::Vector3f*)((s32)b108 + 16), angle + (s32)(s32)0x80000000, 2.75f);
        field<f32>(b108, 0x14) = 0.0f;
        ((sead::Vector3f*)((s32)b108 + 4))->setAdd(mTarget, *(sead::Vector3f*)((s32)b108 + 16));
        x48 = field<f32>(b108, 0xC);
        x49 = field<f32>(b108, 0x8);
        mStartPosition.x = field<f32>(b108, 0x4);
        mStartPosition.y = x49;
        mStartPosition.z = x48;
        mStartPosition.y = x49 + -3.0f;
        position4 = mPosition;
        position4->x = mStartPosition.x;
        position4->y = mStartPosition.y;
        position4->z = mStartPosition.z;
        return;
    case 4:
        position5 = mPosition;
        x50 = position5->x;
        y = position5->y;
        walkAngle = mStateMgr->mWalkAngle;
        mTarget.z = position5->z;
        mTarget.x = x50;
        mTarget.y = y;
        p2 = &sSinCosTable[((u32)walkAngle >> 0x18) * 4];
        mTarget.x = mTarget.x + (*p2 + p2[1] * ((f32)(u32)(walkAngle & 0xFFFFFF) * 5.9604645e-8f)) * 4.0f;
        mTarget.z = mTarget.z + (p2[2] + p2[3] * ((f32)(u32)(walkAngle & 0xFFFFFF) * 5.9604645e-8f)) * 4.0f;
        if (change->mPrevGroup == 8) {
            mIsSwimming = true;
            PlayerModel* model2 = mModel;
            s32 v30 = (u16)change->mPrevState == 0x42 ? 0x1E : 6;
            field<s32>(b108, 0x0) = v30;
            model2->mUpperAnim.play(cPlayerAnim_SwimWait, true, true, field<s32>(b108, 0x0));
            field<s32>(b108, 0x0) = v30;
            model2->mLowerAnim.play(cPlayerAnim_SwimWait, true, true, field<s32>(b108, 0x0));
        }
        mStateMgr->mIsCameraEventWanted = false;
        field<f32>(b108, 0x1C) = 0.0f;
        field<f32>(b108, 0x20) = 0.0f;
        field<f32>(b108, 0x24) = 0.0f;
        mPlayer->throwCarried((sead::Vector3f*)((s32)b108 + 0x1C), 1);
        mIsWalkingIn = true;
        mHasHeightOffset = false;
        actor = sActorMgr->mTable.findById(change->mArg[2]);
        areaChangeScene = sead::DynamicCast<AreaChangeScene>(actor);
        field<u16>(b108, 0x18) = 0;
        field<u8>(b108, 0x10) = 0;
        field<s32>(b108, 0x14) = 0;
        field<u8>(b108, 0x1A) = 0;
        (areaChangeScene ? areaChangeScene : areaChangeScene)->getDestination((StageLocation*)((s32)b108 + 16));
        v37 = field<s8>(b108, 0x10);
        if (v37 == 4 && field<s32>(b108, 0x14) == 0x11 && field<u16>(b108, 0x18) == 0) {
            mHasHeightOffset = true;
            mHeightOffset = 0;
        } else if (v37 == 0x17 && field<s32>(b108, 0x14) == 1 && field<u16>(b108, 0x18) == 0) {
            mHasHeightOffset = true;
            mHeightOffset = 1;
        }
        isWalkingIn = mHasHeightOffset;
        if (isWalkingIn == 0) return;
        position6 = mPosition;
        ((sead::Vector3f*)((s32)b108 + 0x34))->setMul(sead::Vector3f::ey, data_006A363C[mHeightOffset * 8]);
        copy<3>((void*)((s32)b108 + 4), (void*)((s32)b108 + 0x34));
        ((sead::Vector3f*)((s32)b108 + 0x34))->setAdd(*position6, *(sead::Vector3f*)((s32)b108 + 4));
        copy<3>((void*)((s32)b108 + 0x28), (void*)((s32)b108 + 0x34));
        mPlayer->setPosition((sead::Vector3f*)((s32)b108 + 0x28), *mAngle);
        return;
    case 5:
        if ((u16)change->mPrevState == 2) {
            PlayerModel* model3 = mModel;
            field<s32>(b108, 0x0) = 6;
            model3->mUpperAnim.play(cPlayerAnim_JumpAuto, false, true, field<s32>(b108, 0x0));
            field<s32>(b108, 0x0) = 6;
            model3->mLowerAnim.play(cPlayerAnim_JumpAuto, false, true, field<s32>(b108, 0x0));
        }
        sSoundMgr->playSystemSE("SE_PL_FALL_FLOOR", NULL);
        break;
    case 6:
        break;
    case 7:
        position7 = mPosition;
        stateMgr = mStateMgr;
        x70 = position7->x;
        y2 = position7->y;
        walkAngle2 = stateMgr->mWalkAngle;
        walkDistance = stateMgr->mWalkDistance;
        mTarget.z = position7->z;
        mTarget.x = x70;
        mTarget.y = y2;
        p3 = &sSinCosTable[((u32)walkAngle2 >> 0x18) * 4];
        mTarget.x = mTarget.x + (*p3 + p3[1] * ((f32)(u32)(walkAngle2 & 0xFFFFFF) * 5.9604645e-8f)) * walkDistance;
        mTarget.z = mTarget.z + (p3[2] + p3[3] * ((f32)(u32)(walkAngle2 & 0xFFFFFF) * 5.9604645e-8f)) * walkDistance;
        mTargetAngle = walkAngle2 + (s32)(s32)0x80000000;
        if (bits(mWallInfo->mScale) != 0x3F800000) {
            sead::Matrix33f* matrix33f = &mPlayer->mWallTracer->mAxes;
            ((sead::Vector3f*)((s32)b108 + 4))->setSub(mTarget, *mPosition);
            s32 v46 = matrix33f->m[0][0] * field<f32>(b108, 0x4) + matrix33f->m[0][1] * field<f32>(b108, 0x8) + matrix33f->m[0][2] * field<f32>(b108, 0xC) < 0.0f ? 1 : 0;
            unk8D = v46;
            mWallInfo->mIsFlipped = v46;
        }
        if (change->mPrevGroup == 8) {
            mIsSwimming = true;
            PlayerModel* model4 = mModel;
            s32 v47 = (u16)change->mPrevState == 0x42 ? 0x1E : 6;
            field<s32>(b108, 0x0) = v47;
            model4->mUpperAnim.play(cPlayerAnim_SwimWait, true, true, field<s32>(b108, 0x0));
            field<s32>(b108, 0x0) = v47;
            model4->mLowerAnim.play(cPlayerAnim_SwimWait, true, true, field<s32>(b108, 0x0));
            mVelocity->x = 0.0f;
            mVelocity->z = 0.0f;
        }
        if ((u16)change->mPrevState == 2) {
            PlayerModel* model5 = mModel;
            mIsJumping = true;
            field<s32>(b108, 0x0) = 6;
            model5->mUpperAnim.play(cPlayerAnim_JumpAuto, true, true, field<s32>(b108, 0x0));
            field<s32>(b108, 0x0) = 6;
            model5->mLowerAnim.play(cPlayerAnim_JumpAuto, true, true, field<s32>(b108, 0x0));
        }
        mStateMgr->mIsCameraEventWanted = false;
        carriedId = mPlayer->mCarriedId;
        if (carriedId != 0) {
            Actor* actor2 = sActorMgr->mTable.findById(carriedId);
            CarryObject* carryObject = sead::DynamicCast<CarryObject>(actor2);
            CarryObject* carryObject2 = carryObject ? carryObject : carryObject;
            if (carryObject2 && carryObject2->vf6C() == 0) {
                field<f32>(b108, 0x4) = 0.0f;
                field<f32>(b108, 0x8) = 0.0f;
                field<f32>(b108, 0xC) = 0.0f;
                mPlayer->throwCarried((sead::Vector3f*)((s32)b108 + 4), 1);
            }
        }
        sSoundMgr->stopSoundsForStageChange();
        return;
    case 8:
        unk88 = field<u8>(change, 0x8);
        if ((u16)change->mPrevState == 5) mModel->setFace(1);
        mStateMgr->mIsCameraEventWanted = false;
        unk8A = 0;
        return;
    case 9:
        mShowsFissure = false;
        actorBase = NULL;
        x87 = 9999.9f;
        copy<3>((void*)((s32)b108 + 0x30), mPosition);
        sActorMgr2 = sActorMgr;
        p4 = sActorMgr2->findNextActor(cActorId_AreaChangeScene, sActorMgr2->mTable.mActors);
        if (sActorMgr2->mTable.mEnd != p4) {
            field<s32>(b108, 0xB4) = (s32)data_006F5D68;
            do {
                ActorBase* p42 = *p4;
                if ((data_00726658 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00726658) != 0) data_0072665C = field<s32>(b108, 0xB4);
                p42 = sead::DynamicCast<AreaChangeScene>(p42);
                if (p42) {
                    sead::Vector3f* position8 = mPosition;
                    f32 x92 = field<f32>(p42, 0x3D0) - position8->x;
                    f32 x93 = field<f32>(p42, 0x3D4) - position8->y;
                    f32 x94 = field<f32>(p42, 0x3D8) - position8->z;
                    f32 x95 = __builtin_sqrtf(x92 * x92 + x93 * x93 + x94 * x94);
                    if (x87 > x95) {
                        x87 = x95;
                        actorBase = p42;
                    }
                }
                p4 = sActorMgr2->findNextActor(cActorId_AreaChangeScene, &p4[1]);
            } while (sActorMgr2->mTable.mEnd != p4);
        }
        v64 = field<s32>(actorBase, 0x3D0);
        field<s32>(b108, 0x8C) = v64;
        v65 = field<s32>(actorBase, 0x3D4);
        field<s32>(b108, 0x90) = v65;
        v66 = field<s32>(actorBase, 0x3D8);
        field<s32>(b108, 0x94) = v66;
        field<s32>(b108, 0x30) = v64;
        field<s32>(b108, 0x34) = v65;
        field<s32>(b108, 0x38) = v66;
        field<u8>(mMover, 0x52A) = 1;
        player = mPlayer;
        wallTracer = player->mWallTracer;
        fresco = player->mMover->mFresco;
        wallTracer->turnModelOver((DynamicMeshModel*)fresco->mModel);
        ((sead::Vector3f*)((s32)b108 + 0xA8))->setMul(*(sead::Vector3f*)&wallTracer->mAxes, mWallInfo->mIsFlipped ? 5.0f : -5.0f);
        copy<3>((void*)((s32)b108 + 0x7C), (void*)((s32)b108 + 0xA8));
        ((sead::Vector3f*)((s32)b108 + 0x30))->setAdd(*(sead::Vector3f*)((s32)b108 + 0x30), *(sead::Vector3f*)((s32)b108 + 0x7C));
        ((sead::Vector3f*)((s32)b108 + 0xA8))->setMul(*(sead::Vector3f*)wallTracer->mAxes.m[2], 0.125f);
        copy<3>((void*)((s32)b108 + 0x7C), (void*)((s32)b108 + 0xA8));
        ((sead::Vector3f*)((s32)b108 + 0x30))->setSub(*(sead::Vector3f*)((s32)b108 + 0x30), *(sead::Vector3f*)((s32)b108 + 0x7C));
        field<f32>(b108, 0x34) += 0.05f;
        mPlayer->setPosition((sead::Vector3f*)((s32)b108 + 0x30), 0);
        wallTracer->mPosition.x = field<f32>(b108, 0x30);
        wallTracer->mPosition.y = field<f32>(b108, 0x34);
        wallTracer->mPosition.z = field<f32>(b108, 0x38);
        copy<8>((void*)((s32)b108 + 0xC), &wallTracer->mAxes);
        field<s32>(b108, 0x2C) = bits(wallTracer->mAxes.m[2][2]);
        ((sead::Vector3f*)((s32)b108 + 0xA8))->setSub(wallTracer->mPosition, *(sead::Vector3f*)((s32)b108 + 0x8C));
        ((sead::Vector3f*)((s32)b108 + 0xA8))->setMul(*(sead::Vector3f*)wallTracer->mAxes.m[2], wallTracer->mAxes.m[2][0] * field<f32>(b108, 0xA8) + wallTracer->mAxes.m[2][1] * field<f32>(b108, 0xAC) + wallTracer->mAxes.m[2][2] * field<f32>(b108, 0xB0));
        v71 = field<s32>(b108, 0xA8);
        v72 = field<s32>(b108, 0xAC);
        v73 = field<s32>(b108, 0xB0);
        field<s32>(b108, 0x7C) = v71;
        field<s32>(b108, 0x80) = v72;
        field<s32>(b108, 0x84) = v73;
        field<s32>(b108, 0x9C) = v71;
        field<s32>(b108, 0xA0) = v72;
        field<s32>(b108, 0xA4) = v73;
        x129 = field<f32>(b108, 0xC);
        field<f32>(b108, 0x70) = x129;
        x130 = field<f32>(b108, 0x10);
        field<f32>(b108, 0x74) = x130;
        x131 = field<f32>(b108, 0x14);
        field<f32>(b108, 0x78) = x131;
        x132 = field<f32>(b108, 0x24);
        field<f32>(b108, 0xC) = x132;
        x133 = field<f32>(b108, 0x28);
        field<f32>(b108, 0x10) = x133;
        x134 = field<f32>(b108, 0x2C);
        field<f32>(b108, 0x14) = x134;
        field<f32>(b108, 0x2C) = -x131;
        field<f32>(b108, 0x24) = -x129;
        field<f32>(b108, 0x28) = -x130;
        if (!mPlayer->mWallInfo.mIsFlipped) {
            x134 = -x134;
            field<f32>(b108, 0xC) = -x132;
            x133 = -x133;
            field<f32>(b108, 0x24) = -(-x129);
            field<f32>(b108, 0x28) = -(-x130);
            field<f32>(b108, 0x2C) = -(-x131);
            field<f32>(b108, 0x10) = x133;
            field<f32>(b108, 0x14) = x134;
        }
        field<s32>(b108, 0x70) = field<s32>(b108, 0xC);
        field<f32>(b108, 0x74) = x133;
        field<f32>(b108, 0x78) = x134;
        ((sead::Vector3f*)((s32)b108 + 0x70))->setMul(*(sead::Vector3f*)((s32)b108 + 0x70), sStageChangeWallOffset.x);
        ((sead::Vector3f*)((s32)b108 + 0x70))->setMulAdd(sStageChangeWallOffset.y, *(sead::Vector3f*)((s32)b108 + 0x18), *(sead::Vector3f*)((s32)b108 + 0x70));
        ((sead::Vector3f*)((s32)b108 + 0x70))->setMulAdd(sStageChangeWallOffset.z, *(sead::Vector3f*)((s32)b108 + 0x24), *(sead::Vector3f*)((s32)b108 + 0x70));
        ((sead::Vector3f*)((s32)b108 + 0xA8))->setAdd(*(sead::Vector3f*)((s32)b108 + 0x70), *(sead::Vector3f*)((s32)b108 + 0x8C));
        copy<3>(b108, (void*)((s32)b108 + 0xA8));
        ((sead::Vector3f*)((s32)b108 + 0xA8))->setAdd(*(sead::Vector3f*)b108, *(sead::Vector3f*)((s32)b108 + 0x9C));
        x152 = field<f32>(b108, 0xA8);
        x153 = field<f32>(b108, 0xAC);
        x154 = field<f32>(b108, 0xB0);
        field<s32>(b108, 0x40) = field<s32>(b108, 0xC);
        field<s32>(b108, 0x44) = field<s32>(b108, 0x18);
        field<s32>(b108, 0x48) = field<s32>(b108, 0x24);
        field<f32>(b108, 0x4C) = x152;
        field<s32>(b108, 0x50) = field<s32>(b108, 0x10);
        field<s32>(b108, 0x54) = field<s32>(b108, 0x1C);
        field<s32>(b108, 0x58) = field<s32>(b108, 0x28);
        field<f32>(b108, 0x5C) = x153;
        field<s32>(b108, 0x60) = field<s32>(b108, 0x14);
        field<s32>(b108, 0x64) = field<s32>(b108, 0x20);
        field<s32>(b108, 0x68) = field<s32>(b108, 0x2C);
        field<f32>(b108, 0x6C) = x154;
        fresco->setHidden(true);
        mFissureModel->start(0, 0x28, (sead::Matrix34f*)((s32)b108 + 64));
        mFissureModel->mIsPaused = true;
        sFilterMgr->startExtraFilter("Environment/PESlitFilter.bch", NULL, 1);
        sFilterMgr->mCurrentExtraFilter->playMaterialAnim(mWallInfo->mIsFlipped ? 1 : 0);
        return;
    case 10:
        mFissure = (Actor*)change->mArg[1];
        mIsFissureChangeRequested = false;
        mIsChangeStarted = false;
        unk94 = mPlayer->mWallInfo.mActorId;
        mFissureAnimation = NULL;
        v82 = sEventMgr->isFlagOn(0x161);
        if (!v82) {
            Actor* fissure = mFissure;
            if ((u8)(u16)fissure->mArgs[1] == 5 && (u16)fissure->mArgs[3] == 0xA) {
                new ((void*)((s32)b108 + 0x50)) sead::SafeString((const char*)data_006C57E0);
                field<s32>(b108, 0x58) = 0;
                field<s32>(b108, 0x5C) = 0;
                field<s32>(b108, 0x60) = 32;
                field<s32>(b108, 0x64) = 0;
                field<s32>(b108, 0x68) = 0;
                field<s32>(b108, 0x6C) = 0;
                field<s32>(b108, 0x70) = 0;
                field<s32>(b108, 0x74) = 0;
                field<s32>(b108, 0x78) = 0;
                new ((void*)((s32)b108 + 0x7C)) sead::SafeString("World");
                field<s32>(b108, 0x90) = (s32)"Environment/SlitChangeFirst.bch";
                field<u8>(b108, 0x84) = 7;
                field<u8>(b108, 0x9C) = 0;
                field<u8>(b108, 0x86) = 0;
                field<u8>(b108, 0x88) = 1;
                field<u8>(b108, 0x87) = 0;
                field<s32>(b108, 0x8C) = (s32)data_006F5988;
                field<s32>(b108, 0x98) = 0;
                field<u8>(b108, 0x85) = 0xFF;
                field<s32>(b108, 0x94) = 0;
                ModelResource* modelResource = sModelResourceMgr->load((ModelLoadArg*)((s32)b108 + 0x50));
                void* p5 = modelResource->mAnims.mPtrNum != 0 ? *modelResource->mAnims.mPtrs : NULL;
                mFissureAnimation = (H3dAnimation**)p5;
                mIsFissureLooped = false;
                mFissureFrameNum = field<f32>(field<s32>(p5, 0x0), 0x8);
                mPrevFissureFrame = 0.0f;
                mFissureFrame = 0.0f;
                mFissureSpeed = 1.0f;
                mFissureLoops = 0;
            }
        }
        mShowsFissure = true;
        vector3f = &mPlayer->mWallTracer->mPosition;
        v85 = field<s32>(vector3f, 0x24);
        v87 = field<s32>(vector3f, 0x14);
        v86 = field<s32>(vector3f, 0x18);
        v88 = field<s32>(vector3f, 0x20);
        v89 = field<s32>(vector3f, 0x1C);
        v90 = field<s32>(vector3f, 0x10);
        v91 = field<s32>(vector3f, 0xC);
        field<s32>(b108, 0x44) = field<s32>(vector3f, 0x28);
        field<s32>(b108, 0x40) = v85;
        field<s32>(b108, 0x3C) = v88;
        field<s32>(b108, 0x38) = v89;
        field<s32>(b108, 0x2C) = v90;
        field<s32>(b108, 0x28) = v91;
        field<s32>(b108, 0x30) = v87;
        field<s32>(b108, 0x34) = v86;
        v92 = field<s32>(vector3f, 0x2C);
        field<s32>(b108, 0x48) = v92;
        field<s32>(b108, 0x8) = v87;
        field<s32>(b108, 0x28) = v85;
        x171 = flt(v92);
        field<s32>(b108, 0x0) = v91;
        field<s32>(b108, 0x4) = v90;
        x172 = field<f32>(b108, 0x44);
        field<f32>(b108, 0x40) = -flt(v91);
        field<f32>(b108, 0x44) = -flt(v90);
        field<f32>(b108, 0x48) = -flt(v87);
        field<f32>(b108, 0x2C) = x172;
        field<f32>(b108, 0x30) = x171;
        if (mPlayer->mWallInfo.mIsFlipped) {
            x171 = -x171;
            x172 = -x172;
            field<f32>(b108, 0x28) = -flt(v85);
            field<f32>(b108, 0x40) = -(-flt(v91));
            field<f32>(b108, 0x44) = -(-flt(v90));
            field<f32>(b108, 0x48) = -(-flt(v87));
            field<f32>(b108, 0x2C) = x172;
            field<f32>(b108, 0x30) = x171;
        }
        field<s32>(b108, 0x0) = field<s32>(b108, 0x28);
        field<f32>(b108, 0x4) = x172;
        field<f32>(b108, 0x8) = x171;
        ((sead::Vector3f*)b108)->setMul(*(sead::Vector3f*)b108, sStageChangeWallOffset.x);
        ((sead::Vector3f*)b108)->setMulAdd(sStageChangeWallOffset.y, *(sead::Vector3f*)((s32)b108 + 0x34), *(sead::Vector3f*)b108);
        ((sead::Vector3f*)b108)->setMulAdd(sStageChangeWallOffset.z, *(sead::Vector3f*)((s32)b108 + 64), *(sead::Vector3f*)b108);
        ((sead::Vector3f*)((s32)b108 + 0xC))->setAdd(*(sead::Vector3f*)b108, *vector3f);
        x186 = field<f32>(b108, 0xC);
        x187 = field<f32>(b108, 0x10);
        x188 = field<f32>(b108, 0x14);
        field<s32>(b108, 0xA0) = field<s32>(b108, 0x28);
        field<s32>(b108, 0xA4) = field<s32>(b108, 0x34);
        field<s32>(b108, 0xA8) = field<s32>(b108, 0x40);
        field<f32>(b108, 0xAC) = x186;
        field<s32>(b108, 0xB0) = field<s32>(b108, 0x2C);
        field<s32>(b108, 0xB4) = field<s32>(b108, 0x38);
        field<s32>(b108, 0xB8) = field<s32>(b108, 0x44);
        field<f32>(b108, 0xBC) = x187;
        field<s32>(b108, 0xC8) = field<s32>(b108, 0x48);
        field<f32>(b108, 0xCC) = x188;
        mFissureModel->start(1, 0x32, (sead::Matrix34f*)((s32)b108 + 0xA0));
        mFissureModel->mIsPaused = true;
        wallInfo = mWallInfo;
        sIsSlitChangeFlipped = wallInfo->mIsFlipped;
        func_004EAA8C(sSoundMgr, wallInfo->mIsFlipped);
        mStateMgr->mIsCameraEventWanted = false;
        return;
    case 11:
        mStateMgr->mIsCameraEventWanted = false;
        mNeedsEvent = true;
        arg = change->mArg[2];
        mAreaChangeId = arg;
        actor3 = sActorMgr->mTable.findById(arg);
        actor4 = actor3;
        isWalkingIn = (s32)data_00725B44;
        if ((isWalkingIn & 1) == 0) {
            isWalkingIn = __cxa_guard_acquire((s32*)&data_00725B44);
            if (isWalkingIn != 0) {
                data_00725B48 = (s32)data_006F64F4;
                isWalkingIn = (s32)&data_00725B44;
            }
        }
        if (actor3) {
            isWalkingIn = actor3->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_00725B48);
            if (isWalkingIn != 0) goto L4B9;
        }
        actor4 = NULL;
    L4B9:;
        if (!actor4) return;
        x205 = 2.0f;
        p6 = &actor4->mEventReceiver.mList;
        sStageMgr3 = sStageMgr;
        v99 = sStageMgr3->mLocation.mCourse;
        v100 = 0xE;
        x206 = actor4->mPosition.x;
        y3 = actor4->mPosition.y;
        z = actor4->mPosition.z;
        if (v99 == v100) {
            v99 = sStageMgr3->mLocation.mStage;
            v100 = 0;
        }
        if (v99 == v100) x205 = 5.0f;
        mStairsCenter.x = x206;
        mStairsCenter.y = y3;
        mStairsCenter.z = z;
        mTarget = mStairsCenter;
        makeVector((sead::Vector3f*)((s32)b108 + 4), actor4->mAngle + (s32)(s32)0x80000000, x205);
        field<f32>(b108, 0x8) = 0.0f;
        mStairsPoint = mStairsCenter;
        mStairsPoint.setAdd(mStairsPoint, *(sead::Vector3f*)((s32)b108 + 4));
        mStairsAngle = (s32)p6[58];
        mTargetAngle = (s32)p6[58];
        mStairsStartAngle = (s32)p6[58];
        mIsStairsChangeRequested = false;
        mIsChangeStarted = false;
        sCameraMgr->requestStairs(&mCameraRequest, true, false);
        mCameraRequest.mId = 0;
        return;
    case 12:
        mStateMgr->mIsCameraEventWanted = false;
        mNeedsEvent = true;
        arg2 = change->mArg[2];
        mAreaChangeId = arg2;
        actor5 = sActorMgr->mTable.findById(arg2);
        actor6 = actor5;
        isWalkingIn = (s32)data_00725B44;
        if ((isWalkingIn & 1) == 0) {
            isWalkingIn = __cxa_guard_acquire((s32*)&data_00725B44);
            if (isWalkingIn != 0) {
                data_00725B48 = (s32)data_006F64F4;
                isWalkingIn = (s32)&data_00725B44;
            }
        }
        if (actor5) {
            isWalkingIn = actor5->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_00725B48);
            if (isWalkingIn != 0) goto L516;
        }
        actor6 = NULL;
    L516:;
        if (!actor6) return;
        mStairsCenter = actor6->mPosition;
        mTarget = mStairsCenter;
        makeVector((sead::Vector3f*)b108, actor6->mAngle + (s32)(s32)0x80000000, 2.0f);
        field<f32>(b108, 0x4) = 0.0f;
        mStairsPoint = mStairsCenter;
        mStairsPoint.setAdd(mStairsPoint, *(sead::Vector3f*)b108);
        mStairsAngle = actor6->mAngle;
        mTargetAngle = actor6->mAngle;
        mStairsStartAngle = actor6->mAngle;
        mIsStairsChangeRequested = false;
        mIsChangeStarted = false;
        sCameraMgr->requestStairs(&mCameraRequest, false, false);
        mCameraRequest.mId = 0;
        return;
    case 13:
        isWalkingIn = (s32)findStairs(3);
        v112 = isWalkingIn;
        if (v112 != 0) isWalkingIn = 1;
        mHasStairs = isWalkingIn;
        if (isWalkingIn == 0) return;
        copy<3>(&mStairsCenter, (void*)(v112 + 0x3D0));
        mTarget = mStairsCenter;
        makeVector((sead::Vector3f*)((s32)b108 + 0x18), field<s32>(v112, 0x3E8) + (s32)(s32)0x80000000, 1.0f);
        field<f32>(b108, 0x1C) = 0.0f;
        ((sead::Vector3f*)((s32)b108 + 8))->setAdd(*(sead::Vector3f*)(v112 + 0x3D0), *(sead::Vector3f*)((s32)b108 + 0x18));
        copy<3>(&mStairsPoint, (void*)((s32)b108 + 8));
        makeVector((sead::Vector3f*)((s32)b108 + 8), field<s32>(v112, 0x3E8) + (s32)(s32)0xC0000000, -2.0f);
        field<f32>(b108, 0xC) = 0.0f;
        ((sead::Vector3f*)((s32)b108 + 0x14))->setAdd(mStairsPoint, *(sead::Vector3f*)((s32)b108 + 8));
        copy<3>(&mStairsCenter, (void*)((s32)b108 + 0x14));
        v117 = radToAngle(0.75f);
        mStairsAngle = v117;
        mTargetAngle = v117 + field<s32>(v112, 0x3E8) + (s32)(s32)0xC0000000;
        y4 = mStairsCenter.y;
        x259 = 3.0f / (6.2831855f * 2.0f * 2.0f) * 8.0f;
        mStairsPoint.y = x259;
        mStairsCenter.y = y4 - x259;
        return;
    case 14:
        isWalkingIn = (s32)findStairs(2);
        v119 = isWalkingIn;
        if (v119 != 0) isWalkingIn = 1;
        mHasStairs = isWalkingIn;
        if (isWalkingIn == 0) return;
        copy<3>(&mStairsCenter, (void*)(v119 + 0x3D0));
        mTarget = mStairsCenter;
        makeVector((sead::Vector3f*)((s32)b108 + 0x18), field<s32>(v119, 0x3E8) + (s32)(s32)0x80000000, 1.0f);
        field<f32>(b108, 0x1C) = 0.0f;
        ((sead::Vector3f*)((s32)b108 + 8))->setAdd(*(sead::Vector3f*)(v119 + 0x3D0), *(sead::Vector3f*)((s32)b108 + 0x18));
        copy<3>(&mStairsPoint, (void*)((s32)b108 + 8));
        makeVector((sead::Vector3f*)((s32)b108 + 8), field<s32>(v119, 0x3E8) + (s32)(s32)0xC0000000, 1.0f);
        field<f32>(b108, 0xC) = 0.0f;
        ((sead::Vector3f*)((s32)b108 + 0x14))->setAdd(mStairsPoint, *(sead::Vector3f*)((s32)b108 + 8));
        copy<3>(&mStairsCenter, (void*)((s32)b108 + 0x14));
        v124 = radToAngle(1.5f);
        mStairsAngle = v124;
        mTargetAngle = field<s32>(v119, 0x3E8) - v124 + 0x40000000;
        y5 = mStairsCenter.y;
        x280 = 3.0f / (6.2831855f * 1.0f * 2.0f) * 5.0f;
        mStairsPoint.y = x280;
        mStairsCenter.y = y5 + x280;
        return;
    default:
        return;
    }
    mStateMgr->mIsCameraEventWanted = false;
    return;
}

bool PlayerStateStageChange::walkToTarget(bool keepsAngle, f32 speed)
{
    f32 sin;
    s32 cos[2];
    s32 hasArrived = 0;
    f32 currentSpeed = speed;
    s32 angle = *mAngle;
    sead::Vector3f* position = mPosition;
    f32 x2 = position->x - mTarget.x;
    f32 x3 = position->z - mTarget.z;
    if (__builtin_sqrtf(x2 * x2 + x3 * x3) <= currentSpeed) {
        currentSpeed = 0.0f;
        hasArrived = 1;
    } else {
        angle = (u32)(degToAngle(22.5f) + getAngleTo(position, &mTarget, angle)) >> 0x1D << 0x1D;
        if (!keepsAngle) *mAngle = angle;
    }
    sinCos(&sin, (f32*)cos, angle);
    mVelocity->y = 0.0f;
    mMoveInput->x = currentSpeed * sin;
    mMoveInput->z = currentSpeed * field<f32>(cos, 0x0);
    if (!mIsSwimming && !mIsJumping) playMoveAnim(false, cPlayerAnim_Walk, currentSpeed);
    return hasArrived;
}

void PlayerStateStageChange::onEventCalc(Event* event)
{
    if (mIsFissureChangeRequested && !mIsChangeStarted) {
        Actor* fissure = mFissure;
        if (fissure && ((AreaChangeScene*)fissure)->requestChange() != 0) {
            mIsChangeStarted = true;
            sead::Matrix33f* matrix33f = &mPlayer->mWallTracer->mAxes;
            matrix33f->m[0][0] = -matrix33f->m[0][0];
            matrix33f->m[0][1] = -matrix33f->m[0][1];
            matrix33f->m[0][2] = -matrix33f->m[0][2];
            matrix33f->m[2][0] = -matrix33f->m[2][0];
            matrix33f->m[2][1] = -matrix33f->m[2][1];
            matrix33f->m[2][2] = -matrix33f->m[2][2];
        }
    }
    if (mIsStairsChangeRequested) {
        Actor* actor = sActorMgr->mTable.findById(mAreaChangeId);
        AreaChangeScene* areaChangeScene = sead::DynamicCast<AreaChangeScene>(actor);
        if (areaChangeScene && areaChangeScene->requestChange() != 0) mIsStairsChangeRequested = false;
    }
    if (mNeedsEvent) {
        RoomChangeEvent* roomChangeEvent = mStateMgr->mRoomChangeEvent;
        if (roomChangeEvent && EventMgr::requestEvent(roomChangeEvent)) mNeedsEvent = false;
    }
}

bool PlayerStateStageChange::isEventFinished()
{
    f32 x;
    RoomChangeEvent* roomChangeEvent = mStateMgr->mRoomChangeEvent;
    if (!roomChangeEvent || !roomChangeEvent->finish(false)) return false;
    s32 v2 = field<s32>(sEventMgr, 0xC8) + 0x118;
    f32 x5 = field<f32>(v2, 0x0);
    f32 x6 = field<f32>(v2, 0x4);
    if (x5 * x5 + x6 * x6 <= 0.01f) {
        sead::Vector3f* velocity = mVelocity;
        velocity->x = 0.0f;
        velocity->z = 0.0f;
    }
    return true;
}

bool PlayerStateStageChange::climbTo(sead::Vector3f* target, bool canArrive, f32 speedY)
{
    f32 sin;
    f32 cos;
    sead::Vector3f* position = mPosition;
    f32 diffX = position->x - target->x;
    f32 x2 = position->z - target->z;
    s32 angle = *mAngle;
    f32 x3 = 0.02f;
    s32 hasArrived = 0;
    if (__builtin_sqrtf(diffX * diffX + x2 * x2) <= 0.02f && canArrive) {
        x3 = 0.0f;
        hasArrived = 1;
    } else {
        angle = getAngleTo(position, target, angle);
    }
    sinCos(&sin, &cos, angle);
    mVelocity->y = speedY;
    mMoveInput->x = x3 * sin;
    mMoveInput->z = x3 * cos;
    playMoveAnim(false, cPlayerAnim_Walk, x3 * 5.0f);
    return hasArrived;
}

void PlayerStateStageChange::execute(PlayerStateId state, bool isInEvent)
{
    sead::Vector3f vector31;
    sead::Vector3f vector30;
    sead::Vector3f vector29;
    sead::Vector3f vector28;
    sead::Vector3f vector27;
    sead::Vector3f vector26;
    sead::Vector3f vector25;
    sead::Vector3f vector24;
    sead::Vector3f vector23;
    sead::Vector3f vector22;
    sead::Vector3f vector21;
    sead::Vector3f vector20;
    sead::Vector3f vector19;
    sead::Vector3f vector18;
    sead::Vector3f vector17;
    sead::Vector3f vector16;
    sead::Vector3f vector15;
    sead::Vector3f vector14;
    sead::Vector3f vector13;
    sead::Vector3f vector12;
    sead::Vector3f vector11;
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 effect[2];
    sead::Matrix34f matrix3;
    H3dBoneTransform h3dBoneTransform;
    sead::Matrix34f matrix2;
    sead::Matrix34f matrix;
    f32 x142;
    f32 x156;
    f32 y4;
    f32 z;
    f32 m;
    f32 flags4;
    f32 m2;
    RoomChangeEvent* roomChangeEvent2;
    PlayerCameraTarget* cameraTarget;
    s32 holdFrames;
    s32 v122;
    s32 v123;
    s32 v124;
    StageMgr* sStageMgr2;
    s32 v125;
    s32 v126;
    PlayerStateMgr* stateMgr3;
    s32 holdFrames2;
    s32 v139;
    PlayerCameraTarget* cameraTarget2;
    f32 y;
    MapMgr* sMapMgr2;
    f32 x293;
    f32 y14;
    f32 z11;
    sead::Vector3f* velocity7;
    LightMgr* sLightMgr2;
    sead::Vector3f* position6;
    f32 x317;
    f32 x315;
    f32 x316;
    sead::Vector3f* position7;
    MapMgr* sMapMgr3;
    f32 x342;
    f32 y16;
    f32 z14;
    sead::Vector3f* velocity8;
    LightMgr* sLightMgr3;
    sead::Vector3f* position11;
    f32 x366;
    f32 x364;
    f32 x365;
    sead::Vector3f* position12;
    PlayerMover* mover2;
    u8 flags;
    s32 stateTimer;
    sead::Vector3f* velocity6;
    PlayerMover* mover4;
    u8 flags3;
    f32 x76;
    f32* p5;
    f32 p52;
    s32 v38;
    PlayerStateMgr* stateMgr;
    bool v44;
    f32 x;
    s32 stateTimer2;
    u16* p13;
    bool v4;
    SoundMgr* sSoundMgr2;
    s32 v72;
    s32 v73;
    s32 stateTimer3;
    u16* p16;
    Actor* fissure;
    f32 x139;
    f32 x140;
    sead::Vector3f* vector3f2;
    f32 x141;
    f32 x134;
    f32 x135;
    f32 x136;
    s32 v82;
    f32 x137;
    f32 x138;
    PlayerMover* mover = mMover;
    mover->mIsBodyCheckEnabled = false;
    switch (state - 0x58) {
    case 0:
        if (!mIsSwimming) mVelocity->y = 0.0f;
        if (mStateMgr->mStateTimer == 16) {
            StageEntrance* stageEntrance = &sMapMgr->mEntrance;
            if (sStageMgr->mLocation.mEntrance >= 0) {
                ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(stageEntrance->mLinkId, 0);
                if (actorBase) {
                    ActorBase* actorBase2 = (ActorBase*)actorBase->checkDerivedRuntimeTypeInfo(InteractDoorBase::getRuntimeTypeInfoStatic());
                    if (actorBase2) actorBase2 = actorBase;
                    if (actorBase2) ((DoorBase*)actorBase2)->open();
                }
            }
        }
        v4 = sFaderMgr->isCovering();
        if (v4) {
            mover = (PlayerMover*)mIsWalkingIn;
            if (mover) return;
        }
        mFrames++;
        mPlayer->setSilhouetteEnabled(false);
        sFaderMgr->pauseFaders(mFrames == 0 ? 1 : 0);
        mover = (PlayerMover*)mFrames;
        if ((u32)(s32)mover <= (u32)0xF) return;
        if ((u32)(s32)mover == (u32)0x2D) {
            StageEntrance* stageEntrance2 = &sMapMgr->mEntrance;
            if (sStageMgr->mLocation.mEntrance >= 0) {
                ActorBase* actorBase3 = sActorMgr->mTable.findByPlacementId(stageEntrance2->mLinkId, 0);
                if (actorBase3) {
                    ActorBase* actorBase4 = (ActorBase*)actorBase3->checkDerivedRuntimeTypeInfo(InteractDoorBase::getRuntimeTypeInfoStatic());
                    if (actorBase4) actorBase4 = actorBase3;
                    if (actorBase4) ((DoorBase*)actorBase4)->close();
                }
            }
        }
        if (!mIsWalkingIn) {
            mover = (u32)mFrames >= 0x2D ? (PlayerMover*)1 : NULL;
        } else {
            mover = (PlayerMover*)walkToTarget(false, 0.08f);
            if (mHasHeightOffset) {
                sead::Vector3f* velocity = mVelocity;
                velocity->y = velocity->y + data_006A34A0[mHeightOffset * 8];
                s32 v14 = (mHeightOffset << 5) + (s32)data_006A3490;
                if (field<u8>(v14, 0x14) != 0) {
                    sead::Vector3f* position = mPosition;
                    f32 x29 = field<f32>(v14, 0x18);
                    f32 x30 = field<f32>(v14, 0x1C);
                    y = position->y;
                    if (x29 > y) {
                        y = x29;
                    } else if (y > x30) {
                        y = x30;
                    }
                    position->y = y;
                }
            }
        }
        if ((u32)mFrames < 0xF0) {
            if (!mover) return;
            mover = (PlayerMover*)isEventFinished();
            if (!mover) return;
            if (mIsWalkingIn) {
                sead::Vector3f* position2 = mPosition;
                position2->x = mTarget.x;
                position2->y = mTarget.y;
                position2->z = mTarget.z;
            }
            s32 v16 = field<s32>(sEventMgr, 0xC8) + 0x118;
            f32 x35 = field<f32>(v16, 0x0);
            f32 x36 = field<f32>(v16, 0x4);
            changeState((PlayerStateId)(x35 * x35 + x36 * x36 > 0.01f ? 1 : 0));
            return;
        }
        break;
    case 1:
        mModel->mUpperAnim.setFrame(4.0f, 1.0f);
        mModel->mLowerAnim.setFrame(4.0f, 1.0f);
        mover2 = mMover;
        flags = mover2->mGround.mFlags;
        if (((flags & 1) != 0 || (flags & 8) != 0 || mover2->mCountsAsOnGround) && !mHasLanded) {
            xlink::UserInstanceELink* effects = mPlayer->mEventPlayer.mEffects;
            if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "Land");
            mHasLanded = true;
        }
        if ((u32)mStateMgr->mStateTimer < 0xF0) {
            mover = (PlayerMover*)sFaderMgr->isFading();
            if (mover) return;
            mover = (PlayerMover*)isEventFinished();
            if (!mover) return;
            mover = (PlayerMover*)changeState(cPlayerState_Landing);
            if (!mover) return;
            field<u8>(mover, 0x1) = unkBA;
            return;
        }
        break;
    case 2:
        if ((u32)mStateMgr->mStateTimer < 0xF0) {
            mover = (PlayerMover*)sFaderMgr->isFading();
            if (mover) return;
            mover = (PlayerMover*)isEventFinished();
            if (!mover) return;
        }
        changeState(cPlayerState_SwimWait);
        return;
    case 3:
        stateTimer = mStateMgr->mStateTimer;
        if ((u32)stateTimer >= 0xF) {
            if ((u32)stateTimer >= 0x1E) {
                if ((u32)stateTimer < 0x27) {
                    s32 angle = *mAngle;
                    f32* p3 = &sSinCosTable[((u32)angle >> 0x18) * 4];
                    f32 x53 = (*p3 + p3[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * 0.01f;
                    vector4.z = (p3[2] + p3[3] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * 0.01f;
                    vector4.x = x53;
                    vector4.y = 0.015f;
                    sead::Vector3f* velocity2 = mVelocity;
                    velocity2->setAdd(*velocity2, vector4);
                }
            } else {
                vector8.x = 0.0f;
                vector8.y = 0.055f;
                vector8.z = 0.0f;
                sead::Vector3f* velocity3 = mVelocity;
                velocity3->setAdd(*velocity3, vector8);
            }
        } else {
            sead::Vector3f* position3 = mPosition;
            position3->x = mStartPosition.x;
            position3->y = mStartPosition.y;
            position3->z = mStartPosition.z;
            sead::Vector3f* velocity4 = mVelocity;
            velocity4->x = 0.0f;
            velocity4->y = 0.0f;
            velocity4->z = 0.0f;
        }
        mModel->mScaleRate = 0.25f * (mPosition->y - mStartPosition.y - 0.0f) / 5.0f + 1.0f;
        mover = (PlayerMover*)mStateMgr->mStateTimer;
        if ((u32)(s32)mover < (u32)0xF0) {
            if ((u32)(s32)mover < (u32)0x27) return;
            PlayerMover* mover3 = mMover;
            u8 flags2 = mover3->mGround.mFlags;
            if ((flags2 & 1) == 0 && (flags2 & 8) == 0) {
                mover = (PlayerMover*)mover3->mCountsAsOnGround;
                if (!mover) return;
            }
            mover = (PlayerMover*)sFaderMgr->isFading();
            if (mover) return;
            mover = (PlayerMover*)isEventFinished();
            if (!mover) return;
            changeState(cPlayerState_Landing);
            return;
        }
        break;
    case 4:
        sFaderMgr->pauseFaders((u32)mStateMgr->mStateTimer <= 0xF ? 1 : 0);
        mPlayer->setSilhouetteEnabled(false);
        if ((u32)mStateMgr->mStateTimer < 0x190) {
            walkToTarget(false, 0.1f);
            mover = (PlayerMover*)mHasHeightOffset;
            if (!mover) return;
            sead::Vector3f* velocity5 = mVelocity;
            velocity5->y = velocity5->y + data_006A3640[mHeightOffset * 8];
            s32 v35 = (mHeightOffset << 5) + (s32)data_006A3630;
            mover = (PlayerMover*)field<u8>(v35, 0x14);
            if (!mover) return;
            sead::Vector3f* position4 = mPosition;
            f32 x74 = field<f32>(v35, 0x18);
            f32 x75 = field<f32>(v35, 0x1C);
            f32 y2 = position4->y;
            if (x74 > y2) {
                y2 = x74;
            } else if (y2 > x75) {
                y2 = x75;
            }
            position4->y = y2;
            return;
        }
        break;
    case 5:
        velocity6 = mVelocity;
        x76 = velocity6->x;
        velocity6->x = x76 + -x76 * 0.1f;
        p5 = &mVelocity->z;
        p52 = *p5;
        *p5 = p52 + -p52 * 0.1f;
        mover4 = mMover;
        flags3 = mover4->mGround.mFlags;
        if ((flags3 & 1) == 0 && (flags3 & 8) == 0 && !mover4->mCountsAsOnGround) mModel->mAreAnimsPaused = 1;
        mPlayer->setSilhouetteEnabled(false);
        mover = (PlayerMover*)mStateMgr->mStateTimer;
        if ((u32)(s32)mover < (u32)0x190) return;
        break;
    case 6:
        mover = (PlayerMover*)this;
        if ((u32)mStateMgr->mStateTimer < 0x190) return;
        ((PlayerState*)mover)->changeState(cPlayerState_Wait);
        return;
    case 7:
        v38 = 0;
        mMover->mIgnoresMaterial = true;
        stateMgr = mStateMgr;
        if (stateMgr->mStateTimer == 1) {
            sead::Vector3f* position5 = mPosition;
            s32 walkAngle = stateMgr->mWalkAngle;
            f32 walkDistance = stateMgr->mWalkDistance;
            f32 x77 = position5->x;
            f32 y3 = position5->y;
            mTarget.z = position5->z;
            mTarget.x = x77;
            mTarget.y = y3;
            f32* p8 = &sSinCosTable[((u32)walkAngle >> 0x18) * 4];
            mTarget.x = mTarget.x + (*p8 + p8[1] * ((f32)(u32)(walkAngle & 0xFFFFFF) * 5.9604645e-8f)) * walkDistance;
            mTarget.z = mTarget.z + (p8[2] + p8[3] * ((f32)(u32)(walkAngle & 0xFFFFFF) * 5.9604645e-8f)) * walkDistance;
            mTargetAngle = walkAngle;
            if (bits(mWallInfo->mScale) != 0x3F800000) {
                sead::Matrix33f* matrix33f = &mPlayer->mWallTracer->mAxes;
                vector11.setSub(mTarget, *mPosition);
                s32 v39 = matrix33f->m[0][0] * vector11.x + matrix33f->m[0][1] * vector11.y + matrix33f->m[0][2] * vector11.z < 0.0f ? 1 : 0;
                unk8D = v39;
                mWallInfo->mIsFlipped = v39;
            }
        }
        if ((u32)mStateMgr->mStateTimer < 0x190) {
            if (bits(mPlayer->mWallInfo.mScale) == 0x3F800000) {
                bool v40 = walkToTarget(true, 0.11f);
                if (!v40) goto L26A;
            } else {
                s8 v42 = unk8D;
                mWallInfo->mIsFlipped = v42;
                mMoveInput->x = v42 != 0 ? -0.07f : 0.07f;
                if ((u32)mStateMgr->mStateTimer < 0x3C) goto L26A;
            }
        }
        v38 = 1;
    L26A:;
        mover = (PlayerMover*)mAngle;
        approach((s32*)mover, mTargetAngle, 0.125f);
        if (v38 == 0) return;
        v44 = mPlayer->isDead();
        if (v44) {
            Event* current = sEventMgr->mCurrent;
            if (current && current == mStateMgr->mGameOverEvent) {
                changeState(cPlayerState_DieBefore);
                return;
            }
        }
        mover = (PlayerMover*)isEventFinished();
        if (!mover) return;
        if (!mIsSwimming) {
            if (!mIsJumping) {
                s32 v46 = field<s32>(sEventMgr, 0xC8) + 0x118;
                f32 x92 = field<f32>(v46, 0x0);
                f32 x93 = field<f32>(v46, 0x4);
                changeState((PlayerStateId)(x92 * x92 + x93 * x93 > 0.01f ? 1 : 0));
            } else {
                changeState(cPlayerState_Landing);
            }
        } else {
            mModel->mUpperAnim.setSpeed(1.0f);
            mModel->mLowerAnim.setSpeed(1.0f);
            changeState(cPlayerState_SwimWait);
        }
        if (bits(mPlayer->mWallInfo.mScale) == 0x3F800000) mMover->updateSafePoint(mPosition, true, true);
        sSoundMgr->enableAllSources();
        return;
    case 9:
        mMoveInput->x = mWallInfo->mIsFlipped ? -0.05f : 0.05f;
        mFissureModel->calc(-0.05f);
        stateTimer2 = mStateMgr->mStateTimer;
        field<u8>(mMover, 0x52A) = stateTimer2 <= 0x5F ? 1 : 0;
        p13 = &sMenuMgr->mFlags;
        *p13 |= 4;
        if (stateTimer2 == 0x1E) {
            mShowsFissure = true;
        } else if (stateTimer2 == 0x46) {
            mFissureModel->mIsPaused = false;
            u8* p14 = &sWorldRenderer->mListSkipFlags;
            *p14 &= ~1;
        } else if (stateTimer2 == 0x5B) {
            mPlayer->mMover->mFresco->setHidden(false);
        } else if (stateTimer2 == 0x58) {
            sEventMgr->setFlag(0x3C4, false);
        } else if (stateTimer2 == 0x5F) {
            PlayerObject* player = mPlayer;
            bool isFlipped = player->mWallInfo.mIsFlipped;
            player->mWallTracer->clearActor();
            mPlayer->mWallInfo.reset();
            mPlayer->mWallInfo.mIsFlipped = isFlipped;
            mPlayer->mWallScaleGoal = 0.0f;
            mPlayer->mWallInfo.mScale = 0.0f;
            sead::Vector3f* vector3f = &mPlayer->mWallInfo.mNormal;
            vector3f->x = -1.0f;
            vector3f->y = 0.0f;
            vector3f->z = 0.0f;
            sead::Matrix33f* matrix33f2 = &mPlayer->mWallTracer->mAxes;
            matrix33f2->m[0][0] = -matrix33f2->m[0][0];
            matrix33f2->m[0][1] = -matrix33f2->m[0][1];
            matrix33f2->m[0][2] = -matrix33f2->m[0][2];
            matrix33f2->m[2][0] = -matrix33f2->m[2][0];
            matrix33f2->m[2][1] = -matrix33f2->m[2][1];
            matrix33f2->m[2][2] = -matrix33f2->m[2][2];
        } else if (stateTimer2 == 0x4B) {
            sFilterMgr->endExtraFilter(0x14);
            sSceneEnvMgr->applyFilter();
            if (mStateMgr->mIsUsingHintGlasses) sFilterMgr->showGlassFilter(false);
            bool v68 = sSoundMgr->isBgmPlaying();
            if (!v68) {
                bool v70 = sSoundMgr->playsDarkWorldIntro(&sStageMgr->mLocation);
                if (!v70) {
                    sSoundMgr2 = sSoundMgr;
                    v72 = 1;
                    v73 = 0xA;
                } else {
                    sSoundMgr2 = sSoundMgr;
                    v72 = 1;
                    sSoundMgr2->mWaitsForEventBgm = true;
                    v73 = 0x3C;
                }
                sSoundMgr2->playLocationBgm(v73, v72);
            }
        }
        if ((u8)mFissureModel->mStateMachine.mState == 0) {
            PlayerStateMgr* stateMgr2 = mStateMgr;
            if ((u32)stateMgr2->mStateTimer > 0x7D) {
                RoomChangeEvent* roomChangeEvent = stateMgr2->mRoomChangeEvent;
                if (roomChangeEvent && roomChangeEvent->finish(false)) {
                    s32 v76 = field<s32>(sEventMgr, 0xC8) + 0x118;
                    f32 x124 = field<f32>(v76, 0x0);
                    f32 x125 = field<f32>(v76, 0x4);
                    changeState((PlayerStateId)(x124 * x124 + x125 * x125 <= 0.01f ? 0 : 1));
                }
            }
        }
        sSoundMgr->holdSE("SE_S_URAOMOTE_AFTER", NULL);
        return;
    case 10:
        mMoveInput->x = mWallInfo->mIsFlipped ? -0.05f : 0.05f;
        mFissureModel->calc(0.05f);
        p16 = &sMenuMgr->mFlags;
        *p16 |= 4;
        stateTimer3 = mStateMgr->mStateTimer;
        if (stateTimer3 == 0x3E8) mShowsFissure = false;
        fissure = mFissure;
        if ((u8)(u16)fissure->mArgs[1] == 5) {
            s32 v81 = (u8)(u16)fissure->mArgs[2];
            if (v81 == 5 || v81 == 6 || v81 == 7 || v81 == 8) {
                if (stateTimer3 > 0xA) goto L3B8;
                goto L3C6;
            }
        }
        if (stateTimer3 > 0x2D) goto L3B8;
    L3C6:;
        vector3f2 = &mPlayer->mWallTracer->mPosition;
        x134 = field<f32>(vector3f2, 0xC);
        x136 = field<f32>(vector3f2, 0x14);
        x135 = field<f32>(vector3f2, 0x18);
        v82 = field<s32>(vector3f2, 0x24);
        x137 = field<f32>(vector3f2, 0x20);
        x138 = field<f32>(vector3f2, 0x1C);
        x139 = field<f32>(vector3f2, 0x10);
        x140 = field<f32>(vector3f2, 0x28);
        h3dBoneTransform.mFlags = v82;
        matrix3.m[2][3] = x137;
        matrix3.m[2][2] = x138;
        matrix3.m[1][3] = x139;
        matrix3.m[1][2] = x134;
        matrix3.m[2][0] = x136;
        matrix3.m[2][1] = x135;
        x141 = field<f32>(vector3f2, 0x2C);
        h3dBoneTransform.mScale.y = x141;
        x142 = x141;
        matrix3.m[1][2] = flt(v82);
        matrix3.m[1][3] = x140;
        matrix3.m[2][0] = x142;
        (f32&)h3dBoneTransform.mFlags = -x134;
        h3dBoneTransform.mScale.x = -x139;
        h3dBoneTransform.mScale.y = -x136;
        if (mPlayer->mWallInfo.mIsFlipped) {
            x142 = -x142;
            matrix3.m[2][0] = x142;
            matrix3.m[1][2] = -flt(v82);
            matrix3.m[1][3] = -x140;
            (f32&)h3dBoneTransform.mFlags = -(-x134);
            h3dBoneTransform.mScale.x = -(-x139);
            h3dBoneTransform.mScale.y = -(-x136);
        }
        vector18.x = matrix3.m[1][2];
        vector18.y = matrix3.m[1][3];
        vector18.z = x142;
        vector18.setMul(vector18, sStageChangeWallOffset.x);
        vector18.setMulAdd(sStageChangeWallOffset.y, *(sead::Vector3f*)&matrix3.m[2][1], vector18);
        vector18.setMulAdd(sStageChangeWallOffset.z, *(sead::Vector3f*)&h3dBoneTransform, vector18);
        vector17.setAdd(vector18, *vector3f2);
        x156 = vector17.x;
        y4 = vector17.y;
        z = vector17.z;
        h3dBoneTransform.mMatrix.m[0][0] = matrix3.m[1][2];
        m = matrix3.m[2][1];
        h3dBoneTransform.mMatrix.m[0][3] = x156;
        h3dBoneTransform.mMatrix.m[0][1] = m;
        flags4 = flt(h3dBoneTransform.mFlags);
        h3dBoneTransform.mMatrix.m[1][0] = matrix3.m[1][3];
        m2 = matrix3.m[2][2];
        h3dBoneTransform.mMatrix.m[0][2] = flags4;
        h3dBoneTransform.mMatrix.m[1][1] = m2;
        h3dBoneTransform.mMatrix.m[1][2] = h3dBoneTransform.mScale.x;
        h3dBoneTransform.mMatrix.m[1][3] = y4;
        h3dBoneTransform.mMatrix.m[2][0] = matrix3.m[2][0];
        h3dBoneTransform.mMatrix.m[2][1] = matrix3.m[2][3];
        h3dBoneTransform.mMatrix.m[2][2] = h3dBoneTransform.mScale.y;
        h3dBoneTransform.mMatrix.m[2][3] = z;
        mFissureModel->setMatrix(&h3dBoneTransform.mMatrix);
        goto L431;
    L3B8:;
        field<u8>(mMover, 0x52A) = 1;
    L431:;
        if (stateTimer3 == 0x14) {
            sEventMgr->setFlag(0x3C4, true);
        } else if (stateTimer3 == 5) {
            mFissureModel->mIsPaused = false;
        } else if (stateTimer3 == 0x15) {
            mPlayer->mMover->mFresco->setHidden(true);
        }
        if ((u8)mFissureModel->mStateMachine.mState == 2) {
            u8* p17 = &sWorldRenderer->mListSkipFlags;
            *p17 |= 1;
        }
        if (stateTimer3 == 0x14) {
            FilterMgr* sFilterMgr2 = sFilterMgr;
            sFilterMgr2->hideGlassFilter();
            sFilterMgr2->startExtraFilter("Environment/PESlitFilter.bch", NULL, 0x14);
            sFilterMgr2->mCurrentExtraFilter->playMaterialAnim(mWallInfo->mIsFlipped ? 1 : 0);
            sFilterMgr2->resumeExtraFilter(-1);
        }
        if (mFissureAnimation) {
            if (stateTimer3 < 0x78) goto L553;
            mover = (PlayerMover*)mIsFissureChangeRequested;
            if (mover) return;
            if (mIsChangeStarted) goto L556;
            f32 fissureFrame = mFissureFrame;
            f32 x173 = fissureFrame + mFissureSpeed;
            bool v97 = mIsFissureLooped;
            mFissureFrame = x173;
            mPrevFissureFrame = fissureFrame;
            f32 fissureFrameNum = mFissureFrameNum;
            if (!v97) {
                if (x173 > fissureFrameNum) {
                    mFissureFrame = fissureFrameNum;
                } else {
                    if (!(x173 > 0.0f)) x173 = 0.0f;
                    mFissureFrame = x173;
                }
            } else if (!(x173 > fissureFrameNum)) {
                if (x173 < 0.0f) {
                    s32 v98 = mFissureLoops + 1;
                    mFissureFrame = x173 + fissureFrameNum;
                    mFissureLoops = v98;
                }
            } else {
                s32 v99 = mFissureLoops + 1;
                mFissureFrame = x173 - fissureFrameNum;
                mFissureLoops = v99;
            }
            evaluateBone(&h3dBoneTransform, *mFissureAnimation, 0, mFissureFrame);
            nn::math::MTX34Copy(&matrix3, &h3dBoneTransform.mMatrix);
            f32 x182 = h3dBoneTransform.mScale.x;
            matrix3.m[0][0] *= x182;
            matrix3.m[1][0] *= x182;
            matrix3.m[2][0] *= x182;
            f32 y5 = h3dBoneTransform.mScale.y;
            matrix3.m[0][1] *= y5;
            matrix3.m[1][1] *= y5;
            matrix3.m[2][1] *= y5;
            f32 z2 = h3dBoneTransform.mScale.z;
            matrix3.m[0][2] *= z2;
            matrix3.m[1][2] *= z2;
            matrix3.m[2][2] *= z2;
            sead::Vector3f* vector3f3 = &mPlayer->mWallTracer->mPosition;
            matrix2.m[0][0] = field<f32>(vector3f3, 0xC);
            matrix2.m[0][1] = field<f32>(vector3f3, 0x18);
            matrix2.m[0][2] = field<f32>(vector3f3, 0x24);
            matrix2.m[0][3] = vector3f3->x;
            matrix2.m[1][0] = field<f32>(vector3f3, 0x10);
            matrix2.m[1][1] = field<f32>(vector3f3, 0x1C);
            matrix2.m[1][2] = field<f32>(vector3f3, 0x28);
            matrix2.m[1][3] = vector3f3->y;
            matrix2.m[2][0] = field<f32>(vector3f3, 0x14);
            matrix2.m[2][1] = field<f32>(vector3f3, 0x20);
            matrix2.m[2][2] = field<f32>(vector3f3, 0x2C);
            matrix2.m[2][3] = vector3f3->z;
            invertMatrix(&matrix, &matrix2);
            multiplyMatrix(&matrix3, &matrix3, &matrix);
            multiplyMatrix(&matrix3, &matrix2, &matrix3);
            PlayerFresco* fresco = mPlayer->mMover->mFresco;
            copyMatrix((sead::Matrix34f*)((u8*)fresco->mModel + 0x1F0), &matrix3);
            if (!mIsFissureLooped) {
                if (!(mFissureSpeed >= 0.0f)) {
                    if (!(mFissureFrame <= 0.0f)) goto L50B;
                } else if (mFissureFrame != mFissureFrameNum) {
                    goto L50B;
                }
                makeIdentity((sead::Matrix34f*)((u8*)fresco->mModel + 0x1F0));
                goto L528;
            }
        L50B:;
            copyMatrix((sead::Matrix34f*)((u8*)fresco->mModel + 0x1F0), &matrix3);
            goto L553;
        }
        if ((u8)mFissureModel->mStateMachine.mState != 2 || stateTimer3 <= 0xB4) goto L553;
        mover = (PlayerMover*)mIsFissureChangeRequested;
        if (mover) return;
        if (mIsChangeStarted) goto L556;
    L528:;
        roomChangeEvent2 = mStateMgr->mRoomChangeEvent;
        if (roomChangeEvent2 && roomChangeEvent2->finish(false)) {
            if (mFissureAnimation) sEventMgr->setFlag(0x161, true);
            mIsFissureChangeRequested = true;
            Course course = sStageMgr->mLocation.mCourse;
            if (course != cCourse_DungeonWind) {
                if (course > cCourse_DungeonWind) {
                    if (course == cCourse_DungeonHera || course == cCourse_DungeonCastle || course == cCourse_DungeonSand || course == cCourse_AttractionLight) goto L56B;
                } else if (course == cCourse_FieldLight || course == cCourse_IndoorLight || course == cCourse_CaveLight || course == cCourse_DungeonEast) {
                    goto L56B;
                }
                sSoundMgr->playSE(sead::SafeString("SE_S_URAOMOTE_TO_OMOTE"), NULL);
                goto L550;
            }
        L56B:;
            sSoundMgr->playSE(sead::SafeString("SE_S_URAOMOTE_TO_URA"), NULL);
        L550:;
            func_00296090(sSoundMgr);
        }
    L553:;
        mover = (PlayerMover*)mIsFissureChangeRequested;
        if (mover) return;
    L556:;
        sSoundMgr->holdSE("SE_S_URAOMOTE_START", NULL);
        sSoundMgr->updateFissureBgm(stateTimer3);
        return;
    case 11:
        mPlayer->setSilhouetteEnabled(false);
        v122 = 1;
        v123 = v122;
        v124 = 0xA;
        sLightMgr->mIsJumpingToPlayer = v122;
        cameraTarget = mPlayer->mCameraTarget;
        holdFrames = cameraTarget->mHoldFrames;
        if ((u32)holdFrames <= 1) holdFrames = v123;
        cameraTarget->mHoldFrames = holdFrames;
        sStageMgr2 = sStageMgr;
        v125 = sStageMgr2->mLocation.mCourse;
        v126 = 0xE;
        if (v125 == v126) {
            v125 = sStageMgr2->mLocation.mStage;
            v126 = 0;
        }
        stateMgr3 = mStateMgr;
        if (v125 == v126) v124 = 0xF;
        if ((u32)stateMgr3->mStateTimer > (u32)v124) {
            s32 v127 = mStairsAngle - sStairsTurnSpeed;
            mStairsAngle = v127;
            approach(mAngle, v127, 0.2f);
            makeVector(&vector23, mStairsAngle, 10.0f);
            vector23.y = 0.0f;
            vector14.setAdd(mStairsCenter, vector23);
            f32 y6 = vector14.y;
            f32 z3 = vector14.z;
            mTarget.x = vector14.x;
            mTarget.y = y6;
            mTarget.z = z3;
            climbTo(&mTarget, true, 0.02f);
        } else {
            approach(mAngle, mTargetAngle, 0.1f);
            f32 x239 = (f32)(u32)mStateMgr->mStateTimer / (f32)v124;
            if (x239 > 1.0f) x239 = 1.0f;
            vector.setMul(mTarget, x239);
            f32 y7 = vector.y;
            f32 z4 = vector.z;
            vector26.x = vector.x;
            vector26.y = y7;
            vector26.z = z4;
            vector5.setMul(mStairsPoint, 1.0f - x239);
            f32 y8 = vector5.y;
            f32 z5 = vector5.z;
            vector20.x = vector5.x;
            vector20.y = y8;
            vector20.z = z5;
            vector9.setAdd(vector26, vector20);
            f32 y9 = vector9.y;
            f32 z6 = vector9.z;
            vector2.x = vector9.x;
            vector2.y = y9;
            vector2.z = z6;
            climbTo(&vector2, (u32)mStateMgr->mStateTimer >= (u32)v124 ? 1 : 0, 0.02f);
            if (mStateMgr->mStateTimer == v124) mStairsAngle = mStairsStartAngle;
        }
        mover = (PlayerMover*)mStateMgr;
        if ((u32)(s32)mover->mVelocity < (u32)0x50 || mIsChangeStarted) return;
        mover = (PlayerMover*)bits(mover->mSafePoint.mPosition.z);
        if (!mover) return;
        mover = (PlayerMover*)((RoomChangeEvent*)mover)->finish(true);
        if (!mover) return;
        goto L5F0;
    case 12:
        mPlayer->setSilhouetteEnabled(false);
        v122 = 1;
        v139 = v122;
        sLightMgr->mIsJumpingToPlayer = v122;
        cameraTarget2 = mPlayer->mCameraTarget;
        holdFrames2 = cameraTarget2->mHoldFrames;
        if ((u32)holdFrames2 <= 1) holdFrames2 = v139;
        cameraTarget2->mHoldFrames = holdFrames2;
        if ((u32)mStateMgr->mStateTimer > 0xA) {
            s32 v140 = sStairsTurnSpeed + mStairsAngle;
            mStairsAngle = v140;
            approach(mAngle, v140, 0.2f);
            makeVector(&vector27, mStairsAngle, 10.0f);
            vector27.y = 0.0f;
            vector3.setAdd(mStairsCenter, vector27);
            f32 y10 = vector3.y;
            f32 z7 = vector3.z;
            mTarget.x = vector3.x;
            mTarget.y = y10;
            mTarget.z = z7;
            climbTo(&mTarget, true, -0.01f);
        } else {
            approach(mAngle, mTargetAngle, 0.1f);
            f32 x274 = (f32)(u32)mStateMgr->mStateTimer * 0.1f;
            if (x274 > 1.0f) x274 = 1.0f;
            vector12.setMul(mTarget, x274);
            f32 y11 = vector12.y;
            f32 z8 = vector12.z;
            vector25.x = vector12.x;
            vector25.y = y11;
            vector25.z = z8;
            vector15.setMul(mStairsPoint, 1.0f - x274);
            f32 y12 = vector15.y;
            f32 z9 = vector15.z;
            vector28.x = vector15.x;
            vector28.y = y12;
            vector28.z = z9;
            vector19.setAdd(vector25, vector28);
            f32 y13 = vector19.y;
            f32 z10 = vector19.z;
            vector6.x = vector19.x;
            vector6.y = y13;
            vector6.z = z10;
            climbTo(&vector6, (u32)mStateMgr->mStateTimer >= 0xA ? 1 : 0, -0.01f);
            if (mStateMgr->mStateTimer == 0xA) mStairsAngle = mStairsStartAngle;
        }
        mover = (PlayerMover*)mStateMgr;
        if ((u32)(s32)mover->mVelocity < (u32)0x50 || mIsChangeStarted) return;
        mover = (PlayerMover*)bits(mover->mSafePoint.mPosition.z);
        if (!mover) return;
        mover = (PlayerMover*)((RoomChangeEvent*)mover)->finish(true);
        if (!mover) return;
        goto L5F0;
    case 13:
        sMapMgr2 = sMapMgr;
        x293 = sMapMgr2->mEntrance.mPosition.x;
        y14 = sMapMgr2->mEntrance.mPosition.y;
        z11 = sMapMgr2->mEntrance.mPosition.z;
        vector7.x = x293;
        vector7.y = y14;
        vector7.z = z11;
        if (!mHasStairs || (u32)mStateMgr->mStateTimer > 0x8C) {
            sead::Vector3f* position10 = mPosition;
            position10->x = x293;
            position10->y = vector7.y;
            position10->z = vector7.z;
            *mAngle = sMapMgr->mEntrance.mAngle;
            changeState(cPlayerState_Wait);
            return;
        }
        velocity7 = mVelocity;
        velocity7->x = sead::Vector3f::zero.x;
        velocity7->y = sead::Vector3f::zero.y;
        velocity7->z = sead::Vector3f::zero.z;
        mPlayer->setSilhouetteEnabled(false);
        sLightMgr2 = sLightMgr;
        for (s32 i = 0; sLightMgr2->mTransitions.mPtrNum > i; i++) {
            void* p18 = (u32)sLightMgr2->mTransitions.mPtrNum > (u32)i ? sLightMgr2->mTransitions.mPtrs[i] : NULL;
            LightFollower* lightFollower = (LightFollower*)field<s32>(p18, 0x20);
            if (lightFollower) lightFollower->jumpTo(&vector7);
            LightFollower* lightFollower2 = (LightFollower*)field<s32>(p18, 0x24);
            if (lightFollower2) lightFollower2->jumpTo(&vector7);
        }
        if (mStateMgr->mStateTimer == 1) {
            s32 angle2 = sMapMgr->mEntrance.mAngle;
            f32* p19 = &sSinCosTable[((u32)angle2 >> 0x18) * 4];
            f32 x302 = *p19 + p19[1] * ((f32)(u32)(angle2 & 0xFFFFFF) * 5.9604645e-8f);
            if (!(x302 > 0.0f)) x302 = -x302;
            if (x302 < 0.5f) mCameraRequest.mFrames = sCameraMgr->requestStairs(&mCameraRequest, true, true);
        }
        if (mStateMgr->mStateTimer != 0) {
            PlayerCameraTarget* cameraTarget3 = mPlayer->mCameraTarget;
            s32 holdFrames3 = cameraTarget3->mHoldFrames;
            if ((u32)holdFrames3 <= 1) holdFrames3 = 1;
            cameraTarget3->mHoldFrames = holdFrames3;
        }
        if (mStateMgr->mStateTimer == 0x21) {
            mCameraRequest.~CameraRequest();
            mCameraRequest.mId = 0;
        }
        playMoveAnim(false, cPlayerAnim_Walk, 0.099999994f);
        if ((u32)mStateMgr->mStateTimer <= 0x3C) {
            s32 stairsAngle = mStairsAngle;
            s32 v165 = (s32)((join(0, stairsAngle) + (s64)(s32)(s32)0x88888889 * stairsAngle) >> 32);
            s32 v166 = mTargetAngle - ((v165 >> 5) - (v165 >> 0x1F));
            mTargetAngle = v166;
            *mAngle = v166 + (s32)(s32)0xC0000000;
            makeVector(&mTarget, mTargetAngle, 2.0f);
            mTarget.y = 0.0f;
            mStairsCenter.y = mStairsCenter.y + mStairsPoint.y * 0.016666668f;
            mTarget.setAdd(mTarget, mStairsCenter);
            sead::Vector3f* position9 = mPosition;
            position9->x = mTarget.x;
            position9->y = mTarget.y;
            position9->z = mTarget.z;
            return;
        }
        position6 = mPosition;
        x315 = position6->x - vector7.x;
        x316 = position6->y - vector7.y;
        x317 = position6->z - vector7.z;
        if (x315 * x315 + x316 * x316 + x317 * x317 > 0.0036f) {
            vector29.setSub(vector7, *position6);
            f32 x322 = vector29.x;
            f32 z12 = vector29.z;
            vector10.x = x322;
            vector10.z = z12;
            vector10.y = 0.0f;
            if (x322 * x322 + 0.0f * 0.0f + z12 * z12 > 0.0036f && vector10.normalize() > 0.0f) {
                sead::Vector3f* position8 = mPosition;
                vector21.setMul(vector10, 0.06f);
                f32 y15 = vector21.y;
                f32 z13 = vector21.z;
                vector30.x = vector21.x;
                vector30.y = y15;
                vector30.z = z13;
                position8->setAdd(*position8, vector30);
                return;
            }
        }
        position7 = mPosition;
        position7->x = vector7.x;
        position7->y = vector7.y;
        position7->z = vector7.z;
        *mAngle = sMapMgr->mEntrance.mAngle;
        mCameraRequest.~CameraRequest();
        mPlayer->setSilhouetteEnabled(true);
        changeState(cPlayerState_Wait);
        mIsChangeStarted = true;
        return;
    case 14:
        sMapMgr3 = sMapMgr;
        x342 = sMapMgr3->mEntrance.mPosition.x;
        y16 = sMapMgr3->mEntrance.mPosition.y;
        z14 = sMapMgr3->mEntrance.mPosition.z;
        vector31.x = x342;
        vector31.y = y16;
        vector31.z = z14;
        if (!mHasStairs || (u32)mStateMgr->mStateTimer > 0x8C) {
            sead::Vector3f* position15 = mPosition;
            position15->x = x342;
            position15->y = vector31.y;
            position15->z = vector31.z;
            *mAngle = sMapMgr->mEntrance.mAngle;
            changeState(cPlayerState_Wait);
            return;
        }
        velocity8 = mVelocity;
        velocity8->x = sead::Vector3f::zero.x;
        velocity8->y = sead::Vector3f::zero.y;
        velocity8->z = sead::Vector3f::zero.z;
        mPlayer->setSilhouetteEnabled(false);
        sLightMgr3 = sLightMgr;
        for (s32 j = 0; sLightMgr3->mTransitions.mPtrNum > j; j++) {
            void* p22 = (u32)sLightMgr3->mTransitions.mPtrNum > (u32)j ? sLightMgr3->mTransitions.mPtrs[j] : NULL;
            LightFollower* lightFollower3 = (LightFollower*)field<s32>(p22, 0x20);
            if (lightFollower3) lightFollower3->jumpTo(&vector31);
            LightFollower* lightFollower4 = (LightFollower*)field<s32>(p22, 0x24);
            if (lightFollower4) lightFollower4->jumpTo(&vector31);
        }
        if (mStateMgr->mStateTimer == 1) {
            s32 angle3 = sMapMgr->mEntrance.mAngle;
            f32* p23 = &sSinCosTable[((u32)angle3 >> 0x18) * 4];
            f32 x351 = *p23 + p23[1] * ((f32)(u32)(angle3 & 0xFFFFFF) * 5.9604645e-8f);
            if (!(x351 > 0.0f)) x351 = -x351;
            if (x351 < 0.5f) mCameraRequest.mFrames = sCameraMgr->requestStairs(&mCameraRequest, false, true);
        }
        if (mStateMgr->mStateTimer != 0) {
            PlayerCameraTarget* cameraTarget4 = mPlayer->mCameraTarget;
            s32 holdFrames4 = cameraTarget4->mHoldFrames;
            if ((u32)holdFrames4 <= 1) holdFrames4 = 1;
            cameraTarget4->mHoldFrames = holdFrames4;
        }
        if (mStateMgr->mStateTimer == 0x21) {
            mCameraRequest.~CameraRequest();
            mCameraRequest.mId = 0;
        }
        playMoveAnim(false, cPlayerAnim_Walk, 0.099999994f);
        if ((u32)mStateMgr->mStateTimer <= 0x3C) {
            s32 stairsAngle2 = mStairsAngle;
            s32 v184 = (s32)((join(0, stairsAngle2) + (s64)(s32)(s32)0x88888889 * stairsAngle2) >> 32);
            s32 v185 = mTargetAngle + ((v184 >> 5) - (v184 >> 0x1F));
            mTargetAngle = v185;
            *mAngle = v185 + 0x40000000;
            makeVector(&mTarget, mTargetAngle, 1.0f);
            mTarget.y = 0.0f;
            mStairsCenter.y = mStairsCenter.y - mStairsPoint.y * 0.016666668f;
            mTarget.setAdd(mTarget, mStairsCenter);
            sead::Vector3f* position14 = mPosition;
            position14->x = mTarget.x;
            position14->y = mTarget.y;
            position14->z = mTarget.z;
            return;
        }
        position11 = mPosition;
        x364 = position11->x - vector31.x;
        x365 = position11->y - vector31.y;
        x366 = position11->z - vector31.z;
        if (x364 * x364 + x365 * x365 + x366 * x366 > 0.0036f) {
            vector13.setSub(vector31, *position11);
            f32 x371 = vector13.x;
            f32 z15 = vector13.z;
            vector22.x = x371;
            vector22.z = z15;
            vector22.y = 0.0f;
            if (x371 * x371 + 0.0f * 0.0f + z15 * z15 > 0.0036f && vector22.normalize() > 0.0f) {
                sead::Vector3f* position13 = mPosition;
                vector24.setMul(vector22, 0.06f);
                f32 y17 = vector24.y;
                f32 z16 = vector24.z;
                vector16.x = vector24.x;
                vector16.y = y17;
                vector16.z = z16;
                position13->setAdd(*position13, vector16);
                return;
            }
        }
        position12 = mPosition;
        position12->x = vector31.x;
        position12->y = vector31.y;
        position12->z = vector31.z;
        *mAngle = sMapMgr->mEntrance.mAngle;
        mCameraRequest.~CameraRequest();
        mPlayer->setSilhouetteEnabled(true);
        changeState(cPlayerState_Wait);
        mIsChangeStarted = true;
        return;
    case 8: default:
        return;
    }
    changeState(cPlayerState_Wait);
    return;
L5F0:;
    mIsStairsChangeRequested = v122;
    mIsChangeStarted = v122;
}

PlayerStateStageChange::PlayerStateStageChange(PlayerStateArg* a1)
    : PlayerState(a1), mCameraRequest(0)
{
    mTarget.x = 0.0f;
    mTarget.y = 0.0f;
    mTarget.z = 0.0f;
    mStartPosition.x = 0.0f;
    mStartPosition.y = 0.0f;
    mStartPosition.z = 0.0f;
    unk88 = 0;
    mIsSwimming = false;
    unk8A = 0;
    mHasLanded = false;
    mIsJumping = false;
    FissureModel* fissureModel = mPlayer->mFissureModel;
    unk94 = 0;
    mFissureModel = fissureModel;
    mFissure = NULL;
    mFissureFrame = 0.0f;
    mPrevFissureFrame = 0.0f;
    mFissureSpeed = 1.0f;
    mFissureFrameNum = 0.0f;
    mFissureLoops = 0;
    mIsFissureLooped = false;
    mIsFissureChangeRequested = false;
    mIsChangeStarted = false;
    unkBA = 0;
    mShowsFissure = true;
    mAreaChangeId = 0;
    mStairsPoint.x = 0.0f;
    mStairsPoint.y = 0.0f;
    mStairsPoint.z = 0.0f;
    mStairsCenter.x = 0.0f;
    mStairsCenter.y = 0.0f;
    mStairsCenter.z = 0.0f;
    mStairsAngle = 0;
    mStairsStartAngle = 0;
    mIsStairsChangeRequested = false;
    mNeedsEvent = false;
    mHasStairs = false;
    mIsWalkingIn = false;
    mFrames = 0;
    mHasHeightOffset = false;
    mHeightOffset = 0;
}

PlayerStateStageChange::~PlayerStateStageChange()
{
    RoomChangeEvent* roomChangeEvent = mStateMgr->mRoomChangeEvent;
    if (roomChangeEvent && roomChangeEvent->mKind != cRoomChangeKind_Floor) roomChangeEvent->finish(true);
    PlayerStateMgr* stateMgr = mStateMgr;
    if (!stateMgr->mIsDestroying) {
        if ((u16)stateMgr->mState == 0x61) {
            FissureModel* fissureModel = mFissureModel;
            s8 state = fissureModel->mStateMachine.mState;
            if (state != 0) {
                if (state != -1) {
                    StateMachine<FissureModel>::Exit* exit = fissureModel->mStateMachine.mExit;
                    if (field<s32>(exit, state * 8) == 0) {
                        s32 v3 = field<s32>(exit, state * 8 + 0x4);
                        if ((v3 & 1) == 0 || v3 == 0) goto L30;
                    }
                    (fissureModel->mStateMachine.mOwner->*exit[state])(0);
                }
            L30:;
                EventPlayer* events = fissureModel->mStateMachine.mEvents;
                s32 state2 = (u8)fissureModel->mStateMachine.mState;
                fissureModel->mStateMachine.mState = 0;
                fissureModel->mStateMachine.mTimer = 0;
                fissureModel->mStateMachine.mPrevState = state2;
                if (events) {
                    const char* p = ((sead::SafeString*)field<s32>(fissureModel, 0xC))->cstr();
                    fissureModel->mStateMachine.mEvents->start(p);
                }
                s8 state3 = fissureModel->mStateMachine.mState;
                StateMachine<FissureModel>::Enter* enter = fissureModel->mStateMachine.mEnter;
                if (field<s32>(enter, state3 * 8) == 0) {
                    s32 v8 = field<s32>(enter, state3 * 8 + 0x4);
                    if ((v8 & 1) == 0 || v8 == 0) goto L5B;
                }
                (fissureModel->mStateMachine.mOwner->*enter[state3])();
            }
        L5B:;
            mPlayer->mMover->mFresco->setHidden(false);
        }
        mPlayer->setSilhouetteEnabled(true);
        mMover->mIsBodyCheckEnabled = true;
    }
}

void transformTriangles(DynamicMesh* mesh, sead::Matrix34f* matrix)
{
    for (s32 i = 0; i < mesh->mTriangleNum; i++) {
        s32 v = i * 9;
        for (s32 j = 0; j < 3; j++) {
            s32 v2 = j * 3;
            DynamicMeshTriangle* triangles = mesh->mTriangles;
            if ((u32)mesh->mTriangleNum > (u32)i) triangles = (DynamicMeshTriangle*)((u8*)triangles + v * 4);
            sead::Vector3f* vector3f = (sead::Vector3f*)((u8*)triangles + v2 * 4);
            transformPoint(vector3f, matrix, vector3f);
        }
    }
}

bool SoundMgr::playSystemSE(const sead::SafeString& name, SoundHandle* handle)
{
    ActorBase* playerActor = mPlayerActor;
    if (!playerActor) return (s32)playerActor;
    return ((Actor*)playerActor)->playSE(name, handle);
}

void SoundMgr::enableAllSources()
{
    mSourceMgr->enableAll();
}

void func_004EAA8C(SoundMgr* a0, s32 a1)
{
    nw::snd::SequenceSoundHandle::writeGlobalVariable(4, a1 ^ 1);
}

// Whether this is the first stage of one of the three towers of battles.
bool isEnemyAttackLobby()
{
    StageMgr* sStageMgr2 = sStageMgr;
    Course course = sStageMgr2->mLocation.mCourse;
    if (course == cCourse_EnemyAttackS) {
        if (sStageMgr2->mLocation.mStage != 0) return false;
    } else if (course == cCourse_EnemyAttackM) {
        if (sStageMgr2->mLocation.mStage != 0) return false;
    } else if (course != cCourse_EnemyAttackL || sStageMgr2->mLocation.mStage != 0) {
        return false;
    }
    return true;
}

s32 PlayerStateStageChange::getCameraTarget(sead::Vector3f* outPosition)
{
    sead::Vector3f* position;
    f32 x2;
    f32 y2;
    f32 x;
    f32 y;
    switch (mStateMgr->mState - 0x58) {
    case 0:
        if (mIsWalkingIn) {
            x = mTarget.x;
            y = mTarget.y;
            outPosition->z = mTarget.z;
            outPosition->x = x;
            outPosition->y = y;
            return 3;
        }
        break;
    case 4: case 5: case 6:
        position = mPosition;
        x2 = position->x;
        y2 = position->y;
        outPosition->z = position->z;
        outPosition->x = x2;
        outPosition->y = y2;
        return 2;
    case 1: case 2: case 3: default:
        break;
    }
    return PlayerState::getCameraTarget(outPosition);
}

void evaluateBoneElement(H3dAnimation* animation, H3dBoneTransform* out, s32 element, f32 frame)
{
    H3dAnimElement** elements = animation->mElements;
    if ((*elements)->mPrimitive != cH3dAnimPrimitive_Matrix) {
        H3dAnimElement* elements2 = elements[element];
        if (elements2->mPrimitive == (H3dAnimPrimitive)7) {
            elements2->evaluateBakedBoneTransform(out, frame);
            return;
        }
        elements2->evaluateBoneTransform(out, frame);
    }
}

void H3dAnimElement::evaluateBoneTransform(H3dBoneTransform* out, f32 frame)
{
    f32 curves;
    f32 x;
    f32 curves2;
    f32 curves3;
    u32 flags2;
    f32 curves4;
    f32 curves5;
    f32 curves6;
    f32 curves7;
    f32 curves8;
    f32 curves9;
    u32 flags = mFlags;
    if ((s32)(flags & 0x70000) != 0) {
        flags2 = out->mFlags;
    } else {
        if ((s32)(flags & 64) != 0) {
            curves = flt((s32)mCurves[0]);
        } else {
            curves = mCurves[0]->evaluate(frame);
        }
        out->mScale.x = curves;
        if ((s32)(mFlags & 128) != 0) {
            curves2 = flt((s32)mCurves[1]);
        } else {
            curves2 = mCurves[1]->evaluate(frame);
        }
        out->mScale.y = curves2;
        if ((s32)(mFlags & 0x100) != 0) {
            curves3 = flt((s32)mCurves[2]);
        } else {
            curves3 = mCurves[2]->evaluate(frame);
        }
        u32 flags3 = out->mFlags;
        out->mScale.z = curves3;
        flags2 = flags3 & ~0x2800000;
        out->mFlags = flags2;
    }
    out->mFlags = flags2 & ~0xC000000;
    u32 flags4 = mFlags;
    if ((s32)(flags4 & 0x380000) == 0) {
        if ((s32)(flags4 & 0x200) != 0) {
            curves4 = flt((s32)mCurves[3]);
        } else {
            curves4 = mCurves[3]->evaluate(frame);
        }
        f32 x13 = curves4;
        if ((s32)(mFlags & 0x400) != 0) {
            curves5 = flt((s32)mCurves[4]);
        } else {
            curves5 = mCurves[4]->evaluate(frame);
        }
        f32 x17 = curves5;
        if ((s32)(mFlags & 0x800) != 0) {
            curves6 = flt((s32)mCurves[5]);
        } else {
            curves6 = mCurves[5]->evaluate(frame);
        }
        nn::math::RotationXYZToMatrix(&out->mMatrix, false, x13 * 40.743664f, x17 * 40.743664f, curves6 * 40.743664f);
    }
    u32 flags5 = mFlags;
    if ((s32)(flags5 & 0x1C00000) == 0) {
        if ((s32)(flags5 & 0x2000) != 0) {
            curves7 = flt((s32)mCurves[6]);
        } else {
            curves7 = mCurves[6]->evaluate(frame);
        }
        out->mMatrix.m[0][3] = curves7;
        if ((s32)(mFlags & 0x4000) != 0) {
            curves8 = flt((s32)mCurves[7]);
        } else {
            curves8 = mCurves[7]->evaluate(frame);
        }
        out->mMatrix.m[1][3] = curves8;
        if ((s32)(mFlags & 0x8000) != 0) {
            curves9 = flt((s32)mCurves[8]);
        } else {
            curves9 = mCurves[8]->evaluate(frame);
        }
        out->mMatrix.m[2][3] = curves9;
    }
}
