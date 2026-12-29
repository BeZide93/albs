#include "Actor/Boss/BossEventCalc.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorCallbacks1.hpp"
#include "Actor/ActorCallbacks3.hpp"
#include "Actor/ActorCallbacks4.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/BossDieStep.hpp"
#include "Actor/Boss/BossEvent.hpp"
#include "Actor/Boss/BossEventStep.hpp"
#include "Actor/Boss/EnemyBlackShueyes.hpp"
#include "Actor/Boss/EnemyDegTail.hpp"
#include "Actor/Boss/EnemyMedium.hpp"
#include "Actor/Boss/EnemySandBoss.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/Event.hpp"
#include "Event/EventCallback.hpp"
#include "Event/WaitEvent.hpp"
#include "Field/Course.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

f32 func_00115C54(void*, void*, void*);
extern s32 data_00714720;
extern s32 data_00714724;
extern s32 data_00714728;

void BossEvent::onDieCameraEnd()
{
    if (mIsPlayerStopped) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2) sPlayerMgr2->setPlayerActiveInEvents();
        mIsPlayerStopped = false;
    }
    if (!mHasCheckedEnemies) {
        Actor* owner = mOwner;
        if (owner) {
            sActorMgr->mTable.forEach((void*)&checkEnemiesGone, (void*)owner->mPlacementId);
            mHasCheckedEnemies = false;
        }
    }
    mDieStep = cBossDieStep_Done;
}

void BossEvent::onCameraEnd()
{
    BossEventStep step = mStep;
    if (step == cBossEventStep_EndRequested || step == cBossEventStep_Ending) mStep = cBossEventStep_Done;
}

void EnemyDegTail::enterEventEnd()
{
    mBossEvent.endEntry();
}

void BossEvent::endEntry()
{
    sMenuMgr->mFlags &= ~9;
    if (mStep == cBossEventStep_Running) mStep = cBossEventStep_EndRequested;
    sSoundMgr->restartLocationBgm();
}

void BossEvent::end()
{
    if (mStep == cBossEventStep_Running) mStep = cBossEventStep_EndRequested;
}

void BossEvent::startCamera()
{
    sead::Vector3f target;
    f32 x;
    f32 z;
    BossCameraMode cameraMode = mCameraMode;
    if (cameraMode == cBossCameraMode_Models) {
        EnemyBase* enemy = mEnemy;
        if (enemy) {
            mModelBox.mMin = enemy->mPosition;
            mModelBox.mMax = enemy->mPosition;
            addModelsToBox(&mModelBox, mEnemy);
        }
    } else if (cameraMode == cBossCameraMode_Target) {
        sead::Vector3f* cameraTarget = mCameraTarget;
        if (!cameraTarget) {
            Actor* owner = mOwner;
            f32 x5 = owner->mPosition.x;
            f32 y = owner->mPosition.y;
            target.z = owner->mPosition.z;
            target.x = x5;
            target.y = y;
        } else {
            z = cameraTarget->z;
            copy<2>(&target, cameraTarget);
            target.z = z;
        }
        s32 paramIndex = (u8)mCameraParam;
        sCameraMgr->mCamera->updateMove(&mCameraEvent->mCameraRequest, &target, &sCameraParams[paramIndex]);
    } else if (cameraMode == cBossCameraMode_Delegate) {
        updateDelegateCamera();
    }
}

void BossEvent::onWaitEnd()
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) {
        if (!sPlayerMgr2->isOnGround() && !sPlayerMgr2->isPlayerState(0x3B) && !sPlayerMgr2->isPlayerState(0x3C) && !sPlayerMgr2->isPlayerState(0x3D) && !sPlayerMgr2->isPlayerState(0x30)) {
            mIsPlayerStopped = true;
        } else {
            sPlayerMgr2->setPlayerActiveInEvents();
        }
    }
    EffectSystem* sEffectSystem2 = sEffectSystem;
    if (sEffectSystem2) sEffectSystem2->mIsPaused = false;
    EnemyBase* enemy = mEnemy;
    if (enemy) {
        enemy->mCurrentPulseKind = 0;
        enemy->mPulseKind = 0;
        enemy->mPulseTimer.mDuration = 0;
        enemy->mPulseTimer.mRate = 0.0f;
        enemy->mPulseTimer.mTime = 0;
        enemy->mStatus &= ~0x200000;
        enemy->mParts.clearIceColor();
        enemy->mParts.clearColor(1);
        mEnemy->startReaction(cRT_None);
    }
    vcall<void>(this, 0x8);
    if (!mSkipsExplosion) {
        mStartFrames = -1;
        mDieStep = cBossDieStep_StartCamera;
        mEndFrames = -1;
        sActorMgr->mTable.forEach((void*)&setWeaponActiveInEvents, NULL);
        return;
    }
    if (mIsPlayerStopped) {
        if (sPlayerMgr2) sPlayerMgr2->setPlayerActiveInEvents();
        mIsPlayerStopped = false;
    }
}

void BossEvent::onWaitStart()
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) sPlayerMgr2->clearPlayerActiveInEvents();
    EffectSystem* sEffectSystem2 = sEffectSystem;
    if (sEffectSystem2) sEffectSystem2->mIsPaused = true;
}

// The player takes the stance for fights and the boss's music starts.
void BossEvent::startFight()
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) sPlayerMgr2->setFightStance(true);
    sSoundMgr->restartLocationBgm();
}

// Called in every frame: starts the last hit, the explosion's camera and the camera of the other scenes when they are due.
void BossEvent::onEventCalc(Event* event)
{
    CameraParam param;
    sead::Vector3f target;
    f32 x;
    BossDieStep dieStep = mDieStep;
    if (dieStep != cBossDieStep_Requested) {
        if (dieStep != cBossDieStep_None) {
            if (dieStep != cBossDieStep_StartCamera) goto L6B;
            s32 dieCameraParam = mDieCameraParam;
            mCameraParam = dieCameraParam;
            CameraParam* cameraParam = &sCameraParams[(u8)dieCameraParam];
            f32 angleX = flt(cameraParam->mAngleX);
            f32 angleY = flt(cameraParam->mAngleY);
            f32 distance = cameraParam->mDistance;
            f32 levelDistance = cameraParam->mStereoParam.mLevelDistance;
            f32 factor = cameraParam->mStereoParam.mFactor;
            f32 x21 = field<f32>(cameraParam, 0x18);
            f32 x22 = cameraParam->mAtOffset.x;
            param.mFovy = cameraParam->mFovy;
            (f32&)param.mAngleX = angleX;
            (f32&)param.mAngleY = angleY;
            param.mDistance = distance;
            param.mStereoParam.mLevelDistance = levelDistance;
            param.mStereoParam.mFactor = factor;
            field<f32>(&param, 0x18) = x21;
            param.mAtOffset.x = x22;
            f32 y = cameraParam->mAtOffset.y;
            f32 z = cameraParam->mAtOffset.z;
            field<s32>(&param, 0x28) = field<s32>(cameraParam, 0x28);
            param.mAtOffset.y = y;
            param.mAtOffset.z = z;
            s32 startFrames = mStartFrames;
            if (startFrames >= 0) param.mStartFrames = startFrames;
            f32 x23 = func_00115C54(&target, &mOwner->mPosition, &param.mAtOffset);
            mCameraEvent->mStartCallback = NULL;
            mCameraEvent->mEndCallback = (EventCallback*)&mDieCameraEndDelegate;
            CameraEvent* cameraEvent = mCameraEvent;
            if (!cameraEvent->requestWithCamera(&target, &param, false)) goto L6B;
            startCamera();
            EffectSystem* sEffectSystem2 = sEffectSystem;
            if (sEffectSystem2) sEffectSystem2->mIsPausedInEvents = true;
            mDieStep = cBossDieStep_Explosion;
            mOwner->playSE(sead::SafeString("SE_EN_BOSS_DIE_FX"), NULL);
            goto L6B;
        }
        if (!mWatchesLife) goto L6B;
        EnemyBase* enemy = mEnemy;
        if (!enemy || enemy->mLife > 0) goto L6B;
    }
    if (mWaitEvent->request(0x1E)) {
        EnemyBase* enemy2 = mEnemy;
        if (enemy2) enemy2->setColor(0);
        mDieStep = cBossDieStep_LastDamage;
        mOwner->stopSE(sead::SafeString("SE_EN_DAMAGE"), 0);
        mOwner->playSE(sead::SafeString("SE_EN_BOSS_LAST_DAMAGE"), NULL);
        sSoundMgr->stopSpecialBgm();
    }
L6B:;
    if (mStep == cBossEventStep_Requested && requestCamera()) mStep = cBossEventStep_Running;
}

// Makes the box bigger until all visible models of the enemy are in it.
void BossEvent::addModelsToBox(sead::BoundBox3f* box, EnemyBase* enemy)
{
    u8 modelNum = enemy->mParts.mModelNum;
    for (s32 i = 0; i < modelNum; i++) {
        if (enemy->mParts.mModelNum > (u32)i) {
            ActorModel* model = enemy->mParts.mModels[i].mModel;
            if (model && model->mIsVisible) {
                f32 positionX = model->mMatrix.m[0][3];
                f32 positionY = model->mMatrix.m[1][3];
                f32 positionZ = model->mMatrix.m[2][3];
                f32 x = model->mScale.x;
                f32 boundRadius = model->mBoundRadius;
                f32 z = model->mScale.z;
                f32 x2 = positionX - boundRadius * x;
                f32 x3 = box->mMin.x;
                f32 x4 = positionY;
                f32 maxZ = positionZ + boundRadius * z;
                f32 minZ = positionZ - boundRadius * z;
                f32 maxX = positionX + boundRadius * x;
                f32 x8 = x2;
                if (!(x3 > x8)) boundRadius = x3;
                f32 y = box->mMin.y;
                if (x3 > x8) boundRadius = x2;
                box->mMin.x = boundRadius;
                f32 x9 = minZ;
                f32 z2 = box->mMin.z;
                if (y > x4) y = x4;
                box->mMin.y = y;
                if (!(z2 > x9)) x9 = z2;
                f32 x10 = box->mMax.x;
                box->mMin.z = x9;
                if (x10 > x2) x2 = x10;
                f32 y2 = box->mMax.y;
                box->mMax.x = x2;
                if (y2 > x4) x4 = y2;
                f32 z3 = box->mMax.z;
                box->mMax.y = x4;
                f32 x11 = boundRadius;
                if (!(z3 > minZ)) z3 = minZ;
                f32 x12 = y;
                box->mMax.z = z3;
                if (x11 > maxX) boundRadius = maxX;
                f32 x13 = x9;
                box->mMin.x = boundRadius;
                if (x12 > positionY) y = positionY;
                f32 x14 = x2;
                box->mMin.y = y;
                if (x13 > maxZ) x9 = maxZ;
                f32 x15 = x4;
                box->mMin.z = x9;
                if (!(x14 > maxX)) x2 = maxX;
                f32 x16 = z3;
                box->mMax.x = x2;
                if (!(x15 > positionY)) x4 = positionY;
                box->mMax.y = x4;
                if (!(x16 > maxZ)) z3 = maxZ;
                box->mMax.z = z3;
            }
        }
    }
}

void EnemyBlackShueyes::executeAppearWait()
{
    s32 timer = mTimer;
    if (timer != 0) {
        mTimer = timer - 1;
        if (timer == 1) {
            mEnemyFlags |= 0x30;
            mBossEvent.endEntry();
            mStateMachine.change(cState_Move);
        }
    }
    mBossEvent.updateEntry();
}

bool BossEvent::updateEntry()
{
    return update();
}

void EnemyMedium::executeAngryWait()
{
    if ((s32)mStateMachine.mTimer >= 0) mStateMachine.change(0x1C);
    mAngryEvent.update();
}

bool BossEvent::update()
{
    sead::Vector3f target;
    f32 x;
    f32 z;
    s32 isDone;
    if (mStep == cBossEventStep_EndRequested) {
        s32 endFrames = mEndFrames;
        s32 frames = 0x1E;
        CameraEvent* cameraEvent = mCameraEvent;
        if (endFrames >= 0) frames = endFrames;
        if (cameraEvent->requestEnd((u16)frames)) {
            if (mStopsEffects) {
                EffectSystem* sEffectSystem2 = sEffectSystem;
                if (sEffectSystem2) sEffectSystem2->mIsPausedInEvents = false;
            }
            mStep = cBossEventStep_Ending;
            goto L50;
        }
    }
    if (mStep == cBossEventStep_Running) {
        BossCameraMode cameraMode = mCameraMode;
        if (cameraMode == cBossCameraMode_Models) {
            updateModelCamera();
        } else if (cameraMode == cBossCameraMode_Target) {
            sead::Vector3f* cameraTarget = mCameraTarget;
            if (!cameraTarget) {
                Actor* owner = mOwner;
                f32 x5 = owner->mPosition.x;
                f32 y = owner->mPosition.y;
                target.z = owner->mPosition.z;
                target.x = x5;
                target.y = y;
            } else {
                z = cameraTarget->z;
                copy<2>(&target, cameraTarget);
                target.z = z;
            }
            s32 paramIndex = (u8)mCameraParam;
            sCameraMgr->mCamera->updateMove(&mCameraEvent->mCameraRequest, &target, &sCameraParams[paramIndex]);
        } else {
            if (cameraMode != cBossCameraMode_Delegate) goto L50;
            updateDelegateCamera();
        }
    }
    if (mStep == cBossEventStep_Done) {
        isDone = 1;
        return isDone;
    }
L50:;
    isDone = 0;
    return isDone;
}

// Turns off the menus and the music until endEntry.
void BossEvent::startEntry(s32 startFrames, s32 endFrames)
{
    sSoundMgr->prepareBossBgm(0x3C);
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) sPlayerMgr2->setFightStance(true);
    sMenuMgr->mFlags |= 9;
    mStartFrames = startFrames;
    mEndFrames = endFrames;
    mStopsEffects = false;
    mStep = cBossEventStep_Requested;
}

void BossEvent::start(s32 startFrames, s32 endFrames, bool stopsEffects)
{
    mStartFrames = startFrames;
    mEndFrames = endFrames;
    mStep = cBossEventStep_Requested;
    mStopsEffects = stopsEffects;
}

void EnemySandBoss::enterEntryWait()
{
    playAnim(0x18, 0, 0);
    mBossEvent.shakeCamera(5);
}

void BossEvent::shakeCamera(s32 kind)
{
    sCameraMgr->shake((u8)kind);
}

bool BossEvent::requestCamera()
{
    CameraParam param;
    sead::Vector3f target;
    s32 eventCameraParam = mEventCameraParam;
    mCameraParam = eventCameraParam;
    CameraParam* cameraParam = &sCameraParams[(u8)eventCameraParam];
    f32 angleX = flt(cameraParam->mAngleX);
    f32 angleY = flt(cameraParam->mAngleY);
    f32 distance = cameraParam->mDistance;
    f32 levelDistance = cameraParam->mStereoParam.mLevelDistance;
    f32 factor = cameraParam->mStereoParam.mFactor;
    f32 x = field<f32>(cameraParam, 0x18);
    f32 x2 = cameraParam->mAtOffset.x;
    param.mFovy = cameraParam->mFovy;
    (f32&)param.mAngleX = angleX;
    (f32&)param.mAngleY = angleY;
    param.mDistance = distance;
    param.mStereoParam.mLevelDistance = levelDistance;
    param.mStereoParam.mFactor = factor;
    field<f32>(&param, 0x18) = x;
    param.mAtOffset.x = x2;
    f32 y = cameraParam->mAtOffset.y;
    f32 z = cameraParam->mAtOffset.z;
    field<s32>(&param, 0x28) = field<s32>(cameraParam, 0x28);
    param.mAtOffset.y = y;
    param.mAtOffset.z = z;
    s32 startFrames = mStartFrames;
    if (startFrames >= 0) param.mStartFrames = startFrames;
    f32 x3 = func_00115C54(&target, &mOwner->mPosition, &param.mAtOffset);
    mCameraEvent->mStartCallback = NULL;
    mCameraEvent->mEndCallback = (EventCallback*)&mCameraEndDelegate;
    if (mCameraMode == cBossCameraMode_Delegate) {
        BossCameraDelegate* cameraDelegate = mCameraDelegate;
        if (cameraDelegate) vcall<void>(cameraDelegate, 0x0, (s32)&param, (s32)&target, x3);
    }
    CameraEvent* cameraEvent = mCameraEvent;
    bool isAccepted = cameraEvent->requestWithCamera(&target, &param, mCanInterrupt);
    if (isAccepted) {
        startCamera();
        bool stopsEffects = mStopsEffects;
        mCanInterrupt = false;
        if (stopsEffects) {
            sActorMgr->mTable.forEach((void*)&setWeaponActiveInEvents, NULL);
            EffectSystem* sEffectSystem2 = sEffectSystem;
            if (sEffectSystem2) sEffectSystem2->mIsPausedInEvents = true;
        }
        isAccepted = true;
    }
    return isAccepted;
}

void BossEvent::updateDelegateCamera()
{
    CameraParam param;
    sead::Vector3f target;
    s32 paramIndex = (u8)mCameraParam;
    CameraParam* cameraParam = &sCameraParams[paramIndex];
    f32 angleX = flt(cameraParam->mAngleX);
    f32 angleY = flt(cameraParam->mAngleY);
    f32 distance = cameraParam->mDistance;
    f32 levelDistance = cameraParam->mStereoParam.mLevelDistance;
    f32 factor = cameraParam->mStereoParam.mFactor;
    f32 x = field<f32>(cameraParam, 0x18);
    f32 x2 = cameraParam->mAtOffset.x;
    param.mFovy = cameraParam->mFovy;
    (f32&)param.mAngleX = angleX;
    (f32&)param.mAngleY = angleY;
    param.mDistance = distance;
    param.mStereoParam.mLevelDistance = levelDistance;
    param.mStereoParam.mFactor = factor;
    field<f32>(&param, 0x18) = x;
    param.mAtOffset.x = x2;
    f32 y = cameraParam->mAtOffset.y;
    f32 z = cameraParam->mAtOffset.z;
    field<s32>(&param, 0x28) = field<s32>(cameraParam, 0x28);
    param.mAtOffset.y = y;
    param.mAtOffset.z = z;
    sead::Vector3f* cameraTarget = mCameraTarget;
    if (!cameraTarget) {
        Actor* owner = mOwner;
        f32 x3 = owner->mPosition.x;
        f32 y2 = owner->mPosition.y;
        target.z = owner->mPosition.z;
        target.x = x3;
        target.y = y2;
    } else {
        f32 x4 = cameraTarget->x;
        f32 y3 = cameraTarget->y;
        target.z = cameraTarget->z;
        target.x = x4;
        target.y = y3;
    }
    BossCameraDelegate* cameraDelegate = mCameraDelegate;
    if (cameraDelegate) vcall<void>(cameraDelegate, 0x0, (s32)&param, (s32)&target);
    sCameraMgr->mCamera->updateMove(&mCameraEvent->mCameraRequest, &target, &param);
}

void BossEvent::setActorsActive(s32 actorId)
{
    sActorMgr->mTable.forEach((void*)&setActiveInEvents, (void*)actorId);
}

void BossEvent::updateModelCamera()
{
    sead::BoundBox3f box;
    sead::Vector3f center;
    sead::Vector3f target;
    EnemyBase* enemy = mEnemy;
    if (enemy) {
        box.mMin = enemy->mPosition;
        box.mMax = enemy->mPosition;
        addModelsToBox(&box, mEnemy);
        chaseRate(&mModelBox.mMin, *(sead::Vector3f*)&box, 0.025f, 0.0f, 0.1f);
        chaseRate(&mModelBox.mMax, box.mMax, 0.025f, 0.0f, 0.1f);
        center.setAdd(mModelBox.mMin, mModelBox.mMax);
        center.setMul(center, 0.5f);
        s32 paramIndex = (u8)mCameraParam;
        CameraParam* cameraParam = &sCameraParams[paramIndex];
        target.setAdd(center, cameraParam->mAtOffset);
        sCameraMgr->mCamera->updateMove(&mCameraEvent->mCameraRequest, &target, cameraParam);
    }
}

void BossEvent::clearActorsActive(s32 actorId)
{
    sActorMgr->mTable.forEach((void*)&clearActiveInEvents, (void*)actorId);
}

void BossEvent::startDie()
{
    BossEvent* self = this;
    if (self->mDieStep == cBossDieStep_None) {
        self->mDieStep = cBossDieStep_Requested;
        self = (BossEvent*)sPlayerMgr;
        if (self) ((PlayerMgr*)self)->stopPlayer();
    }
}

bool BossEvent::updateDie()
{
    sead::Vector3f target;
    s32 isDone;
    f32 x;
    f32 z;
    u32 time = mExplosionTimer.mTime;
    u32 explosionFrames = mExplosionTimer.mDuration;
    if (time < explosionFrames) mExplosionTimer.mTime = (s32)time + 1;
    BossDieStep dieStep = mDieStep;
    s32 wasOver = time >= explosionFrames ? 1 : 0;
    if (dieStep == cBossDieStep_Explosion) {
        BossCameraMode cameraMode = mCameraMode;
        if (cameraMode == cBossCameraMode_Models) {
            updateModelCamera();
        } else if (cameraMode == cBossCameraMode_Target) {
            sead::Vector3f* cameraTarget = mCameraTarget;
            if (!cameraTarget) {
                Actor* owner = mOwner;
                f32 x5 = owner->mPosition.x;
                f32 y = owner->mPosition.y;
                target.z = owner->mPosition.z;
                target.x = x5;
                target.y = y;
            } else {
                z = cameraTarget->z;
                copy<2>(&target, cameraTarget);
                target.z = z;
            }
            s32 targetParamIndex = (u8)mCameraParam;
            sCameraMgr->mCamera->updateMove(&mCameraEvent->mCameraRequest, &target, &sCameraParams[targetParamIndex]);
        } else if (cameraMode == cBossCameraMode_Delegate) {
            updateDelegateCamera();
        }
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2) sPlayerMgr2->stopPlayer();
        if (!mIsPlayerStopped) {
            PlayerMgr* sPlayerMgr3 = sPlayerMgr;
            if (!sPlayerMgr3 || (!sPlayerMgr3->isOnGround() && !sPlayerMgr3->isPlayerState(0x3B) && !sPlayerMgr3->isPlayerState(0x3C) && !sPlayerMgr3->isPlayerState(0x3D) && !sPlayerMgr3->isPlayerState(0x30))) {
                if (sPlayerMgr2) sPlayerMgr2->clearPlayerActiveInEvents();
                mIsPlayerStopped = true;
            }
        }
        if (mExplosionTimer.mDuration <= mExplosionTimer.mTime) {
            if (wasOver == 0) {
                mOwner->stopSE(sead::SafeString("SE_EN_BOSS_DIE_FX"), 0);
                mOwner->playSE(sead::SafeString("SE_EN_BOSS_DIE_FX_LAST"), NULL);
                Actor* owner2 = mOwner;
                ((EventPlayerHost&)*owner2).playBreak();
                Course course = sStageMgr->mLocation.mCourse;
                if (course != cCourse_DungeonGanon) {
                    if (course == cCourse_EnemyAttackS) {
                        sSoundMgr->playBgm((const char*)data_00714724, 0x2D);
                    } else if (course != cCourse_EnemyAttackM) {
                        if (course == cCourse_EnemyAttackL) {
                            sSoundMgr->playBgm((const char*)data_00714728, 0x2D);
                        } else {
                            sSoundMgr->playBgm((const char*)data_00714720, 0x2D);
                        }
                    }
                }
            }
            u32 time2 = mDieEndTimer.mTime;
            if (mDieEndTimer.mDuration <= time2) {
                if (!mIsEndDelayed) {
                    s32 paramIndex = (u8)mCameraParam;
                    s32 endFrames = mEndFrames;
                    s32 frames = endFrames >= 0 ? endFrames : sCameraParams[paramIndex].mEndFrames;
                    bool isAccepted = mCameraEvent->requestEnd((u16)frames);
                    if (isAccepted) {
                        mCameraEndTimer.mDuration = frames;
                        if (frames == 0) {
                            mCameraEndTimer.mRate = 0.0f;
                        } else {
                            mCameraEndTimer.mRate = 1.0f / (f32)(u32)frames;
                        }
                        mCameraEndTimer.mTime = 0;
                        EffectSystem* sEffectSystem2 = sEffectSystem;
                        if (sEffectSystem2) sEffectSystem2->mIsPausedInEvents = false;
                        if (sPlayerMgr2) sPlayerMgr2->setFightStance(false);
                        mHasCheckedEnemies = false;
                        mDieStep = cBossDieStep_Ending;
                    }
                }
            } else {
                mDieEndTimer.mTime = (s32)time2 + 1;
            }
            mIsEndDelayed = false;
        }
    } else if (dieStep == cBossDieStep_Ending) {
        u32 time3 = mCameraEndTimer.mTime;
        u32 duration = mCameraEndTimer.mDuration;
        if (time3 < duration) {
            time3 = (s32)time3 + 1;
            mCameraEndTimer.mTime = time3;
        }
        if ((s32)(duration - time3) != 1 || mHasCheckedEnemies) goto LF0;
        Actor* owner3 = mOwner;
        if (!owner3) goto LF0;
        sActorMgr->mTable.forEach((void*)&checkEnemiesGone, (void*)owner3->mPlacementId);
        mHasCheckedEnemies = true;
    }
    if (mDieStep == cBossDieStep_Done) {
        isDone = 1;
        return isDone;
    }
LF0:;
    isDone = 0;
    return isDone;
}
