#include "Actor/Boss/LineXZ.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorCallbacks3.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/ActorTableFind.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/EnemyMedium.hpp"
#include "Actor/Boss/EnemyMediumAnim.hpp"
#include "Actor/Boss/EnemyMediumState.hpp"
#include "Actor/Boss/EnemyMediumStates2.hpp"
#include "Actor/Boss/EnemyMediumStates3.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/MediumStunPhase.hpp"
#include "Actor/Boss/ObjMediumSummons.hpp"
#include "Actor/Boss/WallRingAway.hpp"
#include "Actor/Boss/WallRingRay.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyMediumStick.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemySoldier.hpp"
#include "Actor/Enemy/EnemySoldierType.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/JointCallback.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjBowOfLight.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/S_00709C78_8.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Collision/HitChecker.hpp"
#include "Collision/WallTracerPolygons.hpp"
#include "Collision/WallTracerWork.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Effect/Emitter.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/ModelTexture.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/Angle.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34Rotation.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern s32 data_00697DD8[];
extern u8 data_00697E1C[];
extern u8 data_00697E40[];
extern s32 sEnemyMediumTypeInfo;

void EnemyMedium::playAnimAt(EnemyMediumAnim anim, s32 blendFrames, f32 frame)
{
    s32 requestedBlendFrames = blendFrames;
    if (blendFrames < 0) blendFrames = 0xA;
    playAnim(anim, blendFrames, 0);
    setAnimFrame(frame);
    EnemyMediumStick* stick = mStick;
    if (stick) {
        stick->playAnim(anim, requestedBlendFrames);
        AnimTrack* tracks = mStick->mAnimator->mTracks;
        if (tracks->mFrame != frame) {
            tracks->mFrame = frame;
            tracks->mIsFrameSet = true;
        }
    }
}

void EnemyMedium::init()
{
    EnemyBase::init();
    EnemyMediumStick* stick = mStick;
    if (!stick) return;
    stick->update(NULL, NULL, NULL);
}

void EnemyMedium::executeFlinch()
{
    xlink::EventELink* event = mStunEffect.mEvent;
    if (event && event->mId == mStunEffect.mId) {
        s32 flags = event->mFlags;
        if ((flags & 4) == 0 && (flags & 64) == 0) {
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (!emitterSet || event->mEffect.mCreateId != emitterSet->mCreateId || emitterSet->mEmitterNum <= 0) goto L20;
        }
        playSE2(sead::SafeString("SE_EN_FAINT"), NULL);
    }
L20:;
    if (mStunPhaseTimer.mDuration <= mStunPhaseTimer.mTime) {
        if (mStunPhase == cMediumStunPhase_Started) mStunPhase = cMediumStunPhase_Running;
        if ((u8)(u16)mArgs[1] != 0) {
            EnemyMedium* main = getMain();
            if (main && (u8)main->mStateMachine.mState != 0x16) main->mStateMachine.change(0x13);
            changeCloneStates(cEnemyMediumState_ChantToWall);
            return;
        }
        mStateMachine.change(0x13);
    }
}

void EnemyMedium::executeToWall()
{
    s32 target[4];
    s32 wallOffset[4];
    s32 effectAngles[3];
    sead::Vector3f effectPosition;
    sead::Vector3f effectDirection;
    sead::Matrix34f effectMatrix;
    s32 effect[2];
    f32 riseRate;
    f32 x;
    xlink::EventELink* id;
    f32 nextX;
    s32 isAtX;
    f32 z;
    f32 nextZ;
    s32 isForAngry;
    if ((u8)mStateMachine.mState == 0x1A) {
        isForAngry = 1;
    } else {
        isForAngry = 0;
        s32 anim = getAnim();
        if (anim == 3 && isAnimEnd()) playAnimAt(cEnemyMediumAnim_ToWallEnd, -1, 0.0f);
    }
    sead::Vector3f* wallCenter = mWallRing.getWallCenter(mTargetWall);
    s32 x5 = bits(wallCenter->x);
    s32 y = bits(wallCenter->y);
    field<s32>(target, 0x8) = bits(wallCenter->z);
    field<s32>(target, 0x0) = x5;
    field<s32>(target, 0x4) = y;
    sead::Vector3f* normal = mWallRing.getNormal(mTargetWall);
    s32 x6 = bits(normal->x);
    s32 y2 = bits(normal->y);
    field<s32>(wallOffset, 0x8) = bits(normal->z);
    field<s32>(wallOffset, 0x0) = x6;
    field<s32>(wallOffset, 0x4) = y2;
    if (isForAngry == 0) {
        ((sead::Vector3f*)wallOffset)->setMul(*(sead::Vector3f*)wallOffset, 1.5f);
    } else {
        ((sead::Vector3f*)wallOffset)->setMul(*(sead::Vector3f*)wallOffset, 1.4f);
    }
    ((sead::Vector3f*)target)->setAdd(*(sead::Vector3f*)target, *(sead::Vector3f*)wallOffset);
    field<s32>(wallOffset, 0xC) = (s32)&mStateMachine;
    s32 isAtZ = 0;
    s32 isTimeOver = 1;
    if (isForAngry == 0) {
        mWallEntryPosition.x = field<f32>(target, 0x0);
        mWallEntryPosition.y = field<f32>(target, 0x4);
        mWallEntryPosition.z = field<f32>(target, 0x8);
        u32 duration = mRiseTimer.mDuration;
        if ((s32)duration != 0) {
            u32 time = mRiseTimer.mTime;
            if ((s32)time != 0) {
                riseRate = duration <= time ? 1.0f : (f32)(u32)time * mRiseTimer.mRate;
                goto L93;
            }
        }
        riseRate = 0.0f;
    L93:;
        f32 riseHeight = 2.0f;
        mScale = 1.0f + riseRate * 0.100000024f;
        mPosition.y = mStartPosition.y + ((u8)(u16)mArgs[1] == 0 ? riseHeight : 1.5f) * riseRate;
        u32 time2 = mStateTimer.mTime;
        s32 effectFrame = mIsNeighborWall ? 0xC : 0xA;
        if ((s32)time2 == effectFrame) {
            sead::Vector3f* wallCenter3 = mWallRing.getWallCenter(mTargetWall);
            f32 x19 = wallCenter3->x;
            f32 y3 = wallCenter3->y;
            effectPosition.z = wallCenter3->z;
            effectPosition.x = x19;
            effectPosition.y = y3;
            f32 y4 = mStartPosition.y;
            if ((u8)(u16)mArgs[1] != 0) riseHeight = 1.5f;
            effectPosition.y = riseHeight + y4;
            sead::Vector3f* normal7 = mWallRing.getNormal(mTargetWall);
            f32 x20 = normal7->x;
            f32 y5 = normal7->y;
            xlink::EventELink* event = (xlink::EventELink*)isAtZ;
            effectDirection.z = normal7->z;
            effectDirection.x = x20;
            effectDirection.y = y5;
            xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
            if (!effects) {
                id = event;
            } else {
                xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "ToImage");
                event = ((xlink::HandleELink*)effect)->mEvent;
                id = (xlink::EventELink*)((xlink::HandleELink*)effect)->mId;
            }
            field<s32>(target, 0xC) = (s32)&effectMatrix;
            s32 v9 = angleOf(effectDirection);
            effectAngles[0] = 0;
            effectAngles[1] = v9;
            effectAngles[2] = 0;
            makeMatrixXYZ((sead::Matrix34f*)field<s32>(target, 0xC), (s32*)effectAngles, &effectPosition);
            if (event && (u32)event->mId == (u32)(s32)id) event->setMatrix(&effectMatrix);
        }
    } else {
        if (mAngryCameraAngleOffset == 0) {
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            f32 playerX = playerPosition->x;
            f32 targetX = field<f32>(target, 0x0);
            f32 x38 = field<f32>(target, 0x8);
            f32 playerDiffZ = playerPosition->z - x38;
            if (__builtin_sqrtf((playerX - targetX) * (playerX - targetX) + playerDiffZ * playerDiffZ) < 2.1f) {
                targetX = targetX < playerX ? targetX - 1.6f : targetX + 1.6f;
                field<f32>(target, 0x0) = targetX;
            }
            f32 x40 = mAngryCameraStartAt.y + sAngryCameraOffset.y;
            f32 x41 = x38 + sAngryCameraOffset.z;
            mAngryCameraAt.x = targetX + sAngryCameraOffset.x;
            mAngryCameraAt.y = x40;
            mAngryCameraAt.z = x41;
            mAngryCameraAngleOffset = (s32)(s32)0xF5555560;
            mWallEntryPosition.x = field<f32>(target, 0x0);
            mWallEntryPosition.y = field<f32>(target, 0x4);
            mWallEntryPosition.z = field<f32>(target, 0x8);
        }
        isTimeOver = (s32)mStateMachine.mTimer > 0x1E ? 1 : 0;
        mAngryEvent.update();
    }
    f32 x46 = mWallEntryPosition.x;
    f32 x47 = mPosition.x;
    f32 stepX = (x46 - x47) * 0.19f;
    if (!(stepX > 0.0f)) stepX = -stepX;
    if (stepX < 0.01f) {
        stepX = 0.01f;
    } else if (stepX > 1.5f) {
        stepX = 1.5f;
    }
    if (!(x47 < x46)) {
        if (!(x47 > x46)) {
            isAtX = 1;
            goto L117;
        }
        nextX = x47 - stepX;
        if (!(nextX <= x46) && !(nextX > x47)) goto L115;
    } else {
        nextX = x47 + stepX;
        if (!(x46 <= nextX) && !(x47 > nextX)) goto L115;
    }
    isAtX = 1;
    mPosition.x = x46;
    goto L117;
L115:;
    isAtX = isAtZ;
    mPosition.x = nextX;
L117:;
    z = mWallEntryPosition.z;
    f32 z2 = mPosition.z;
    f32 stepZ = (z - z2) * 0.19f;
    if (!(stepZ > 0.0f)) stepZ = -stepZ;
    if (stepZ < 0.01f) {
        stepZ = 0.01f;
    } else if (stepZ > 1.5f) {
        stepZ = 1.5f;
    }
    if (!(z2 < z)) {
        if (!(z2 > z)) {
            isAtZ = 1;
            goto L13D;
        }
        nextZ = z2 - stepZ;
        if (!(nextZ <= z) && !(nextZ > z2)) goto L13C;
    } else {
        nextZ = z2 + stepZ;
        if (!(z <= nextZ) && !(z2 > nextZ)) goto L13C;
    }
    isAtZ = 1;
    mPosition.z = z;
    goto L13D;
L13C:;
    mPosition.z = nextZ;
L13D:;
    bool isTurned = chase(&mAngle, mWallRing.getAngle(mTargetWall), 0x15555555);
    if ((isForAngry & isTimeOver) != 0) {
        if ((isAtX & isAtZ) == 0) goto L166;
    } else if (mStateTimer.mTime < mStateTimer.mDuration || mRiseTimer.mTime < mRiseTimer.mDuration || (isAtX & isAtZ) == 0) {
        goto L166;
    }
    if (isTurned) {
        mIntoWallAngle = mWallRing.getAngle(mTargetWall) + (s32)(s32)0x80000000;
        if (isForAngry == 0) {
            ((StateMachine<EnemyMedium>*)field<s32>(wallOffset, 0xC))->change(6);
            return;
        }
        ((StateMachine<EnemyMedium>*)field<s32>(wallOffset, 0xC))->change(0x1B);
        return;
    }
L166:;
    applyGravity(&mVelocity.y, true, getGravity());
    u32 time3 = mRiseTimer.mTime;
    if (time3 < mRiseTimer.mDuration) mRiseTimer.mTime = (s32)time3 + 1;
}

void EnemyMedium::executeWallIn()
{
    u32 duration = mStateTimer.mDuration;
    u32 time = mStateTimer.mTime;
    if ((s32)time == (s32)((u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)duration)) >> 32) >> 1)) {
        mIsInWall = true;
    } else if (duration <= time) {
        if (mLife > 0) {
            if ((u8)(u16)mArgs[1] == 0) {
                mStateMachine.change(7);
                return;
            }
            mStateMachine.change(8);
            return;
        }
        mStateMachine.change(0x16);
    }
}

EnemyMedium* EnemyMedium::getClone(s32 index)
{
    for (;;) {
        if ((u8)(u16)mArgs[1] != 0) {
            if ((u32)index < 2) break;
            index = 0;
            continue;
        }
        return NULL;
    }
    s32 placementId = mClonePlacementIds[index];
    if (placementId < 0) return NULL;
    ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(placementId, 0);
    EnemyMedium* clone = sead::DynamicCast<EnemyMedium>(actorBase);
    return clone;
}

bool EnemyMedium::isMagicActive()
{
    s32 filter[1];
    EventMgr* sEventMgr2 = sEventMgr;
    if ((!sEventMgr2 || !sEventMgr2->mCurrent) && mFireTimer.mDuration <= mFireTimer.mTime) {
        field<s32>(filter, 0x0) = (s32)data_00697E28;
        if (sActorMgr->mTable.countIf(filter) == 0 && mSummonTimer.mTime >= mSummonTimer.mDuration) {
            field<s32>(filter, 0x0) = (s32)data_00697E40;
            if (sActorMgr->mTable.countIf(filter) == 0) {
                if ((u8)(u16)mArgs[1] == 0) {
                    if (mThunderTimer.mTime < mThunderTimer.mDuration) return true;
                } else {
                    EnemyMedium* main = getMain();
                    if (main && main->mThunderTimer.mDuration > main->mThunderTimer.mTime) return true;
                    for (s32 i = 0; (u32)i < 2; i++) {
                        EnemyMedium* clone = getClone(i);
                        if (clone && clone->mThunderTimer.mDuration > clone->mThunderTimer.mTime) return true;
                    }
                }
                return false;
            }
        }
    }
    return true;
}

void EnemyMedium::postCalc(s32 result)
{
    sead::Vector3f direction;
    sead::Vector3f offset;
    sead::Vector3f focus;
    s32 v;
    f32 x;
    F3 q1;
    if (mLife > 0 && (u8)mStateMachine.mState != 0 && !Actor::isPlayerScaled()) {
        CameraMgr* sCameraMgr2 = sCameraMgr;
        if (sCameraMgr2 && !sEventMgr->mCurrent) {
            MainCamera* camera = sCameraMgr2->mCamera;
            if (camera && (u8)(u16)mArgs[1] == 0) {
                offset.setSub(mWallPosition, mWallRing.mCenter);
                direction = offset;
                q1 = mWallRing.castRay(&mWallRing.mCenter, angleOf(direction), NULL);
                f32 x8 = q1.v[0];
                f32 x10 = q1.v[2];
                f32 y = mStartPosition.y;
                focus.x = x8;
                focus.y = y;
                focus.z = x10;
                camera->addFocusInDistance(&focus, 1, 5.0f);
            }
        }
    }
    EnemyBase::postCalc(result);
}

// Whether the main one has been angry already; its attacks are stronger then.
bool EnemyMedium::isMainAngry()
{
    bool isAngry;
    EnemyMedium* main = getMain();
    if (!main || main->getLifeRate() <= 0.6f) {
        EnemyMedium* main7 = getMain();
        if (main7) {
            isAngry = main7->mIsAngry;
            return isAngry;
        }
    }
    isAngry = false;
    return isAngry;
}

void EnemyMedium::enterWallWait()
{
    changeAnim(1, -1, 0);
    EnemyMediumStick* stick = mStick;
    if (stick) stick->changeAnim(1, -1);
    mIsInWall = mLife <= 0 ? 0 : 1;
    disableContact();
    mEnemyFlags &= ~7;
    mStateTimer.mDuration = 2;
    mStateTimer.mRate = 0.5f;
    mStateTimer.mTime = 0;
    mVanishedClone = -1;
}

void EnemyMedium::executePrepareAngry()
{
    mAngryEvent.setActorsActive(cActorId_EnemyMedium);
    mStateMachine.change(0x1A);
    mAngryEvent.update();
}

void EnemyMedium::executeSoldierMagic()
{
    bool v3;
    s32 v = (u8)(u16)mArgs[1];
    s32 v2 = (u32)v < 4 && (u32)v >= 2 ? v - 2 : -1;
    s16 args = mArgs[1];
    if ((v2 >> 0x1F) + 1 != 0) {
        if ((u8)args != 0) goto L2C;
    } else if ((u8)args == 0) {
        if ((u8)args != 0) goto L2C;
    } else {
        if (mVanishedClone >= 0) {
            EnemyMedium* main = getMain();
            if (main && (u8)main->mStateMachine.mState != 0x16) main->mStateMachine.change(4);
            changeCloneStates(cEnemyMediumState_ChantToWall);
            mVanishedClone = -1;
            return;
        }
        if ((u8)args != 0) goto L2C;
    }
    v3 = tryEscape();
    if (v3) return;
L2C:;
    if (mStateTimer.mTime >= mStateTimer.mDuration) mStateMachine.change(5);
}

void EnemyMedium::executeThunderMagic()
{
    s16 args = mArgs[1];
    s32 cloneIndex = (u8)args < 4 && (u8)args >= 2 ? (u8)args - 2 : -1;
    if ((cloneIndex >> 0x1F) + 1 != 0 || (u8)args == 0 || mVanishedClone < 0) {
        if ((mThunderTimer.mDuration > mThunderTimer.mTime || (u8)args != 0 || !tryEscape()) && mStateTimer.mTime >= mStateTimer.mDuration) mStateMachine.change(3);
    } else {
        EnemyMedium* main = getMain();
        if (main && (u8)main->mStateMachine.mState != 0x16) main->mStateMachine.change(4);
        changeCloneStates(cEnemyMediumState_ChantToWall);
        mVanishedClone = -1;
    }
}

void EnemyMedium::onEventCalc(Event* event)
{
    s32 stageLocation[3];
    if (mRequestsEndDemo) {
        ((StageLocation*)stageLocation)->mCourse = cCourse_Demo;
        ((StageLocation*)stageLocation)->mEntrance = 0;
        ((StageLocation*)stageLocation)->mStage = 2;
        ((StageLocation*)stageLocation)->mHasEntrance = true;
        if (sStageMgr->requestChange(((StageLocation*)stageLocation), cFaderKind_SimpleBlack, false)) mRequestsEndDemo = false;
    }
}

void EnemyMedium::updateInWall()
{
    sead::Vector3f vector11;
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f traceMatrix2;
    sead::Vector3f vector3;
    sead::Vector3f direction;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    WallTraceArg traceMatrix;
    f32 y;
    f32 z;
    f32 m;
    f32 x48;
    ActorModel* wallModel3;
    ActorModel* frontModel;
    f32 movedX;
    f32 movedZ;
    f32 wallHeight = 2.0f;
    if (!mIsInWall) {
        mIsOnWall = false;
        y = mStartPosition.y;
        f32 x2 = mPosition.x;
        if ((u8)(u16)mArgs[1] != 0) wallHeight = 1.5f;
        z = mPosition.z;
        mWallTarget.x = x2;
        mWallTarget.y = wallHeight + y;
        mWallTarget.z = z;
        mPrevWallTarget.x = x2;
        mPrevWallTarget.y = wallHeight + y;
        mPrevWallTarget.z = z;
        mWallPosition.x = x2;
        mWallPosition.y = wallHeight + y;
        mWallPosition.z = z;
        ActorModel* wallModel = mWallModel;
        if (wallModel) {
            wallModel->mFlags |= 1;
            mWallModel->setVisible(false);
        }
        mIsFlatVisible = false;
        mWallTracer->clearActor();
        return;
    }
    if (mFlatTexture) {
        s32 floatPhase = mFloatPhase + 0x38E38E0;
        mFloatPhase = floatPhase;
        f32* p = &sSinCosTable[((u32)floatPhase >> 0x18) * 4];
        f32 p2 = p[1];
        f32 p3 = *p;
        sead::Vector3f* textureOffset = &mFlatTexture->mCenter;
        textureOffset->x = 0.0f;
        textureOffset->y = (p3 + p2 * ((f32)(u32)(floatPhase & 0xFFFFFF) * 5.9604645e-8f)) * 0.1f + 0.75f;
        textureOffset->z = 0.0f;
        ModelTexture* flatTexture = mFlatTexture;
        if (flatTexture->mScale != 1.15f) flatTexture->mFlags |= 8;
        flatTexture->mScale = 1.15f;
        mFlatTexture->unk168 = 0x7FFFFF80;
    }
    bool isOnWall = mIsOnWall;
    f32 speed = !isOnWall ? 0.0f : mWallSpeed * mWallSpeedRate;
    f32 traceSpeed = speed;
    if (speed != 0.0f) traceSpeed = mWallSpeedRate * (traceSpeed > 0.0f ? 0.175f : -0.175f);
    f32 x5 = 1.0f;
    mWallSpeedRate = x5;
    field<f32>(&traceMatrix, 0x48) = 0.0f;
    traceMatrix.mRightTexture = x5;
    traceMatrix.mLeftTexture = x5;
    traceMatrix.mRangeRate = x5;
    traceMatrix.unk64 = 0;
    traceMatrix.mModel = NULL;
    traceMatrix.mSteepness = x5;
    f32 x6 = traceSpeed;
    if (!(traceSpeed > 0.0f)) x6 = -x6;
    traceMatrix.mIgnoredActorNum = 0;
    traceMatrix.mIgnoredActorMax = 4;
    traceMatrix.mIgnoresObstacles = false;
    traceMatrix.mKeepsMesh = false;
    traceMatrix.mIsOnWall = false;
    traceMatrix.mAreaWalls = NULL;
    traceMatrix.mIsCacheUsed = false;
    traceMatrix.mApproach = NULL;
    traceMatrix.mActorId = NULL;
    traceMatrix.mPolygonIndex = NULL;
    traceMatrix.mIgnoredActors = &traceMatrix.mIgnoredActorBuffer[0];
    traceMatrix.mMove.x = traceSpeed;
    traceMatrix.mMove.y = 0.0f;
    s32 isFacingFront = x6 < 0.005f ? 1 : 0;
    traceMatrix.mOffset = sead::Vector3f::zero;
    if ((u8)(u16)mArgs[1] == 0) {
        traceMatrix.mHeight = 3.6f;
        traceMatrix.mRightWidth = 1.8f;
    } else {
        traceMatrix.mRightWidth = wallHeight;
        traceMatrix.mHeight = 4.0f;
    }
    traceMatrix.mLeftWidth = traceMatrix.mRightWidth;
    traceMatrix.mExitRadius = wallHeight;
    traceMatrix.mReach = 1.4f;
    if (mParentPlacementActorId != 0) {
        traceMatrix.mIgnoredActorNum = 1;
        traceMatrix.mIgnoredActorBuffer[0] = mParentPlacementActorId;
    }
    if (!isOnWall) {
        f32 y2 = mStartPosition.y;
        f32 x7 = (u8)(u16)mArgs[1] != 0 ? 1.5f : wallHeight;
        f32 z2 = mPosition.z;
        traceMatrix.mPosition.x = mPosition.x;
        traceMatrix.mPosition.y = x7 + y2;
        traceMatrix.mPosition.z = z2;
        ActorModel* model = mModel;
        m = model->mMatrix.m[1][0];
        f32 m2 = model->mMatrix.m[2][0];
        traceMatrix.mAxes.m[0][0] = model->mMatrix.m[0][0];
        traceMatrix.mAxes.m[0][1] = m;
        traceMatrix.mAxes.m[0][2] = m2;
        f32 m3 = model->mMatrix.m[1][1];
        f32 m4 = model->mMatrix.m[2][1];
        traceMatrix.mAxes.m[1][0] = model->mMatrix.m[0][1];
        traceMatrix.mAxes.m[1][1] = m3;
        traceMatrix.mAxes.m[1][2] = m4;
        f32 m5 = model->mMatrix.m[0][2];
        f32 m6 = model->mMatrix.m[2][2];
        traceMatrix.mAxes.m[2][1] = model->mMatrix.m[1][2];
        traceMatrix.mAxes.m[2][0] = m5;
        traceMatrix.mAxes.m[2][2] = m6;
    } else {
        traceMatrix.mModel = mWallModel;
        sead::Matrix33f* matrix33f = &mWallTracer->mAxes;
        traceMatrix.mAxes.m[0][0] = matrix33f->m[0][0];
        traceMatrix.mAxes.m[0][1] = matrix33f->m[0][1];
        traceMatrix.mAxes.m[0][2] = matrix33f->m[0][2];
        traceMatrix.mAxes.m[1][0] = matrix33f->m[1][0];
        traceMatrix.mAxes.m[1][1] = matrix33f->m[1][1];
        traceMatrix.mAxes.m[1][2] = matrix33f->m[1][2];
        traceMatrix.mAxes.m[2][0] = matrix33f->m[2][0];
        traceMatrix.mAxes.m[2][1] = matrix33f->m[2][1];
        traceMatrix.mAxes.m[2][2] = matrix33f->m[2][2];
        traceMatrix.mActorId = &mWallTracer->mActorId;
        traceMatrix.mPolygonIndex = &mWallTracer->mPolygonIndex;
        sead::Vector3f* vector3f2 = &mWallTracer->mPosition;
        traceMatrix.mPosition.x = vector3f2->x;
        traceMatrix.mPosition.y = vector3f2->y;
        traceMatrix.mPosition.z = vector3f2->z;
        ActorModel* sideModel = mSideModel;
        sideModel->mFlags |= 0x40000000;
        sideModel->mMatrix.m[0][0] = traceMatrix.mAxes.m[0][0];
        sideModel->mMatrix.m[0][1] = traceMatrix.mAxes.m[1][0];
        sideModel->mMatrix.m[0][2] = traceMatrix.mAxes.m[2][0];
        sideModel->mMatrix.m[0][3] = mWallPosition.x;
        sideModel->mMatrix.m[1][0] = traceMatrix.mAxes.m[0][1];
        sideModel->mMatrix.m[1][1] = traceMatrix.mAxes.m[1][1];
        sideModel->mMatrix.m[1][2] = traceMatrix.mAxes.m[2][1];
        sideModel->mMatrix.m[1][3] = mWallPosition.y;
        sideModel->mMatrix.m[2][0] = traceMatrix.mAxes.m[0][2];
        sideModel->mMatrix.m[2][1] = traceMatrix.mAxes.m[1][2];
        sideModel->mMatrix.m[2][2] = traceMatrix.mAxes.m[2][2];
        sideModel->mMatrix.m[2][3] = mWallPosition.z;
        Animator* sideAnimator = mSideAnimator;
        if (sideAnimator) {
            sideAnimator->update();
            mSideAnimator->apply(mSideModel, 0);
        }
        Animator* sideLineAnimator = mSideLineAnimator;
        if (sideLineAnimator) {
            sideLineAnimator->update();
            mSideLineAnimator->apply(mSideModel, 0);
        }
        mSideModel->updateMatrix();
        Animator* frontAnimator = mFrontAnimator;
        if (frontAnimator) {
            frontAnimator->update();
            mFrontAnimator->apply(mFrontModel, 0);
        }
        Animator* frontLineAnimator = mFrontLineAnimator;
        if (frontLineAnimator) {
            frontLineAnimator->update();
            mFrontLineAnimator->apply(mFrontModel, 0);
        }
        mFrontModel->updateMatrix();
    }
    ActorModel* wallModel2 = mWallModel;
    if (wallModel2) {
        if (isFacingFront == 0) {
            wallModel2->setTextureScaleU(traceSpeed < 0.0f ? x5 : -1.0f);
            wallModel3 = mWallModel;
            if (traceSpeed < 0.0f) x5 = 0.0f;
            x48 = x5;
        } else {
            wallModel2->setTextureScaleU(x5);
            x48 = 0.0f;
            wallModel3 = mWallModel;
        }
        wallModel3->setTextureOffsetU(x48);
        ActorModel* wallModel4 = mWallModel;
        u32 flags = wallModel4->mFlags;
        wallModel4->mFlags = (mIsFlatVisible ^ 1) != 0 ? (s32)(flags | 1) : (s32)(flags & ~1);
        mWallModel->setVisible(mIsFlatVisible);
    }
    if (isFacingFront == 0) {
        if (mSideModel) {
            s32 anim = mSideAnimator->mTracks->mAnim;
            if (!(traceSpeed > 0.0f)) {
                if (anim != 0) {
                    AnimRequest animRequest(0, 0, false);
                    mSideAnimator->play(&animRequest);
                }
            } else if (anim != 1) {
                AnimRequest animRequest2(1, 0, false);
                mSideAnimator->play(&animRequest2);
            }
            mSideModel->setVisible(true);
        }
        frontModel = mFrontModel;
        if (!frontModel) goto L1B3;
    } else {
        ActorModel* frontModel2 = mFrontModel;
        if (frontModel2) frontModel2->setVisible(true);
        frontModel = mSideModel;
        if (!frontModel) goto L1B3;
    }
    frontModel->setVisible(false);
L1B3:;
    ModelTexture* flatTexture2 = mFlatTexture;
    if (flatTexture2) {
        flatTexture2->clearModels();
        if (isFacingFront == 0) {
            mFlatTexture->addModel(mSideModel, false);
        } else {
            mFlatTexture->addModel(mFrontModel, false);
        }
        mFlatTexture->requestDraw();
    }
    s8 state = mStateMachine.mState;
    if ((state != 7 && state != 8 && state != 9) || (s32)mStateMachine.mTimer < 2) {
        mWallTracer->trace(&traceMatrix);
        WallTracer* wallTracer = mWallTracer;
        s32 i = 0;
        WallTracerWork* sWallTracerWork2 = sWallTracerWork;
        if (sWallTracerWork2->mPolygons.mPtrNum > 0) {
            do {
                WallPolygon* p4 = sWallTracerWork2->mPolygons.unsafeAt(i);
                i++;
                p4->mOwnerId = (s32)sWallTracerWork2->mFreePolygons;
                sWallTracerWork2->mFreePolygons = p4;
            } while (sWallTracerWork2->mPolygons.mPtrNum > i);
        }
        sWallTracerWork2->mPolygons.mPtrNum = 0;
        s32 j = 0;
        if (sWallTracerWork2->mBodyPolygons.mPtrNum > 0) {
            do {
                WallPolygon* p5 = sWallTracerWork2->mBodyPolygons.unsafeAt(j);
                j++;
                p5->mOwnerId = (s32)sWallTracerWork2->mFreeBodyPolygons;
                sWallTracerWork2->mFreeBodyPolygons = p5;
            } while (sWallTracerWork2->mBodyPolygons.mPtrNum > j);
        }
        sWallTracerWork2->mBodyPolygons.mPtrNum = 0;
        sWallTracerWork2->mClipTriangleNum = 0;
        ((sead::ListImpl*)&wallTracer->mSidePolygons)->clear();
        ((sead::ListImpl*)&wallTracer->mUpPolygons)->clear();
        u8 result = mWallTracer->mResult;
        if (result == 1 || (mIsFlatVisible == 1 && result == 2)) {
            mIsFlatVisible = true;
            f32 oldX = mWallPosition.x;
            f32 oldZ = mWallPosition.z;
            s32 args = (u16)mArgs[1];
            f32 y3 = mStartPosition.y;
            mIsOnWall = true;
            WallTracer* wallTracer2 = mWallTracer;
            if ((u8)args != 0) wallHeight = 1.5f;
            mWallPosition.x = wallTracer2->mPosition.x;
            f32 wallY = wallHeight + y3;
            mWallPosition.y = wallTracer2->mPosition.y;
            mWallPosition.z = wallTracer2->mPosition.z;
            mPrevWallTarget = mWallTarget;
            WallTracer* wallTracer3 = mWallTracer;
            vector3.setMul(*(sead::Vector3f*)wallTracer3->mAxes.m[2], 0.1f);
            f32 y4 = vector3.y;
            f32 z4 = vector3.z;
            traceMatrix2.x = vector3.x;
            traceMatrix2.y = y4;
            traceMatrix2.z = z4;
            vector6.setAdd(wallTracer3->mPosition, traceMatrix2);
            f32 z5 = vector6.z;
            mWallTarget.x = vector6.x;
            mWallTarget.z = z5;
            if (isOnWall) {
                mWallTarget.y = wallY;
                if (speed == 0.0f) goto L2AA;
            } else {
                mWallTarget.y = wallY;
                if (!isOnWall) goto L2AA;
            }
            movedX = oldX - mWallPosition.x;
            movedZ = oldZ - mWallPosition.z;
            if (__builtin_sqrtf(movedX * movedX + movedZ * movedZ) < 0.01f) {
                mWallSpeedRate = 0.5f;
                goto L2AC;
            }
        L2AA:;
            mWallStuckFrames = 0;
        L2AC:;
            bool isPlayerInWall = Actor::isPlayerScaled();
            if (isPlayerInWall) {
                sead::Vector3f* playerPosition = Actor::getPlayerPosition();
                f32 playerDiffX = mWallPosition.x - playerPosition->x;
                f32 playerDiffZ = mWallPosition.z - playerPosition->z;
                if (__builtin_sqrtf(playerDiffX * playerDiffX + playerDiffZ * playerDiffZ) < 1.0f) {
                    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
                    if (sPlayerMgr2) sPlayerMgr2->requestWallOut(true);
                }
            }
        } else {
            if (!isOnWall) {
                s16 args2 = mArgs[1];
                mIsOnWall = false;
                if ((u8)args2 != 0) wallHeight = 1.5f;
                f32 y5 = mStartPosition.y;
                f32 x78 = mPosition.x;
                f32 z6 = mPosition.z;
                mWallTarget.x = x78;
                mWallTarget.y = wallHeight + y5;
                mWallTarget.z = z6;
                mPrevWallTarget.x = x78;
                mPrevWallTarget.y = wallHeight + y5;
                mPrevWallTarget.z = z6;
                mWallPosition.x = x78;
                mWallPosition.y = wallHeight + y5;
                mWallPosition.z = z6;
                mWallStuckFrames = 0;
                return;
            }
            s32 wall = mWallRing.findNearest(&mWallPosition, NULL);
            sead::Vector3f* normal = mWallRing.getNormal(wall);
            f32 x83 = normal->x;
            f32 y6 = normal->y;
            vector5.z = normal->z;
            vector5.x = x83;
            vector5.y = y6;
            f32 pushDistance = getRandom()->getF32() * 0.1f + 0.1f;
            sead::Vector3f* vector3f3 = mWallRing.getWallCenter(wall);
            vector.setMul(vector5, pushDistance);
            f32 y7 = vector.y;
            f32 z7 = vector.z;
            vector8.x = vector.x;
            vector8.y = y7;
            vector8.z = z7;
            vector4.setAdd(*vector3f3, vector8);
            f32 y8 = vector4.y;
            f32 z8 = vector4.z;
            vector2.x = vector4.x;
            vector2.y = y8;
            vector2.z = z8;
            vector9.setSub(vector2, mWallPosition);
            f32 z9 = vector9.z;
            direction.x = vector9.x;
            direction.z = z9;
            direction.y = 0.0f;
            direction.normalize();
            vector10.setMul(direction, pushDistance);
            vector7 = vector10;
            vector11.setAdd(mPrevWallTarget, vector7);
            f32 x107 = vector11.x;
            f32 y9 = vector11.y;
            f32 z10 = vector11.z;
            vector8.x = x107;
            mPrevWallTarget.x = x107;
            mPrevWallTarget.y = y9;
            mPrevWallTarget.z = z10;
            mWallTarget = mPrevWallTarget;
            mWallPosition = mWallTarget;
            mWallStuckFrames++;
        }
    }
}

void EnemyMedium::createFlat()
{
    s32 b144[21];
    s32* b140 = &b144[1];
    s32 bf8[23];
    s32 modelCreateArg[15];
    f32 x;
    sead::Heap* prevHeap;
    sead::Heap* heap6;
    f32 z;
    mFlatHeap.create(false);
    sead::Heap* heap = mFlatHeap.mHeap;
    if (!heap) {
        prevHeap = (sead::Heap*)1;
    } else {
        prevHeap = sHeapMgr->setCurrentHeap(heap);
    }
    ModelTexture* p = new ModelTexture();
    mFlatTexture = p;
    (p)->create(sFlatTextureWidth, sFlatTextureHeight, 1, true, NULL, 0);
    sead::Vector3f* textureOffset = &mFlatTexture->mCenter;
    textureOffset->x = 0.0f;
    textureOffset->y = 0.75f;
    textureOffset->z = 0.0f;
    ModelTexture* flatTexture = mFlatTexture;
    if (flatTexture->mScale != 1.15f) flatTexture->mFlags |= 8;
    flatTexture->mScale = 1.15f;
    mFlatTexture->unk168 = 0x7FFFFF80;
    ModelResource* modelResource = sModelResourceMgr->find("Actor/FlatMedium.bch", -1);
    ModelResource* sideData = (ModelResource*)modelResource->findModelIndex("FlatMediumSide");
    s32 v9 = modelResource->mModels.mPtrNum;
    ModelResource* modelResource2 = sideData;
    if ((u32)v9 > (u32)(s32)modelResource2) sideData = modelResource->mModels.unsafeAt((s32)sideData);
    field<s32>(b144, 0x0) = (s32)data_006F5988;
    if ((u32)v9 <= (u32)(s32)modelResource2) sideData = NULL;
    field<s32>(b140, 0x0) = (s32)data_006C57E0;
    new ((void*)((s32)b140 + 4)) sead::SafeString((const char*)data_006C57E0);
    field<s32>(b140, 0xC) = (s32)sideData;
    field<s32>(b140, 0x10) = 0;
    field<u8>(b140, 0x34) = 1;
    field<s32>(b140, 0x2C) = 0;
    field<s32>(b140, 0x28) = 0;
    field<u8>(b140, 0x18) = 1;
    field<s32>(b140, 0x30) = 0;
    field<s32>(b140, 0x20) = 0;
    field<s32>(b140, 0x14) = 1;
    field<u8>(b140, 0x19) = 1;
    field<s32>(b140, 0x1C) = 0;
    field<s32>(b140, 0x24) = 0;
    field<u8>(b140, 0x35) = 0xC4;
    ActorModel* actorModel = createActorModel((ModelCreateArg*)b144);
    mSideModel = actorModel;
    actorModel->mFlags |= 1;
    s32 slot3Index = sLightMgr->getSlot3Index();
    mSideModel->setLightSet((u16)slot3Index, false, false);
    void* p3 = operator new(0xA8);
    void* p4 = p3;
    if (p4) {
        new (p4) Animator(2, "\203\201\203\146\203\102\203\105\203\200\203\124\203\103\203\150\227\240\225\140\211\346\203\130\203\120\203\213\203\136\203\213" /* メディウムサイド裏描画スケルタル */, 1);
        p3 = p4;
    }
    mSideAnimator = (Animator*)p3;
    for (s32 i = 0; i < 2; i++) {
        mSideAnimator->loadResource_00169688(i, sEnemyMediumFlatAnimNames[i], modelResource);
        mSideAnimator->bind(i, mSideModel);
    }
    mSideAnimator->createBuffers(-1, -1, NULL);
    AnimRequest animRequest(0, 0, false);
    mSideAnimator->play(&animRequest);
    mSideLineAnimator = new Animator(1, "\203\201\203\146\203\102\203\105\203\200\203\124\203\103\203\150\227\240\225\140\211\346\203\175\203\145\203\212\203\101\203\213" /* メディウムサイド裏描画マテリアル */, 1);
    mSideLineAnimator->loadResource(0, "FlatMediumSide_linevibrate", modelResource);
    mSideLineAnimator->bind(0, mSideModel);
    mSideLineAnimator->createBuffers(-1, -1, NULL);
    new (bf8) AnimRequest(0, 0, false);
    mSideLineAnimator->play((AnimRequest*)bf8);
    ModelResource* frontData = (ModelResource*)modelResource->findModelIndex("FlatMediumFront");
    s32 v30 = modelResource->mModels.mPtrNum;
    ModelResource* modelResource3 = frontData;
    if ((u32)v30 > (u32)(s32)modelResource3) frontData = modelResource->mModels.unsafeAt((s32)frontData);
    field<s32>(b144, 0x0) = (s32)data_006F5988;
    if ((u32)v30 <= (u32)(s32)modelResource3) frontData = NULL;
    field<s32>(b140, 0x0) = (s32)data_006C57E0;
    new ((void*)((s32)b140 + 4)) sead::SafeString((const char*)data_006C57E0);
    field<s32>(b140, 0xC) = (s32)frontData;
    field<s32>(b140, 0x10) = 0;
    field<u8>(b140, 0x34) = 1;
    field<s32>(b140, 0x2C) = 0;
    field<s32>(b140, 0x20) = 0;
    field<s32>(b140, 0x30) = 0;
    field<s32>(b140, 0x28) = 0;
    field<u8>(b140, 0x35) = 0xC4;
    field<u8>(b140, 0x18) = 1;
    field<s32>(b140, 0x1C) = 0;
    field<s32>(b140, 0x24) = 0;
    field<s32>(b140, 0x14) = 1;
    field<u8>(b140, 0x19) = 1;
    ActorModel* actorModel2 = createActorModel((ModelCreateArg*)b144);
    mFrontModel = actorModel2;
    actorModel2->mFlags |= 1;
    s32 slot3Index2 = sLightMgr->getSlot3Index();
    mFrontModel->setLightSet((u16)slot3Index2, false, false);
    void* p7 = operator new(0xA8);
    void* p8 = p7;
    if (p8) {
        new (p8) Animator(1, "\203\201\203\146\203\102\203\105\203\200\203\164\203\215\203\223\203\147\227\240\225\140\211\346\203\130\203\120\203\213\203\136\203\213" /* メディウムフロント裏描画スケルタル */, 1);
        p7 = p8;
    }
    mFrontAnimator = (Animator*)p7;
    mFrontAnimator->loadResource_00169688(0, "FlatMediumFront_wait", modelResource);
    mFrontAnimator->bind(0, mFrontModel);
    mFrontAnimator->createBuffers(-1, -1, NULL);
    new (bf8) AnimRequest(0, 0, false);
    mFrontAnimator->play((AnimRequest*)bf8);
    void* p9 = operator new(0xA8);
    void* p10 = p9;
    if (p10) {
        new (p10) Animator(1, "\203\201\203\146\203\102\203\105\203\200\203\164\203\215\203\223\203\147\227\240\225\140\211\346\203\175\203\145\203\212\203\101\203\213" /* メディウムフロント裏描画マテリアル */, 1);
        p9 = p10;
    }
    mFrontLineAnimator = (Animator*)p9;
    mFrontLineAnimator->loadResource(0, "FlatMediumFront_linevibrate", modelResource);
    mFrontLineAnimator->bind(0, mFrontModel);
    mFrontLineAnimator->createBuffers(-1, -1, NULL);
    new (bf8) AnimRequest(0, 0, false);
    mFrontLineAnimator->play((AnimRequest*)bf8);
    new (b140) sead::SafeString((const char*)data_006C57E0);
    field<s32>(b140, 0x8) = 0;
    field<s32>(b140, 0xC) = 0;
    field<s32>(b140, 0x10) = 32;
    field<s32>(b140, 0x14) = 0;
    field<s32>(b140, 0x1C) = 0;
    field<s32>(b140, 0x30) = (s32)"World";
    field<s32>(b140, 0x20) = 0;
    field<u8>(b140, 0x34) = 7;
    field<s32>(b140, 0x18) = 0;
    field<s32>(b140, 0x24) = 0;
    field<s32>(b140, 0x28) = 0;
    field<s32>(b140, 0x2C) = (s32)data_006F5988;
    field<u8>(b140, 0x36) = 0;
    field<u8>(b140, 0x38) = 0;
    field<s32>(b140, 0x3C) = (s32)data_006F5988;
    field<s32>(b140, 0x40) = (s32)"Actor/FrescoBase.bch";
    field<s32>(b140, 0x44) = 0;
    field<s32>(b140, 0x48) = 0;
    field<u8>(b140, 0x37) = 1;
    field<u8>(b140, 0x4C) = 0;
    field<u8>(b140, 0x35) = 2;
    ModelResource* p11 = sModelResourceMgr->load((ModelLoadArg*)b140);
    s32 v51 = p11->mModels.mPtrNum;
    if (v51 != 0) p11 = *p11->mModels.ptrs();
    new (((ModelCreateArg*)modelCreateArg)) sead::SafeString((const char*)data_006C57E0);
    field<s32>(((ModelCreateArg*)modelCreateArg), 0x8) = (s32)data_006F5988;
    if (v51 == 0) p11 = NULL;
    ((ModelCreateArg*)modelCreateArg)->mName.mStringTop = (const char*)data_006C57E0;
    ((ModelCreateArg*)modelCreateArg)->mModelData = (ModelData*)p11;
    ((ModelCreateArg*)modelCreateArg)->mSource = NULL;
    ((ModelCreateArg*)modelCreateArg)->mSharesMaterials = true;
    ((ModelCreateArg*)modelCreateArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelCreateArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk2C = 0;
    ((ModelCreateArg*)modelCreateArg)->unk39 = 0xC4;
    ((ModelCreateArg*)modelCreateArg)->mModelKind = 2;
    ((ModelCreateArg*)modelCreateArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk28 = 0;
    ((ModelCreateArg*)modelCreateArg)->mFlags = 1;
    ((ModelCreateArg*)modelCreateArg)->unk1D = 1;
    ActorModel* actorModel3 = createActorModel(((ModelCreateArg*)modelCreateArg));
    ActorModel* actorModel4 = sead::IsDerivedFrom<DynamicMeshModel>(actorModel3) ? actorModel3 : NULL;
    mWallModel = actorModel4;
    field<s32>(field<s32>(actorModel4, 0x1E8), 0x0) = (u32)nngxGetPhysicalAddr((void*)mFlatTexture->mRenderBuffer.mColorAddress) >> 3;
    field<s32>(field<s32>(mWallModel, 0x1EC), 0x0) = (u16)sFlatTextureHeight | sFlatTextureWidth << 16;
    s32 slot3Index3 = sLightMgr->getSlot3Index();
    mWallModel->setLightSet((u16)slot3Index3, false, false);
    mWallModel->setMeshLayer(0);
    ActorModel* wallModel = mWallModel;
    wallModel->setPriority(0xEF);
    ActorModel* wallModel2 = mWallModel;
    wallModel2->mFlags |= 1;
    mWallModel->setVisible(false);
    sead::Heap* heap3 = prevHeap;
    if ((u32)(s32)prevHeap != (u32)1) sHeapMgr->setCurrentHeap(heap3);
    mTracerHeap.create(false);
    sead::Heap* heap5 = mTracerHeap.mHeap;
    if (!heap5) {
        heap6 = (sead::Heap*)1;
    } else {
        heap6 = sHeapMgr->setCurrentHeap(heap5);
    }
    WallTracer* p12 = new WallTracer();
    mWallTracer = p12;
    (p12)->clearActor();
    sead::Heap* heap7 = heap6;
    if ((u32)(s32)heap6 != (u32)1) sHeapMgr->setCurrentHeap(heap7);
    mIsOnWall = false;
    z = mPosition.z;
    f32 x117 = mPosition.x;
    f32 x118 = ((u8)(u16)mArgs[1] == 0 ? 2.0f : 1.5f) + mStartPosition.y;
    mPrevWallTarget.x = x117;
    mPrevWallTarget.y = x118;
    mPrevWallTarget.z = z;
    mWallTarget.x = x117;
    mWallTarget.y = x118;
    mWallTarget.z = z;
    mWallPosition.x = x117;
    mWallPosition.y = x118;
    mWallPosition.z = z;
}

void EnemyMedium::exitAngryWait(s32 next)
{
    enableContact();
}

void EnemyMedium::enableContact()
{
    enableAttack();
    mEnemyFlags = mEnemyFlags & ~0x4000 | 0xB0;
}

void EnemyMedium::findOthers()
{
    s32 filter[3];
    if ((u8)(u16)mArgs[1] != 0) {
        for (s32 i = 0; (u32)i < 2; i++) {
            s32* p = &mClonePlacementIds[safeIndex(i, 2)];
            if (*p < 0) {
                field<s32>(filter, 0x4) = i;
                field<s32>(filter, 0x0) = (s32)data_00697E1C;
                ActorTable* actorTable = &sActorMgr->mTable;
                ActorBase** found = actorTable->findNextIf(filter, actorTable->mActors);
                ActorBase* p22 = *found;
                if (p22) {
                    ActorBase* actorBase = (ActorBase*)p22->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)EnemyMedium::getRuntimeTypeInfoStatic());
                    if (actorBase) actorBase = p22;
                    if (actorBase) mClonePlacementIds[safeIndex(i, 2)] = p22->mPlacementId;
                }
            }
        }
        if (mMainPlacementId < 0) {
            field<s32>(filter, 0x4) = -1;
            field<s32>(filter, 0x0) = (s32)data_00697E1C;
            ActorTable* actorTable2 = &sActorMgr->mTable;
            ActorBase** foundMain = actorTable2->findNextIf(filter, actorTable2->mActors);
            ActorBase* p32 = *foundMain;
            if (p32) {
                ActorBase* actorBase2 = (ActorBase*)p32->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)EnemyMedium::getRuntimeTypeInfoStatic());
                if (actorBase2) actorBase2 = p32;
                if (actorBase2) mMainPlacementId = p32->mPlacementId;
            }
        }
    }
}

void EnemyMedium::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (reaction == cRT_None) return;
    sActorMgr->mTable.forEach((void*)&removeMediumMagic, this);
    if (reaction != cRT_IceKnockBack && reaction != cRT_IceFreeze && reaction != cRT_Comeback) {
        changeAnim(0xA, -1, mIsStunned);
        EnemyMediumStick* stick = mStick;
        if (stick) stick->changeAnim(0xA, -1);
        if ((u8)(u16)mArgs[1] == 0) {
            s8 kind = damage->mKind;
            if (kind != 5 && kind != 0xD && kind != 0xE && kind != 8) {
                if (mStunPhase == cMediumStunPhase_None) {
                    mStunPhaseTimer.mDuration = 0x69;
                    mStunPhaseTimer.mRate = 0.00952381f;
                    mStunPhaseTimer.mTime = 0;
                    mStunPhase = cMediumStunPhase_Started;
                    mStunStartLife = (u16)mPrevLife;
                }
                changeAnim(0xB, -1, mIsStunned);
                EnemyMediumStick* stick2 = mStick;
                if (stick2) stick2->changeAnim(0xB, -1);
            }
        } else if (mStunPhase == cMediumStunPhase_None) {
            mStunPhaseTimer.mDuration = 0x69;
            mStunPhaseTimer.mRate = 0.00952381f;
            mStunPhaseTimer.mTime = 0;
            mStunPhase = cMediumStunPhase_Started;
            mStunStartLife = (u16)mPrevLife;
        }
    }
}

void EnemyMedium::exitWallWaitForWallMove(s32 next)
{
    enableContact();
    s32 v3 = (u8)(u16)mArgs[1];
    s32 v4 = (u32)v3 < 4 && (u32)v3 >= 2 ? v3 - 2 : -1;
    s32 enemyFlags = mEnemyFlags;
    mEnemyFlags = (v4 >> 0x1F) + 1 == 0 ? enemyFlags | 7 : enemyFlags | 5;
    mCanLeaveEntryWall = false;
}

void EnemyMedium::enterWallWaitForWallMove()
{
    enterWallWait();
}

void EnemyMedium::changeCloneStates(EnemyMediumState state)
{
    for (s32 i = 0; (u32)i < 2; i++) {
        EnemyMedium* clone = getClone(i);
        if (clone && (u8)clone->mStateMachine.mState != 0x16) clone->mStateMachine.change(state);
    }
}

bool EnemyMedium::tryEscape()
{
    s32 isEscaping;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 diffX = mPosition.x - playerPosition->x;
    f32 diffZ = mPosition.z - playerPosition->z;
    if (__builtin_sqrtf(diffX * diffX + diffZ * diffZ) >= 4.3f) {
        isEscaping = 0;
    } else {
        if ((u8)(u16)mArgs[1] == 0) {
            mStateMachine.change(4);
        } else {
            EnemyMedium* main = getMain();
            if (main && (u8)main->mStateMachine.mState != 0x16) main->mStateMachine.change(4);
            changeCloneStates(cEnemyMediumState_ChantToWall);
        }
        isEscaping = 1;
    }
    return isEscaping;
}

EnemyReactionKind EnemyMedium::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    MediumStunPhase stunPhase;
    s8 kind;
    mIsStunned = false;
    if (reaction != cRT_AttackBack) {
        s32 battleKind = (u8)(u16)mArgs[1];
        s32 cloneIndex = -1;
        if ((u32)battleKind >= 4 || (u32)battleKind < 2 || battleKind - 2 < 0) {
            if (reaction != cRT_None) {
                if (mLife <= 0) {
                    stopSE(sead::SafeString("SE_EN_DAMAGE"), 0);
                    playSE(sead::SafeString("SE_EN_BOSS_LAST_DAMAGE"), NULL);
                    sSoundMgr->stopSpecialBgm();
                    sPlayerMgr->setFightStance(false);
                    goto LB2;
                }
                if (reaction == cRT_DalianFaint) goto LC1;
            }
            stunPhase = mStunPhase;
            if (stunPhase == cMediumStunPhase_None) {
                if (mPrevLife > 0) goto LB2;
                mInvincibleTimer.mDuration = 0x16;
                mInvincibleTimer.mRate = 0.045454547f;
                mInvincibleTimer.mTime = 0;
                if (mLife > 0) return cRT_None;
            } else if (stunPhase == cMediumStunPhase_LimitReached) {
                setLife(mStunStartLife - 16);
                mInvincibleTimer.mDuration = 0x16;
                mInvincibleTimer.mRate = 0.045454547f;
                mInvincibleTimer.mTime = 0;
                if (mLife > 0) return cRT_None;
            } else {
                s16 stunStartLife = mStunStartLife;
                f32 lostLife = (f32)(mLife - stunStartLife);
                if (!(lostLife > 0.0f)) lostLife = -lostLife;
                if ((s16)toInt(lostLife) < 16) goto LB2;
                setLife(stunStartLife - 16);
                if (mLife != mPrevLife) {
                    mStunPhase = cMediumStunPhase_LimitReached;
                    goto LB2;
                }
                mInvincibleTimer.mDuration = 0x16;
                mInvincibleTimer.mRate = 0.045454547f;
                mInvincibleTimer.mTime = 0;
                if (mLife > 0) return cRT_None;
            }
            mStateMachine.change(0x14);
            return cRT_None;
        LB2:;
            kind = damage->mKind;
            if (kind != 0xA && kind != 0xB && kind != 9 && damage->mElement != 2) {
                mStatus |= 128;
                return reaction;
            }
        LC1:;
            mIsStunned = true;
            return cRT_SmallKnockBack;
        }
        setLife(getLifeMax());
        mStateMachine.change(0x16);
        mVanishPosition = mPosition;
        mVanishTimer.mDuration = 0xE;
        mVanishTimer.mRate = 0.071428575f;
        mVanishTimer.mTime = 0;
        sActorMgr->mTable.forEach((void*)&removeMediumMagic, this);
        playSE(sead::SafeString("SE_Medium_PL_ATTACK_MISS"), NULL);
        if (getMain()) {
            s32 v21 = (u8)(u16)mArgs[1];
            if ((u32)v21 < 4 && (u32)v21 >= 2) cloneIndex = v21 - 2;
            getMain()->mVanishedClone = cloneIndex;
        }
    }
    return cRT_None;
}

void EnemyMedium::calc()
{
    s32 work[191];
    f32 x;
    s32 y;
    xlink::EventELink* eventELink2;
    s32 isGuarding;
    s32 v47;
    s32 isVanishEnd;
    if (mModel->mTiltBackRate != mTargetTiltBackRate) {
        f32 tiltBackRate = mModel->mTiltBackRate;
        f32 targetTiltBackRate = mTargetTiltBackRate;
        mParts.setTiltBackRate(targetTiltBackRate - tiltBackRate > 0.050000012f ? tiltBackRate + 0.050000012f : (targetTiltBackRate - tiltBackRate < -0.050000012f ? tiltBackRate - 0.050000012f : targetTiltBackRate));
    }
    s32 battleKind = (u8)(u16)mArgs[1];
    s32 cloneIndex = (u32)battleKind < 4 && (u32)battleKind >= 2 ? battleKind - 2 : -1;
    if ((cloneIndex >> 0x1F) + 1 == 0 && getLifeRate() <= 0.2f) {
        s16 args = mArgs[1];
        if ((u8)args != 0) {
            s32 v4 = (u8)args < 4 && (u8)args >= 2 ? (u8)args - 2 : -1;
            if ((v4 >> 0x1F) + 1 != 0) goto L53;
        }
        mPulseKind = mLife <= 0 ? 0 : 2;
        for (s32 i = 0; (u32)i < 2; i++) {
            EnemyMedium* clone = getClone(i);
            if (clone) clone->mPulseKind = clone->mLife <= 0 ? 0 : 2;
        }
    }
L53:;
    setFreezeFrames(-1, 0x1E);
    s32 v7 = (u8)(u16)mArgs[1];
    s32 v8 = (u32)v7 < 4 && (u32)v7 >= 2 ? v7 - 2 : -1;
    if ((v8 >> 0x1F) + 1 == 0) {
        bool v9 = isMainAngry();
        if (!v9) {
            mEventPlayer.setVariation(0);
        } else {
            mEventPlayer.setVariation(2);
        }
    } else {
        mEventPlayer.setVariation(1);
    }
    findOthers();
    u32 duration = mGuardTimer.mDuration;
    u32 time = mGuardTimer.mTime;
    u32 v16 = time;
    if (v16 < duration) time = (s32)time + 1;
    u32 v17 = time;
    if (v16 < duration) mGuardTimer.mTime = time;
    field<s32>(work, 0x24) = (s32)&mStateMachine;
    if (duration <= v17) {
        s16 args2 = mArgs[1];
        if ((u8)args2 != 0) {
            s32 v18 = (u8)args2 < 4 && (u8)args2 >= 2 ? (u8)args2 - 2 : -1;
            if ((v18 >> 0x1F) + 1 == 0 && !mIsOnWall && mLife > 0 && (u8)mReaction->mStateMachine.mState == 0) {
                s8 state = mStateMachine.mState;
                if (state != 0x16 && state != 0x12 && state != 0x18) {
                    HitChecker* barrier = mBarrier;
                    if (barrier && barrier->check()) {
                        xlink::EventELink* eventELink = NULL;
                        HitInfo* hitInfo = mBarrier->mHitInfo;
                        y = bits(hitInfo->mPosition.y);
                        s32 z = bits(hitInfo->mPosition.z);
                        field<s32>(work, 0x14) = bits(hitInfo->mPosition.x);
                        field<s32>(work, 0x18) = y;
                        field<s32>(work, 0x1C) = z;
                        xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
                        if (!effects) {
                            eventELink2 = eventELink;
                        } else {
                            xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)work + 0x88), effects, "Barrier");
                            eventELink = (xlink::EventELink*)field<s32>(work, 0x88);
                            eventELink2 = (xlink::EventELink*)field<s32>(work, 0x8C);
                        }
                        ((sead::Vector3f*)((s32)work + 0x88))->setSub(*(sead::Vector3f*)((s32)work + 0x14), mPosition);
                        s32 v21 = field<s32>(work, 0x90);
                        field<s32>(work, 0x4) = field<s32>(work, 0x88);
                        field<s32>(work, 0xC) = v21;
                        field<f32>(work, 0x8) = 0.0f;
                        ((sead::Vector3f*)((s32)work + 4))->normalize();
                        f32 x21 = field<f32>(work, 0x4);
                        f32 x22 = field<f32>(work, 0x18);
                        f32 x23 = field<f32>(work, 0xC);
                        s32 guardAngle = (u32)(degToAngle(22.5f) + angleOf(*(sead::Vector3f*)((s32)work + 4))) >> 0x1D << 0x1D;
                        makeVector((sead::Vector3f*)((s32)work + 4), guardAngle, 1.0f);
                        field<f32>(work, 0x8) = 0.0f;
                        ((sead::Vector3f*)((s32)work + 0x8C))->setMul(*(sead::Vector3f*)((s32)work + 4), __builtin_sqrtf(x21 * x21 + x23 * x23));
                        copy<3>((void*)((s32)work + 0x28), (void*)((s32)work + 0x8C));
                        ((sead::Vector3f*)((s32)work + 0x8C))->setAdd(*(sead::Vector3f*)((s32)work + 0x28), mPosition);
                        f32 x38 = field<f32>(work, 0x94);
                        field<f32>(work, 0x14) = field<f32>(work, 0x8C);
                        field<f32>(work, 0x1C) = x38;
                        field<f32>(work, 0x18) = x22;
                        field<s32>(work, 0x84) = 0;
                        field<s32>(work, 0x7C) = 0;
                        field<s32>(work, 0x80) = guardAngle;
                        makeMatrixXYZ((sead::Matrix34f*)((s32)work + 0x48), (s32*)((s32)work + 0x7C), (sead::Vector3f*)((s32)work + 0x14));
                        if (eventELink && (u32)eventELink->mId == (u32)(s32)eventELink2) eventELink->setMatrix((sead::Matrix34f*)((s32)work + 0x48));
                        mGuardTimer.mDuration = 0xC;
                        mGuardTimer.mRate = 0.083333336f;
                        mGuardTimer.mTime = 0;
                        s8 state2 = mStateMachine.mState;
                        if (state2 != 0xD) {
                            if (state2 > 0xD) {
                                if (state2 != 0xF && state2 != 0x11) goto L11C;
                            } else if (state2 != 2 && state2 != 3) {
                                goto L11C;
                            }
                        }
                        mAngle = guardAngle;
                        ((StateMachine<EnemyMedium>*)field<s32>(work, 0x24))->change(0x18);
                    }
                }
            }
        }
    }
    if (mGuardTimer.mTime >= mGuardTimer.mDuration) {
        isGuarding = 0;
        goto L11D;
    }
L11C:;
    isGuarding = 1;
L11D:;
    s32 enemyFlags = mEnemyFlags;
    s32 wasHittable = (u32)(enemyFlags & 128) >> 7;
    if (isGuarding != 0) mEnemyFlags = enemyFlags & ~128;
    bool isUpdated = updateDamage();
    if (!isUpdated) {
        s32 enemyFlags2 = mEnemyFlags;
        mEnemyFlags = wasHittable != 0 ? enemyFlags2 | 128 : enemyFlags2 & ~128;
    } else {
        s32 enemyFlags3 = mEnemyFlags;
        mEnemyFlags = wasHittable == 0 ? enemyFlags3 & ~128 : enemyFlags3 | 128;
        s32 v36 = (u8)(u16)mArgs[1];
        s32 v37 = (u32)v36 < 4 && (u32)v36 >= 2 ? v36 - 2 : -1;
        if ((v37 >> 0x1F) + 1 == 0 && mLife <= 0 && unkF9C == 0) {
            sPlayerMgr->setEscapeDisabled(true);
            unkF9C = 1;
        }
        s8 state3 = mStateMachine.mState;
        if (state3 != 0x14 && state3 != 0x15 && checkReaction(0, NULL)) ((StateMachine<EnemyMedium>*)field<s32>(work, 0x24))->change(0x14);
        s32 v41 = field<s32>(work, 0x24);
        pcall<void>(field<s32>(v41, 0x14), (void*)(field<s32>(v41, 0x1C) + (field<s8>(v41, 0x4) << 3)));
        EventPlayer* eventPlayer = (EventPlayer*)field<s32>(v41, 0x10);
        s32 v44 = field<s32>(v41, 0x0) + 1;
        field<s32>(v41, 0x0) = v44;
        if (eventPlayer) eventPlayer->update(true, (f32)(u32)v44);
        u32 time2 = mStunPhaseTimer.mTime;
        if (time2 < mStunPhaseTimer.mDuration) mStunPhaseTimer.mTime = (s32)time2 + 1;
        if (mIsInWall) {
            v47 = 0;
        } else {
            if (mStunPhase != cMediumStunPhase_Started) goto L181;
            v47 = 2;
        }
        mStunPhase = (MediumStunPhase)v47;
    L181:;
        u32 time3 = mFireTimer.mTime;
        if (time3 < mFireTimer.mDuration) mFireTimer.mTime = (s32)time3 + 1;
        u32 time4 = mThunderTimer.mTime;
        if (time4 < mThunderTimer.mDuration) mThunderTimer.mTime = (s32)time4 + 1;
        u32 time5 = mSummonTimer.mTime;
        if (time5 < mSummonTimer.mDuration) mSummonTimer.mTime = (s32)time5 + 1;
        u32 time6 = mStateTimer.mTime;
        if (time6 < mStateTimer.mDuration) mStateTimer.mTime = (s32)time6 + 1;
        move();
        updateCollision();
        updateInWall();
        f32 y2 = mStartPosition.y;
        if (mPosition.y < y2) mPosition.y = y2;
        chaseRate(&mHeadCallback.mAngle, mTargetHeadAngle, 0xB60B60, 0x7FFFFFFF, 0.3f);
        updateModel(NULL, 1);
        HitChecker* barrier2 = mBarrier;
        if (barrier2) barrier2->setPosition(&mPosition, &sead::Vector3f::ones);
        EnemyMediumStick* stick = mStick;
        if (stick) stick->update(NULL, NULL, NULL);
        u32 time7 = mVanishTimer.mTime;
        u32 duration2 = mVanishTimer.mDuration;
        if (time7 < duration2) {
            time7 = (s32)time7 + 1;
            isVanishEnd = 0;
            mVanishTimer.mTime = time7;
        } else {
            isVanishEnd = 1;
        }
        if (isVanishEnd == 0 && duration2 <= time7) {
            field<s32>(work, 0x20) = 0;
            field<s32>(work, 0x24) = 0;
            field<s32>(work, 0x1C) = 0;
            field<s32>(work, 0x48) = 0;
            field<s32>(work, 0x4C) = 0;
            field<s32>(work, 0x2C0) = 0;
            ((ActorParam*)work)->reset();
            EnemyMedium* main = getMain();
            if (!main || main->getLifeRate() <= 0.6f) {
                field<s32>(work, 0x0) = (s32)ActorProfile::get(cActorId_EnemySoldierBlue);
            } else {
                field<s32>(work, 0x0) = (s32)ActorProfile::get(cActorId_EnemySoldierDagger);
            }
            field<u16>(work, 0x54) = -1;
            field<u16>(work, 0x50) = (u16)mRoom;
            ((sead::Vector3f*)((s32)work + 0x2F0))->setSub(mVanishPosition, *Actor::getPlayerPosition());
            s32 v67 = field<s32>(work, 0x2F8);
            field<s32>(work, 0x2D8) = field<s32>(work, 0x2F0);
            field<s32>(work, 0x2E0) = v67;
            field<f32>(work, 0x2DC) = 0.0f;
            ((sead::Vector3f*)((s32)work + 0x2D8))->normalize();
            ((sead::Vector3f*)((s32)work + 0x2F0))->setMul(*(sead::Vector3f*)((s32)work + 0x2D8), 0.4f);
            copy<3>((void*)((s32)work + 0x2CC), (void*)((s32)work + 0x2F0));
            ((sead::Vector3f*)((s32)work + 0x2F0))->setAdd(mPosition, *(sead::Vector3f*)((s32)work + 0x2CC));
            copy<3>((void*)((s32)work + 4), (void*)((s32)work + 0x2F0));
            ((sead::Vector3f*)((s32)work + 0x2F0))->setSub(*Actor::getPlayerPosition(), mVanishPosition);
            copy<3>((void*)((s32)work + 0x2E4), (void*)((s32)work + 0x2F0));
            s32 v68 = angleOf(*(sead::Vector3f*)((s32)work + 0x2E4));
            field<u16>(work, 0x2C) = 0;
            field<s32>(work, 0x20) = v68;
            field<u16>(work, 0x2A) = -1;
            field<u16>(work, 0x2E) = 1;
            field<s32>(work, 0x4C) = mId;
            sActorMgr->requestSpawn((ActorParam*)work);
        }
    }
}

void EnemyMedium::executeDie()
{
    mEnemyFlags |= 0x1000;
}

EnemyMedium* EnemyMedium::getMain()
{
    EnemyMedium* self = this;
    if ((u8)(u16)self->mArgs[1] != 0) {
        s32 mainPlacementId = self->mMainPlacementId;
        if (mainPlacementId < 0) {
            self = NULL;
        } else {
            ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(mainPlacementId, 0);
            EnemyMedium* enemyMedium = sead::DynamicCast<EnemyMedium>(actorBase);
            self = enemyMedium;
        }
    }
    return self;
}

void EnemyMedium::executeHide()
{

}

void EnemyMedium::executeWait()
{
    LineXZ line;
    sead::Vector3f lineEnd;
    sead::Vector3f wallNormal;
    sead::Vector3f front;
    Event* current;
    s32 nextState;
    u32 choice;
    s32 wallState;
    StateMachine<EnemyMedium>* stateMachine;
    f32 x;
    f32 x18;
    f32 x19;
    f32 x20;
    sead::Vector3f* normal;
    f32 x13;
    f32 y;
    F3 q1;
    s32 isPlayerInFront = 1;
    EventMgr* sEventMgr2 = sEventMgr;
    if (sEventMgr2) {
        current = sEventMgr2->mCurrent;
        if (current) return;
    }
    s16 args = mArgs[1];
    if ((u8)args < 4 && (u8)args >= 2) {
        current = (Event*)((u8)args - 2);
        if ((s32)current >= 0) return;
    }
    if (mVanishedClone < 0) {
        if ((u8)args == 0) {
            if ((u8)(u16)mArgs[1] != 0) goto L4E;
        } else if ((u8)mStateMachine.mState == 2) {
            if ((u8)(u16)mArgs[1] != 0) goto L4E;
        } else {
            if (areClonesInState(cEnemyMediumState_Hide)) {
                EnemyMedium* main6 = getMain();
                if (!main6) goto L41;
                wallState = 4;
                if ((u8)main6->mStateMachine.mState == 0x16) goto L41;
                stateMachine = &main6->mStateMachine;
                goto L40;
            }
            if ((u8)(u16)mArgs[1] != 0) goto L4E;
        }
        current = (Event*)tryEscape();
        if (current) return;
    L4E:;
        normal = mWallRing.getNormal(mWallRing.findNearest(&mPosition, NULL));
        x13 = normal->x;
        y = normal->y;
        wallNormal.z = normal->z;
        wallNormal.x = x13;
        wallNormal.y = y;
        front.setAdd(mPosition, wallNormal);
        lineEnd = front;
        line.mStart = mPosition;
        line.mEnd = lineEnd;
        q1 = LineXZ::calcNormal(&mPosition, &lineEnd);
        x18 = q1.v[0];
        x19 = q1.v[1];
        x20 = q1.v[2];
        line.mNormal.x = x18;
        line.mNormal.y = x19;
        line.mNormal.z = x20;
        line.mDistance = -(x20 * line.mStart.z + x18 * line.mStart.x);
        if (!line.isWithinAngle(Actor::getPlayerPosition(), 0x1FFFFFE0)) isPlayerInFront = 0;
        if (!isMagicActive()) {
            if (mAttackWaitTimer.mTime >= mAttackWaitTimer.mDuration) {
                if ((u8)(u16)mArgs[1] == 0) {
                    s32 attack = 0xE;
                    if (mSummonsFirst) {
                        attack = 16;
                        mSummonsFirst = false;
                    } else {
                        if (isPlayerInFront == 0) {
                            u32 chance = getRandom()->getU32(0x64);
                            if (chance < 0x19) goto LD4;
                            if (chance >= 0x4B) goto LD3;
                        } else {
                            u32 frontChance = getRandom()->getU32(0x64);
                            if (frontChance < 0x3C) goto LD4;
                            if (frontChance >= 0x50) goto LD3;
                        }
                        attack = 0xC;
                        goto LD4;
                    LD3:;
                        attack = 16;
                    }
                LD4:;
                    mStateMachine.change(attack);
                    return;
                }
                if (!mAttacksNext) {
                    if (areClonesInState(cEnemyMediumState_Wait)) {
                        wallState = 4;
                        stateMachine = &mStateMachine;
                        goto L40;
                    }
                } else if (areClonesInState(cEnemyMediumState_Wait)) {
                    if (!Actor::isPlayerScaled()) {
                        sead::Vector3f* vector3f = Actor::getPlayerPosition();
                        if (!getMain()->isInFrontOfWall(vector3f)) {
                            s32 i = 0;
                            for (;;) {
                                EnemyMedium* clone = getClone(i);
                                if (clone && clone->isInFrontOfWall(vector3f)) break;
                                i++;
                                if ((u32)i >= 2) goto LF4;
                            }
                        }
                        nextState = 0xE;
                        goto LFC;
                    }
                LF4:;
                    choice = getRandom()->getU32(2);
                    nextState = data_00697DD8[choice];
                LFC:;
                    mIsFireForward = sSceneMgr->mFrame & 1;
                    mStateMachine.change(nextState);
                    changeCloneStates((EnemyMediumState)nextState);
                    return;
                }
            }
            u32 time = mAttackWaitTimer.mTime;
            if (time < mAttackWaitTimer.mDuration) mAttackWaitTimer.mTime = (s32)time + 1;
        } else {
            s32 waitFrames = (s32)getRandom()->getU32(0x1E) + 0x14;
            mAttackWaitTimer.mDuration = waitFrames;
            if (waitFrames == 0) {
                mAttackWaitTimer.mRate = 0.0f;
            } else {
                mAttackWaitTimer.mRate = 1.0f / (f32)(u32)waitFrames;
            }
            mAttackWaitTimer.mTime = 0;
        }
        applyGravity(&mVelocity.y, true, getGravity());
        return;
    L40:;
        stateMachine->change(wallState);
    L41:;
        changeCloneStates(cEnemyMediumState_ChantToWall);
        return;
    }
    EnemyMedium* main12 = getMain();
    if (main12 && (u8)main12->mStateMachine.mState != 0x16) main12->mStateMachine.change(4);
    changeCloneStates(cEnemyMediumState_ChantToWall);
    mVanishedClone = -1;
}

/// Which of the two copies it is, below 0 for the real one.
static s32 getCopyIndex(EnemyMedium* medium)
{
    s32 kind = (u8)medium->mArgs[1];
    return kind >= 2 && kind < 4 ? kind - 2 : -1;
}

EnemyMedium::EnemyMedium(ActorParam* param)
    : EnemyBase(param, &sEnemyMediumParam),
      mTargetWall(0),
      mIsNeighborWall(false),
      mIntoWallAngle(0),
      mWallSpeed(0.0f),
      mMoveTargetWall(0),
      mAttacksNext(false),
      unk919(0),
      mIsFireForward(false),
      mStunHitAttr(NULL),
      mTrioHitAttr(NULL),
      mNormalHitAttr(mDefaultHitAttr),
      mBarrierHitAttr(NULL),
      mWallStuckFrames(0),
      mStick(new EnemyMediumStick(this, sEnemyMediumStickAnimNames, 17)),
      mSideAnimator(NULL),
      mSideLineAnimator(NULL),
      mFrontAnimator(NULL),
      mFrontLineAnimator(NULL),
      mSideModel(NULL),
      mFrontModel(NULL),
      mFlatTexture(NULL),
      mWallModel(NULL),
      mWallTracer(NULL),
      mIsOnWall(false),
      mIsFlatVisible(false),
      mIsInWall(false),
      mWallSpeedRate(1.0f),
      mParentPlacementActorId(0),
      mStartsWithEvent(false),
      mStunStartLife(mLife),
      mCanLeaveEntryWall(false),
      mIsPassChecked(false),
      mHeadJoint(0),
      mEntryWall(-1),
      mExitWall(-1),
      mWallMoveNum(0),
      mSummonsFirst(false),
      mIsAngry(false),
      mCameraEvent(NULL),
      mVanishPosition(sead::Vector3f::zero),
      mRequestsEndDemo(false),
      mIsStunned(false),
      mFloatPhase(0),
      mAngryAnimator(NULL),
      mAngryEvent(this, false, NULL),
      mAngryCameraAt(sead::Vector3f::zero),
      mAngryCameraStartAt(sead::Vector3f::zero),
      mAngryCameraDelegate(this, &EnemyMedium::updateAngryCamera),
      mAngryCameraStartAngle(0),
      mAngryCameraAngleOffset(0),
      mVanishedClone(-1),
      unkF9C(0),
      mStunPhase(cMediumStunPhase_None),
      mStartAnimFrame(0.0f),
      mTargetHeadAngle(0xF05B05B1),
      mWallEntryPosition(sead::Vector3f::zero)
{
    mHeadCallback.mMedium = this;
    mHeadCallback.mJoint = 0;
    mHeadCallback.mAngle = 0xF05B05B1;

    if (isFlagOn(1)) {
        mIsDead = true;
        return;
    }
    mClonePlacementIds[0] = -1;
    mClonePlacementIds[1] = -1;
    mMainPlacementId = -1;

    sead::Heap* const cUnchanged = (sead::Heap*)1;
    mAnimHeap.create(false);
    sead::Heap* animHeap = mAnimHeap.mHeap;
    sead::Heap* previousHeap = animHeap != NULL ? sHeapMgr->setCurrentHeap(animHeap) : cUnchanged;
    mWallRing.set(param->mRails[0], mPosition.y);
    if (param->mLinks[0] > 0) {
        ActorBase* parent = sActorMgr->mTable.findByPlacementId(param->mLinks[0], 0);
        if (parent != NULL) mParentPlacementActorId = parent->mId;
    }
    createAnim(17);
    for (s32 i = 0; i < 17; i++) addAnim(i, sEnemyMediumAnimNames[i]);
    startAnim();
    mAngryAnimator = new Animator(1, sEmptyString, 1);
    mAngryAnimator->loadResource(0, "angry", mProfile->mModelResources[0]);
    mAngryAnimator->bind(0, mModel);
    mAngryAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 10, false);
    mAngryAnimator->play(&request);
    mAngryAnimator->mTracks->mSpeed = 0.0f;
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);

    mHeadCallback.mJoint = mModel->findJoint("head");
    mModel->mSkeletonState->mTransforms[mHeadCallback.mJoint].mFlags |= 0x10;
    mModel->mJointCallback = (JointCallback*)&mHeadCallback;
    if (getCopyIndex(this) >= 0) {
        mTargetHeadAngle = 0;
        mHeadCallback.mAngle = 0;
    } else {
        mHeadCallback.mAngle = mTargetHeadAngle;
    }
    mTargetTiltBackRate = mProfile->mShapeTable.mTiltBackRate;

    mStateHeap.create(false);
    sead::Heap* stateHeap = mStateHeap.mHeap;
    previousHeap = stateHeap != NULL ? sHeapMgr->setCurrentHeap(stateHeap) : cUnchanged;
    mStateMachine.initialize(this, 31);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 31;
    mStateMachine.registerState(cEnemyMediumState_StartEventEndWait, "cState_StartEventEndWait", &EnemyMedium::enterStartEventEndWait, &EnemyMedium::executeStartEventEndWait, &EnemyMedium::exitStartEventEndWait);
    mStateMachine.registerState(cEnemyMediumState_EndEventEndWait, "cState_EndEventEndWait", &EnemyMedium::enterEndEventEndWait, &EnemyMedium::executeEndEventEndWait, &EnemyMedium::exitEndEventEndWait);
    mStateMachine.registerState(cEnemyMediumState_StartWait, "cState_StartWait", &EnemyMedium::enterStartWait, &EnemyMedium::executeStartWait, &EnemyMedium::exitStartWait);
    mStateMachine.registerState(cEnemyMediumState_Wait, "cState_Wait", &EnemyMedium::enterWait, &EnemyMedium::executeWait, &EnemyMedium::exitWait);
    mStateMachine.registerState(cEnemyMediumState_ChantToWall, "cState_ChantToWall", &EnemyMedium::enterChantToWall, &EnemyMedium::executeChantToWall, &EnemyMedium::exitChantToWall);
    mStateMachine.registerState(cEnemyMediumState_ToWall, "cState_ToWall", &EnemyMedium::enterToWall, &EnemyMedium::executeToWall, &EnemyMedium::exitToWall);
    mStateMachine.registerState(cEnemyMediumState_WallIn, "cState_WallIn", &EnemyMedium::enterWallIn, &EnemyMedium::executeWallIn, &EnemyMedium::exitWallIn);
    mStateMachine.registerState(cEnemyMediumState_WallWait, "cState_WallWait", &EnemyMedium::enterWallWait, &EnemyMedium::executeWallWait, &EnemyMedium::exitWallWait);
    mStateMachine.registerState(cEnemyMediumState_WallWaitForWallMove, "cState_WallWaitForWallMove", &EnemyMedium::enterWallWaitForWallMove, &EnemyMedium::executeWallWaitForWallMove, &EnemyMedium::exitWallWaitForWallMove);
    mStateMachine.registerState(cEnemyMediumState_WallWaitForWallOut, "cState_WallWaitForWallOut", &EnemyMedium::enterWallWaitForWallOut, &EnemyMedium::executeWallWaitForWallOut, &EnemyMedium::exitWallWaitForWallOut);
    mStateMachine.registerState(cEnemyMediumState_WallMove, "cState_WallMove", &EnemyMedium::enterWallMove, &EnemyMedium::executeWallMove, &EnemyMedium::exitWallMove);
    mStateMachine.registerState(cEnemyMediumState_WallOut, "cState_WallOut", &EnemyMedium::enterWallOut, &EnemyMedium::executeWallOut, &EnemyMedium::exitWallOut);
    mStateMachine.registerState(cEnemyMediumState_ChantFireMagic, "cState_ChantFireMagic", &EnemyMedium::enterChantFireMagic, &EnemyMedium::executeChantFireMagic, &EnemyMedium::exitChantFireMagic);
    mStateMachine.registerState(cEnemyMediumState_FireMagic, "cState_FireMagic", &EnemyMedium::enterFireMagic, &EnemyMedium::executeFireMagic, &EnemyMedium::exitFireMagic);
    mStateMachine.registerState(cEnemyMediumState_ChantThunderMagic, "cState_ChantThunderMagic", &EnemyMedium::enterChantThunderMagic, &EnemyMedium::executeChantThunderMagic, &EnemyMedium::exitChantThunderMagic);
    mStateMachine.registerState(cEnemyMediumState_ThunderMagic, "cState_ThunderMagic", &EnemyMedium::enterThunderMagic, &EnemyMedium::executeThunderMagic, &EnemyMedium::exitThunderMagic);
    mStateMachine.registerState(cEnemyMediumState_ChantSoldierMagic, "cState_ChantSoldierMagic", &EnemyMedium::enterChantSoldierMagic, &EnemyMedium::executeChantSoldierMagic, &EnemyMedium::exitChantSoldierMagic);
    mStateMachine.registerState(cEnemyMediumState_SoldierMagic, "cState_SoldierMagic", &EnemyMedium::enterSoldierMagic, &EnemyMedium::executeSoldierMagic, &EnemyMedium::exitSoldierMagic);
    mStateMachine.registerState(cEnemyMediumState_Flinch, "cState_Flinch", &EnemyMedium::enterFlinch, &EnemyMedium::executeFlinch, &EnemyMedium::exitFlinch);
    mStateMachine.registerState(cEnemyMediumState_FlinchRevival, "cState_FlinchRevival", &EnemyMedium::enterFlinchRevival, &EnemyMedium::executeFlinchRevival, &EnemyMedium::exitFlinchRevival);
    mStateMachine.registerState(cEnemyMediumState_Reaction, "cState_Reaction", &EnemyMedium::enterReaction, &EnemyMedium::executeReaction, &EnemyMedium::exitReaction);
    mStateMachine.registerState(cEnemyMediumState_Die, "cState_Die", &EnemyMedium::enterDie, &EnemyMedium::executeDie, &EnemyMedium::exitDie);
    mStateMachine.registerState(cEnemyMediumState_Hide, "cState_Hide", &EnemyMedium::enterHide, &EnemyMedium::executeHide, &EnemyMedium::exitHide);
    mStateMachine.registerState(cEnemyMediumState_Dummy, "cState_Dummy", &EnemyMedium::enterDummy, &EnemyMedium::executeDummy, &EnemyMedium::exitDummy);
    mStateMachine.registerState(cEnemyMediumState_Guard, "cState_Guard", &EnemyMedium::enterGuard, &EnemyMedium::executeGuard, &EnemyMedium::exitGuard);
    mStateMachine.registerState(cEnemyMediumState_PrepareAngry, "cState_PrepareAngry", &EnemyMedium::enterPrepareAngry, &EnemyMedium::executePrepareAngry, &EnemyMedium::exitPrepareAngry);
    mStateMachine.registerState(cEnemyMediumState_AngryWait, "cState_AngryWait", &EnemyMedium::enterAngryWait, &EnemyMedium::executeAngryWait, &EnemyMedium::exitAngryWait);
    mStateMachine.registerState(cEnemyMediumState_Angry, "cState_Angry", &EnemyMedium::enterAngry, &EnemyMedium::executeAngry, &EnemyMedium::exitAngry);
    mStateMachine.registerState(cEnemyMediumState_AngryEnd, "cState_AngryEnd", &EnemyMedium::enterAngryEnd, &EnemyMedium::executeAngryEnd, &EnemyMedium::exitAngryEnd);
    mStateMachine.registerState(cEnemyMediumState_EventHide, "cState_EventHide", &EnemyMedium::enterEventHide, &EnemyMedium::executeEventHide, &EnemyMedium::exitEventHide);
    mStateMachine.registerState(cEnemyMediumState_ToWallForAngry, "cState_ToWallForAngry", &EnemyMedium::enterToWall, &EnemyMedium::executeToWall, &EnemyMedium::exitToWall);
    if (getCopyIndex(this) >= 0) {
        mEventPlayer.setVariation(1);
        mStateMachine.change(cEnemyMediumState_Hide);
    } else {
        if (isMainAngry()) {
            mEventPlayer.setVariation(2);
        } else {
            mEventPlayer.setVariation(0);
        }
        mParts.setTiltBackRate(1.2f);
        mTargetTiltBackRate = 1.2f;
        if (!mWallRing.mIsSet) {
            mStateMachine.change(cEnemyMediumState_Dummy);
        } else if (mFlagNums[0] != 0) {
            mStartsWithEvent = true;
            mStateMachine.change(cEnemyMediumState_StartEventEndWait);
        } else {
            mStateMachine.change(cEnemyMediumState_StartWait);
        }
    }
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);

    createFlat();
    mNormalHitAttr = mDefaultHitAttr;
    mStunHitAttr = getHitAttr(2);
    mTrioHitAttr = getHitAttr(1);
    mBarrierHitAttr = getHitAttr(3);
    if ((u8)mArgs[1] != 0) mNormalHitAttr = mTrioHitAttr;
    changeHitAttr(mNormalHitAttr);
    mBodyMask &= ~8;
    disablePush();
    mIsBoss = true;
    mEnemyFlags &= ~0x80000;
    if (getCopyIndex(this) >= 0) mEnemyFlags &= ~2;
    setFreezeFrames(-1, 30);
    mHeadJoint = mModel->findJoint("head");
    setMoveKind(1);
    mEnemyFlags &= ~0x80000;
    mEnemyFlags |= 0x100000;
    mBarrier = createHitChecker(this, 1, mBarrierHitAttr);
    if (mBarrier != NULL) mBarrier->mLayerMask |= 0x1000;
    mSummonsFirst = (u8)mArgs[1] == 0;
    sead::Vector3f sphereOffset;
    sphereOffset.x = 0.0f;
    sphereOffset.y = 1.0f;
    sphereOffset.z = -0.6f;
    setExtraSphere(&sphereOffset, 0, 0.7f);
    if (getCopyIndex(this) < 0) {
        mCameraEvent = new CameraEvent("\203\201\203\146\203\102\203\105\203\200\203\160\203\217\201\133\203\101\203\142\203\166\203\103\203\170\203\223\203\147" /* メディウムパワーアップイベント */, mId, 0, true);
        registerEventReceiver();
    }
    mIceReaction = 3;
    setFreezeFrames(-1, -1);
    setKnockBackTurn(-1, 0x7FFF);
    setDieTurn(-1, 0x7FFF, false);
    if (getCopyIndex(this) < 0) sSoundMgr->prepareLocationBgm();
}

EnemyMedium::~EnemyMedium()
{
    s32 v = (u8)(u16)mArgs[1];
    s32 v2 = (u32)v < 4 && (u32)v >= 2 ? v - 2 : -1;
    if ((v2 >> 0x1F) + 1 == 0 && unkF9C != 0) sPlayerMgr->setEscapeDisabled(false);
}

void LineXZ::rotate(s32 angle)
{
    sead::Vector3f direction;
    sead::Vector3f rotated;
    sead::Vector3f diff;
    sead::Vector3f newDiff;
    f32 x;
    diff.setSub(mEnd, mStart);
    f32 x5 = diff.x;
    f32 y = diff.y;
    f32 z = diff.z;
    direction.x = x5;
    direction.y = y;
    direction.z = z;
    makeVector(&rotated, angleOf(direction) + angle, __builtin_sqrtf(x5 * x5 + z * z));
    rotated.y = 0.0f;
    diff.setAdd(mStart, rotated);
    mEnd = diff;
    newDiff.setSub(mEnd, mStart);
    f32 z2 = newDiff.z;
    diff.x = newDiff.x;
    diff.z = z2;
    diff.y = 0.0f;
    makeVector(&diff, angleOf(diff) + 0x40000000, 1.0f);
    diff.y = 0.0f;
    f32 z3 = diff.z;
    mNormal.x = diff.x;
    mNormal.y = 0.0f;
    mNormal.z = z3;
    mDistance = -(mNormal.x * mStart.x + z3 * mStart.z);
}

F3 LineXZ::calcNormal(sead::Vector3f* start, sead::Vector3f* end)
{
    sead::Vector3f normal;
    sead::Vector3f diff;
    f32 x;
    diff.setSub(*end, *start);
    f32 z = diff.z;
    normal.x = diff.x;
    normal.z = z;
    normal.y = 0.0f;
    makeVector(&normal, angleOf(normal) + 0x40000000, 1.0f);
    return pack(normal.x, 0.0f, normal.z);
}

LineXZ* LineXZ::set(sead::Vector3f* start, sead::Vector3f* end)
{
    sead::Vector3f normal;
    sead::Vector3f diff;
    f32 x;
    mStart = *start;
    mEnd = *end;
    diff.setSub(*end, *start);
    f32 z = diff.z;
    normal.x = diff.x;
    normal.z = z;
    normal.y = 0.0f;
    makeVector(&normal, angleOf(normal) + 0x40000000, 1.0f);
    normal.y = 0.0f;
    f32 x12 = normal.x;
    f32 z2 = normal.z;
    mNormal.x = x12;
    mNormal.y = 0.0f;
    mNormal.z = z2;
    mDistance = -(x12 * mStart.x + z2 * mStart.z);
    return this;
}

// Points of the rail at another height leave a gap between two walls.
void WallRing::set(s32 railIndex, f32 height)
{
    sead::Vector3f vector7;
    sead::Vector3f end;
    sead::Vector3f start;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    LineXZ lineXZ2;
    sead::Vector3f vector;
    LineXZ lineXZ;
    f32 z;
    s32 angle;
    f32 x;
    sead::PtrArrayImpl* prevPoint = NULL;
    s32 isGapNext = (s32)prevPoint;
    mWallNum = (s32)prevPoint;
    if (railIndex >= 0) {
        MapMgr* sMapMgr2 = sMapMgr;
        prevPoint = (sead::PtrArrayImpl*)sMapMgr2->hasRails();
        if (((s32)prevPoint ^ 1) == 0) {
            prevPoint = sMapMgr2->getRails();
            if ((u32)prevPoint->mPtrNum > (u32)railIndex) {
                prevPoint = (sead::PtrArrayImpl*)prevPoint->mPtrs;
                s32 rail = field<s32>(prevPoint, railIndex * 4);
                if (rail != 0) {
                    mIsSet = true;
                    s32 centerPoint = field<s32>(rail, 0x28);
                    if (centerPoint != 0) centerPoint = field<s32>(rail, 0x20) != 0 ? field<s32>(centerPoint, 0x0) : 0;
                    mCenter.x = field<f32>(centerPoint, 0x18);
                    mCenter.y = field<f32>(centerPoint, 0x1C);
                    mCenter.z = field<f32>(centerPoint, 0x20);
                    mCenter.y = height;
                    s32 pointNum = field<s32>(rail, 0x20);
                    s32 points = field<s32>(rail, 0x28);
                    prevPoint = points != 0 && (u32)pointNum > (u32)(pointNum - 1) ? (sead::PtrArrayImpl*)field<s32>(points, pointNum * 4 - 0x4) : NULL;
                    x = field<f32>(prevPoint, 0x1C) - height;
                    if (!(x > 0.0f)) x = -x;
                    if (x > 1.0f) {
                        prevPoint = points != 0 && (u32)pointNum > (u32)(pointNum - 2) ? (sead::PtrArrayImpl*)field<s32>(points, pointNum * 4 - 0x8) : NULL;
                        isGapNext = 1;
                    }
                    for (s32 i = 1; (u32)i < (u32)pointNum; i++) {
                        s32 points2 = field<s32>(rail, 0x28);
                        s32 point = points2 != 0 && (u32)field<s32>(rail, 0x20) > (u32)i ? field<s32>(points2, i * 4) : 0;
                        copy<3>(&start, (u8*)prevPoint + 0x18);
                        f32 x2 = field<f32>(point, 0x1C);
                        f32 x3 = field<f32>(point, 0x20);
                        end.x = field<f32>(point, 0x18);
                        end.y = x2;
                        end.z = x3;
                        f32 x4 = x2 - height;
                        if (!(x4 > 0.0f)) x4 = -x4;
                        if (x4 > 1.0f) {
                            isGapNext = 1;
                        } else {
                            s32 wallNum = mWallNum;
                            WallSegment* wallSegment = &mWalls[safeIndex(wallNum, 0x14)];
                            end.y = height;
                            start.y = height;
                            wallSegment->mStart = start;
                            wallSegment->mEnd = end;
                            vector5.setAdd(start, end);
                            vector6 = vector5;
                            vector6.setMul(vector6, 0.5f);
                            wallSegment->mCenter = vector6;
                            vector3.setSub(end, start);
                            z = vector3.z;
                            f32 x16 = vector3.x;
                            if (z == 0.0f && x16 == 0.0f) {
                                angle = 0;
                            } else if (!(z >= 0.0f)) {
                                if (!(x16 >= 0.0f)) {
                                    if (!(z <= x16)) {
                                        angle = (s32)(s32)0xC0000000 - atanTable(z / x16);
                                    } else {
                                        angle = atanTable(x16 / z) + (s32)(s32)0x80000000;
                                    }
                                } else if (!(-z >= x16)) {
                                    angle = atanTable(-z / x16) + 0x40000000;
                                } else {
                                    angle = (s32)(s32)0x80000000 - atanTable(x16 / -z);
                                }
                            } else if (!(x16 >= 0.0f)) {
                                if (!(z >= -x16)) {
                                    angle = atanTable(z / -x16) + (s32)(s32)0xC0000000;
                                } else {
                                    angle = -atanTable(-x16 / z);
                                }
                            } else if (!(z >= x16)) {
                                angle = 0x40000000 - atanTable(z / x16);
                            } else {
                                angle = atanTable(x16 / z);
                            }
                            makeVector(&wallSegment->mNormal, angle + (s32)(s32)0xC0000000, 1.0f);
                            wallSegment->mNormal.y = 0.0f;
                            wallSegment->mNormal.normalize();
                            wallSegment->mIsGap = isGapNext;
                            isGapNext = 0;
                            vector4.setSub(wallSegment->mCenter, mCenter);
                            vector7 = vector4;
                            vector7.y = 0.0f;
                            vector7.normalize();
                            ((sead::Vector3f*)&lineXZ2)->setAdd(mCenter, vector7);
                            vector2 = lineXZ2.mStart;
                            lineXZ2.set(&start, &end);
                            lineXZ.set(&mCenter, &vector2);
                            lineXZ2.getIntersection(&vector, &lineXZ);
                            mWallNum++;
                            prevPoint = (sead::PtrArrayImpl*)point;
                        }
                    }
                }
            }
        }
    }
}

void SoundMgr::prepareLocationBgm()
{
    sead::FixedSafeString<64> string;
    if (mEnvSoundMgr->getBossBgmName(&string)) mBgmMgr->prepare(string);
}

bool EnemyMedium::isInFrontOfWall(sead::Vector3f* position)
{
    s32 work[27];
    f32 x;
    bool isInFront;
    F3 q1;
    F3 q2;
    s32 wall = mWallRing.findNearest(&mPosition, NULL);
    sead::Vector3f* start = mWallRing.getStart(wall);
    s32 x5 = bits(start->x);
    s32 y = bits(start->y);
    field<s32>(work, 0x30) = bits(start->z);
    field<s32>(work, 0x28) = x5;
    field<s32>(work, 0x2C) = y;
    sead::Vector3f* wallCenter = mWallRing.getWallCenter(wall);
    s32 x6 = bits(wallCenter->x);
    s32 y2 = bits(wallCenter->y);
    field<s32>(work, 0x64) = bits(wallCenter->z);
    field<s32>(work, 0x5C) = x6;
    field<s32>(work, 0x60) = y2;
    ((sead::Vector3f*)work)->setSub(*(sead::Vector3f*)((s32)work + 0x28), *(sead::Vector3f*)((s32)work + 0x5C));
    s32 v2 = field<s32>(work, 0x8);
    field<s32>(work, 0x3C) = field<s32>(work, 0x0);
    field<s32>(work, 0x44) = v2;
    field<f32>(work, 0x40) = 0.0f;
    ((sead::Vector3f*)((s32)work + 0x3C))->normalize();
    ((sead::Vector3f*)((s32)work + 0x3C))->setMul(*(sead::Vector3f*)((s32)work + 0x3C), 2.0f);
    ((sead::Vector3f*)work)->setAdd(*(sead::Vector3f*)((s32)work + 0x5C), *(sead::Vector3f*)((s32)work + 0x3C));
    copy<3>((void*)((s32)work + 0x28), work);
    ((sead::Vector3f*)((s32)work + 4))->setAdd(*(sead::Vector3f*)((s32)work + 0x28), *mWallRing.getNormal(wall));
    copy<3>((void*)((s32)work + 0x50), (void*)((s32)work + 4));
    copy<3>(work, (void*)((s32)work + 0x28));
    copy<3>((void*)((s32)work + 0xC), (void*)((s32)work + 0x50));
    q1 = LineXZ::calcNormal((sead::Vector3f*)((s32)work + 0x28), (sead::Vector3f*)((s32)work + 0x50));
    f32 x26 = q1.v[0];
    f32 x27 = q1.v[1];
    f32 x28 = q1.v[2];
    field<f32>(work, 0x18) = x26;
    field<f32>(work, 0x1C) = x27;
    field<f32>(work, 0x20) = x28;
    field<f32>(work, 0x24) = -(x28 * field<f32>(work, 0x8) + x26 * field<f32>(work, 0x0));
    if (((LineXZ*)work)->isOnRight(position)) {
        isInFront = false;
    } else {
        sead::Vector3f* end = mWallRing.getEnd(wall);
        s32 x34 = bits(end->x);
        s32 y3 = bits(end->y);
        field<s32>(work, 0x30) = bits(end->z);
        field<s32>(work, 0x28) = x34;
        field<s32>(work, 0x2C) = y3;
        sead::Vector3f* wallCenter3 = mWallRing.getWallCenter(wall);
        s32 x35 = bits(wallCenter3->x);
        s32 y4 = bits(wallCenter3->y);
        field<s32>(work, 0x5C) = bits(wallCenter3->z);
        field<s32>(work, 0x54) = x35;
        field<s32>(work, 0x58) = y4;
        ((sead::Vector3f*)work)->setSub(*(sead::Vector3f*)((s32)work + 0x28), *(sead::Vector3f*)((s32)work + 0x54));
        s32 v7 = field<s32>(work, 0x8);
        field<s32>(work, 0x48) = field<s32>(work, 0x0);
        field<s32>(work, 0x50) = v7;
        field<f32>(work, 0x4C) = 0.0f;
        ((sead::Vector3f*)((s32)work + 0x48))->normalize();
        ((sead::Vector3f*)((s32)work + 0x48))->setMul(*(sead::Vector3f*)((s32)work + 0x48), 2.0f);
        ((sead::Vector3f*)work)->setAdd(*(sead::Vector3f*)((s32)work + 0x54), *(sead::Vector3f*)((s32)work + 0x48));
        copy<3>((void*)((s32)work + 0x28), work);
        ((sead::Vector3f*)((s32)work + 4))->setAdd(*(sead::Vector3f*)((s32)work + 0x28), *mWallRing.getNormal(wall));
        copy<3>((void*)((s32)work + 0x3C), (void*)((s32)work + 4));
        copy<3>(work, (void*)((s32)work + 0x28));
        copy<3>((void*)((s32)work + 0xC), (void*)((s32)work + 0x3C));
        q2 = LineXZ::calcNormal((sead::Vector3f*)((s32)work + 0x28), (sead::Vector3f*)((s32)work + 0x3C));
        f32 x55 = q2.v[0];
        f32 x56 = q2.v[1];
        f32 x57 = q2.v[2];
        field<f32>(work, 0x18) = x55;
        field<f32>(work, 0x1C) = x56;
        field<f32>(work, 0x20) = x57;
        field<f32>(work, 0x24) = -(x57 * field<f32>(work, 0x8) + x55 * field<f32>(work, 0x0));
        isInFront = ((LineXZ*)work)->isOnRight(position);
        if (isInFront) isInFront = true;
    }
    return isInFront;
}

s32 WallRing::findNearest(sead::Vector3f* position, f32* outLead)
{
    f32 x0;
    if (outLead) x0 = 0.0f;
    if (outLead) *outLead = x0;
    f32 nearestDistance = 1024.0f;
    s32 nearest = -1;
    for (s32 i = 0; mWallNum > i; i++) {
        sead::Vector3f* vector3f = &mWalls[safeIndex(i, 0x14)].mCenter;
        f32 diffX = vector3f->x - position->x;
        f32 diffZ = vector3f->z - position->z;
        f32 distance = __builtin_sqrtf(diffX * diffX + diffZ * diffZ);
        if (distance < nearestDistance) {
            nearest = i;
            if (outLead) *outLead = nearestDistance - distance;
            nearestDistance = distance;
        }
    }
    s32 wallNum = mWallNum;
    s32 v2 = wallNum;
    s32 v3 = nearest;
    if ((u32)v2 > (u32)v3) wallNum = nearest;
    if ((u32)v2 <= (u32)v3) wallNum = 0;
    return wallNum;
}

bool LineXZ::isOnRight(sead::Vector3f* point)
{
    LineXZ toPoint;
    s32 isOnRight;
    toPoint.set(&mStart, point);
    if (getSide(&toPoint) > 0.0f) {
        isOnRight = 1;
    } else {
        isOnRight = 0;
    }
    return isOnRight;
}

// The cross product with a line from the same start to a point: positive if the point is on the right.
f32 LineXZ::getSide(LineXZ* toPoint)
{
    return (mEnd.x - mStart.x) * (toPoint->mEnd.z - mEnd.z) - (mEnd.z - mStart.z) * (toPoint->mEnd.x - mEnd.x);
}

// Whether the point lies in the fan that opens to both sides of the line.
bool LineXZ::isWithinAngle(sead::Vector3f* point, s32 angle)
{
    LineXZ rightEdge;
    LineXZ leftEdge;
    LineXZ toPoint;
    s32 isInside;
    s32 halfAngle = (s32)(angle + ((u32)angle >> 0x1F)) >> 1;
    rightEdge.mStart = mStart;
    rightEdge.mEnd = mEnd;
    rightEdge.mNormal = mNormal;
    rightEdge.mDistance = mDistance;
    rightEdge.rotate(halfAngle);
    toPoint.set((sead::Vector3f*)&rightEdge, point);
    if (rightEdge.getSide(&toPoint) > 0.0f) {
        leftEdge.mStart = mStart;
        leftEdge.mEnd = mEnd;
        leftEdge.mNormal = mNormal;
        leftEdge.mDistance = mDistance;
        leftEdge.rotate(-halfAngle);
        toPoint.set((sead::Vector3f*)&leftEdge, point);
        if (!(leftEdge.getSide(&toPoint) > 0.0f)) {
            isInside = 1;
            return isInside;
        }
    }
    isInside = 0;
    return isInside;
}

bool isMediumSoldier(s32* filter, ActorBase* actor)
{
    EnemySoldierType* enemySoldierType = sead::DynamicCast<EnemySoldierType>(actor);
    return !enemySoldierType || (u16)enemySoldierType->mArgs[2] == 3 ? 0 : 1;
}

bool isMediumClone(s32* filter, ActorBase* actor)
{
    s32 isMatching;
    EnemyMedium* enemyMedium = sead::DynamicCast<EnemyMedium>(actor);
    if (enemyMedium) {
        s32 battleKind = (u8)(u16)enemyMedium->mArgs[1];
        s32 cloneIndex = (u32)battleKind < 4 && (u32)battleKind >= 2 ? battleKind - 2 : -1;
        if (cloneIndex == filter[1]) {
            isMatching = 1;
            return isMatching;
        }
    }
    isMatching = 0;
    return isMatching;
}
