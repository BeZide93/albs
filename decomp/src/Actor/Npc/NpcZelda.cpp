#include "Actor/Npc/NpcZelda.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Npc/NpcZeldaDemo.hpp"
#include "Actor/Npc/NpcZeldaStateBase.hpp"
#include "Actor/Object/ObjBowOfLight.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjPictureZelda.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Camera/CameraBase.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapMgrFlags.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Library/CompareText.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/ColorFadeColor.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "Types.hpp"

extern const char* sNpcZeldaBgmName;

void ObjBowOfLight::setPosition(sead::Vector3f* position)
{
    f32 x;
    f32 y = position->y;
    f32 z = position->z;
    mPrevPosition.x = position->x;
    mPrevPosition.y = y;
    mPrevPosition.z = z;
    x = position->x;
    f32 newY = position->y;
    mPosition.z = position->z;
    mPosition.x = x;
    mPosition.y = newY;
}

void ObjBowOfLight::appear(sead::Vector3f* position)
{
    f32 x;
    f32 y = position->y;
    f32 z = position->z;
    mPrevPosition.x = position->x;
    mPrevPosition.y = y;
    mPrevPosition.z = z;
    f32 newY = position->y;
    f32 newZ = position->z;
    mPosition.x = position->x;
    mPosition.y = newY;
    mPosition.z = newZ;
    mStateMachine.change(cState_Appear);
}

void ObjBowOfLight::hide()
{
    mStateMachine.change(cState_Wait);
}

void PlayerMgr::lieDown()
{
    mStateMgr->lieDown();
}

// 0 flashes, 1 is state SenseTalk, 2 turns back, 3 goes back to how it was before.
void ObjPictureZelda::startEventAction(s32 action)
{
    if (action == 0) {
        mStateMachine.change(cState_Flash);
        return;
    }
    if (action == 1) {
        mStateMachine.change(cState_SenseTalk);
        return;
    }
    if (action == 2) {
        mStateMachine.change(cState_Revert);
        return;
    }
    if (action == 3) {
        if (!mRailMover) {
            mStateMachine.change(cState_Display);
            return;
        }
        mStateMachine.change(cState_Rail);
    }
}

void PlayerMgr::setPlayerVisible(bool isVisible)
{
    mPlayer->mIsVisible = isVisible;
}

// The actions 1, 5 and 7 to 11 take several steps and return true once they are done.
bool NpcZelda::updateTalkAction(s32 action)
{
    MainCamera* camera;
    bool isDone;
    bool isCameraDone;
    s32 nextStep;
    s32 savedLookTurnMax;
    s32 actionStep = mActionStep;
    if (mPrevActionStep != actionStep) {
        mPrevActionStep = actionStep;
        mActionTimer = 0;
    }
    switch (action) {
    case 0:
        mWaitAnim = 7;
        mTalkAnim = 7;
        isDone = true;
        break;
    case 1:
        if (actionStep == 0) {
            if (mActionTimer != 0) {
                if (mColorFade.mInFrames != 0 || mColorFade.mHoldFrames == 0) return false;
                sMapMgr->setFlag(3, 0, true);
                sPlayerMgr->setPlayerVisible(false);
                goto L108;
            }
            showDemo(true);
            mNpcFlags |= 0x1000;
            playAnim(4, -1);
            mColorFade.start(0x3C, 0x3C, 0x3C, cColorFadeColor_Black, 3, true);
            mActionTimer++;
            sSoundMgr->stopBgm(0x3C);
            return false;
        }
        if (actionStep == 1) {
            if (updateDemoCamera()) goto L108;
            return false;
        }
        if (actionStep != 2) {
            if (actionStep != 3) return false;
            goto LD4;
        }
        if (mActionTimer == 0) {
            mColorFade.start(0x3C, 0x82, 0x3C, cColorFadeColor_White, 3, true);
            mActionTimer++;
            return false;
        }
        if (mColorFade.mInFrames != 0 || mColorFade.mHoldFrames == 0) return false;
        sMapMgr->setFlag(3, 0, false);
        camera = sCameraMgr->mCamera;
        if (!camera) goto L108;
        sPlayerMgr->setPlayerVisible(true);
        camera->CameraBase::release(&mCameraRequest, 0, 0);
        showDemo(false);
        mNpcFlags &= ~0x1000;
        goto L108;
    case 2:
        mWaitAnim = 8;
        mTalkAnim = 8;
        return true;
    case 3:
        mWaitAnim = 5;
        mTalkAnim = 6;
        return true;
    case 4:
        mWaitAnim = 0xA;
        mTalkAnim = 0xB;
        return true;
    case 5:
        if (actionStep == 0) {
            if (startTriForceCamera()) goto L108;
            return false;
        }
        if (actionStep != 1) return false;
        goto LD4;
    case 6:
        return true;
    case 7:
        isDone = updatePictureFlash();
        if (isDone) goto LD4;
        break;
    case 8:
        isDone = updateBowOfLight();
        if (isDone) goto LD4;
        break;
    case 9:
        isDone = updatePictureRevert();
        if (isDone) goto LD4;
        break;
    case 10:
        isCameraDone = updatePictureCamera();
        if (!isCameraDone) return isCameraDone;
        mActionTimer = 0;
        return true;
    case 11:
        if (actionStep == 0) {
            mColorFade.start(0x3C, 0x3C, 0x3C, cColorFadeColor_White, 3, true);
            nextStep = mActionStep + 1;
        } else {
            if (actionStep != 1) {
                if (actionStep != 2) {
                    if (actionStep != 3) return false;
                    goto LD4;
                }
                MainCamera* eventCamera = sCameraMgr->mCamera;
                if (!eventCamera) goto L108;
                eventCamera->CameraBase::release(&mCameraRequest, 0, 0);
                goto L108;
            }
            if (mColorFade.mInFrames != 0 || mColorFade.mHoldFrames == 0) return false;
            nextStep = 2;
        }
        mActionStep = nextStep;
        return false;
    case 12:
        sPlayerMgr->lieDown();
        return true;
    case 13:
        mSavedLookTurnMin = mLookTurnMin;
        mSavedLookTurnMax = mLookTurnMax;
        mNpcFlags |= 0x1000;
        mLookTurnMin = sNpcZeldaSlowLookTurnMin;
        mLookTurnMax = sNpcZeldaSlowLookTurnMax;
        return true;
    case 14:
        mNpcFlags &= ~0x1000;
        savedLookTurnMax = mSavedLookTurnMax;
        mLookTurnMin = mSavedLookTurnMin;
        mLookTurnMax = savedLookTurnMax;
        return true;
    default:
        return false;
    }
    return isDone;
L108:;
    mActionStep++;
    return false;
LD4:;
    mActionStep = 0;
    return true;
}

void NpcZelda::init()
{
    NpcBase::init();
    ActorMgr* actorMgr = sActorMgr;
    ActorBase** slot = actorMgr->findNextActor(cActorId_NpcZeldaDemo, actorMgr->mTable.mActors);
    ActorBase* actor = *slot;
    if (actor) {
        NpcZeldaDemo* demoZelda = sead::DynamicCast<NpcZeldaDemo>(actor);
        mDemoZelda = demoZelda;
        demoZelda->mPrevPosition = mPosition;
        demoZelda->mPosition = mPosition;
    }
    StageMgr* stageMgr = sStageMgr;
    s32 isOtherStage = 0;
    if (sMapMgr->getStageInfo(stageMgr->mLocation.mCourse, stageMgr->mLocation.mStage)->mName.isEqual("FieldLight43")) isOtherStage = 1;
    if (isOtherStage != 0) {
        Event* roomChange = sEventMgr->mCurrent;
        RoomChangeEvent* roomChangeEvent = sead::DynamicCast<RoomChangeEvent>(roomChange);
        if (roomChangeEvent) roomChangeEvent->finish(true);
        mColorFade.start(1, 0x64, 0x78, cColorFadeColor_LightGray, 3, true);
    }
}

void NpcZelda::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    updateExtraAnim();
    applyVelocity();
    if (mTalkAnim == 8 && isAnimEnd()) {
        mWaitAnim = 9;
        mTalkAnim = 9;
        playAnim(9, 0);
    }
    if (isFlagOn(1)) waitForPlayer();
    updateModel();
}

// The view for a talk action, on its way from 0 to 1.
void NpcZelda::calcCameraParam(CameraParam* out, NpcZelda* npc, s32 action, f32 rate)
{
    f32 triForceAngleX;
    f32 triForceAngleY;
    f32 triForceOffsetY;
    f32 triForceOffsetZ;
    s32 frames;
    f32 triForceOffsetX;
    f32 flashOffsetX;
    f32 flashOffsetY;
    f32 flashOffsetZ;
    f32 flashAngleX;
    f32 flashAngleY;
    f32 bowAngleX;
    f32 bowAngleY;
    f32 bowDistance;
    f32 bowLevelDistance;
    f32 bowFactor;
    f32 bowIsReal;
    f32 bowOffsetX;
    f32 bowFovy;
    f32 bowOffsetY;
    f32 bowOffsetZ;
    f32 demoAngleX;
    f32 demoAngleY;
    f32 demoDistance;
    f32 demoLevelDistance;
    f32 demoFactor;
    f32 x;
    f32 demoIsReal;
    f32 demoOffsetX;
    f32 demoFovy;
    f32 demoOffsetY;
    f32 demoOffsetZ;
    f32 pictureOffsetX;
    f32 pictureOffsetY;
    f32 pictureOffsetZ;
    f32 pictureAngleX;
    f32 pictureAngleY;
    switch (action) {
    case 1:
        demoFovy = npc->interpolate(action, 16.0f, 9.0f, rate);
        demoAngleX = flt(toInt(npc->interpolate(action, (f32)sNpcZeldaDemoCameraStartAngleX, (f32)sNpcZeldaDemoCameraEndAngleX, rate)));
        demoAngleY = flt(toInt(npc->interpolate(action, (f32)sNpcZeldaDemoCameraStartAngleY, (f32)sNpcZeldaDemoCameraEndAngleY, rate)));
        demoDistance = npc->interpolate(action, 8.0f, 7.0f, rate);
        demoLevelDistance = npc->interpolate(action, 4.0f, 4.0f, rate);
        demoFactor = npc->interpolate(action, 0.5f, 0.5f, rate);
        demoIsReal = flt(toUInt(npc->interpolate(action, 0.0f, 0.0f, rate)));
        demoOffsetX = npc->interpolate(action, sNpcZeldaDemoCameraStartOffset.x, sNpcZeldaDemoCameraEndOffset.x, rate);
        demoOffsetY = npc->interpolate(action, sNpcZeldaDemoCameraStartOffset.y, sNpcZeldaDemoCameraEndOffset.y, rate);
        demoOffsetZ = npc->interpolate(action, sNpcZeldaDemoCameraStartOffset.z, sNpcZeldaDemoCameraEndOffset.z, rate);
        out->mFovy = demoFovy;
        out->mAtOffset.z = demoOffsetZ;
        (f32&)out->mAngleX = demoAngleX;
        (f32&)out->mAngleY = demoAngleY;
        out->mDistance = demoDistance;
        out->mStereoParam.mLevelDistance = demoLevelDistance;
        out->mStereoParam.mFactor = demoFactor;
        field<f32>(out, 0x18) = demoIsReal;
        out->mAtOffset.x = demoOffsetX;
        out->mAtOffset.y = demoOffsetY;
        field<s32>(out, 0x28) = (u16)0 | 0;
        return;
    case 5: case 6:
        triForceOffsetX = sNpcZeldaTriForceCameraOffset.x;
        triForceAngleX = flt(sNpcZeldaTriForceCameraAngleX);
        triForceAngleY = flt(sNpcZeldaTriForceCameraAngleY);
        triForceOffsetY = sNpcZeldaTriForceCameraOffset.y;
        triForceOffsetZ = sNpcZeldaTriForceCameraOffset.z;
        out->mFovy = 16.0f;
        out->mStereoParam.mFactor = 0.5f;
        frames = 0x3C0078;
        (f32&)out->mAngleX = triForceAngleX;
        (f32&)out->mAngleY = triForceAngleY;
        out->mDistance = 45.0f;
        out->mStereoParam.mLevelDistance = 4.0f;
        field<s32>(out, 0x18) = 0;
        out->mAtOffset.x = triForceOffsetX;
        out->mAtOffset.y = triForceOffsetY;
        out->mAtOffset.z = triForceOffsetZ;
        break;
    case 7:
        flashOffsetX = sNpcZeldaFlashCameraOffset.x;
        flashOffsetY = sNpcZeldaFlashCameraOffset.y;
        flashOffsetZ = sNpcZeldaFlashCameraOffset.z;
        flashAngleX = flt(sNpcZeldaFlashCameraAngleX);
        flashAngleY = flt(sNpcZeldaFlashCameraAngleY);
        out->mFovy = 16.0f;
        (f32&)out->mAngleX = flashAngleX;
        out->mStereoParam.mLevelDistance = 8.0f;
        out->mStereoParam.mFactor = 0.2f;
        (f32&)out->mAngleY = flashAngleY;
        out->mDistance = 12.0f;
        field<s32>(out, 0x18) = 0;
        out->mAtOffset.x = flashOffsetX;
        out->mAtOffset.y = flashOffsetY;
        frames = 0x78;
        out->mAtOffset.z = flashOffsetZ;
        break;
    case 8: case 9:
        bowFovy = npc->interpolate(action, 16.0f, 32.0f, rate);
        bowAngleX = flt(toInt(npc->interpolate(action, (f32)sNpcZeldaFlashCameraAngleX, (f32)sNpcZeldaBowCameraAngleX, rate)));
        bowAngleY = flt(toInt(npc->interpolate(action, (f32)sNpcZeldaFlashCameraAngleY, (f32)sNpcZeldaBowCameraAngleY, rate)));
        bowDistance = npc->interpolate(action, 12.0f, 8.0f, rate);
        bowLevelDistance = npc->interpolate(action, 8.0f, 11.0f, rate);
        bowFactor = npc->interpolate(action, 0.2f, 0.1f, rate);
        bowIsReal = flt(toUInt(npc->interpolate(action, 0.0f, 0.0f, rate)));
        bowOffsetX = npc->interpolate(action, sNpcZeldaFlashCameraOffset.x, sNpcZeldaBowCameraOffset.x, rate);
        bowOffsetY = npc->interpolate(action, sNpcZeldaFlashCameraOffset.y, sNpcZeldaBowCameraOffset.y, rate);
        bowOffsetZ = npc->interpolate(action, sNpcZeldaFlashCameraOffset.z, sNpcZeldaBowCameraOffset.z, rate);
        out->mFovy = bowFovy;
        frames = (u16)0 | 0x3C0000;
        out->mAtOffset.z = bowOffsetZ;
        (f32&)out->mAngleX = bowAngleX;
        (f32&)out->mAngleY = bowAngleY;
        out->mDistance = bowDistance;
        out->mStereoParam.mLevelDistance = bowLevelDistance;
        out->mStereoParam.mFactor = bowFactor;
        field<f32>(out, 0x18) = bowIsReal;
        out->mAtOffset.x = bowOffsetX;
        out->mAtOffset.y = bowOffsetY;
        break;
    case 10:
        pictureOffsetX = sNpcZeldaPictureCameraOffset.x;
        pictureOffsetY = sNpcZeldaPictureCameraOffset.y;
        pictureOffsetZ = sNpcZeldaPictureCameraOffset.z;
        pictureAngleX = flt(sNpcZeldaPictureCameraAngleX);
        pictureAngleY = flt(sNpcZeldaPictureCameraAngleY);
        out->mFovy = 16.0f;
        (f32&)out->mAngleX = pictureAngleX;
        frames = 0x5A0000 | (u16)0;
        (f32&)out->mAngleY = pictureAngleY;
        out->mDistance = 12.0f;
        out->mStereoParam.mLevelDistance = 4.0f;
        out->mStereoParam.mFactor = 0.5f;
        field<s32>(out, 0x18) = 0;
        out->mAtOffset.x = pictureOffsetX;
        out->mAtOffset.y = pictureOffsetY;
        out->mAtOffset.z = pictureOffsetZ;
        break;
    case 0: case 2: case 3: case 4: default:
        out->mFovy = 0.0f;
        out->mAngleX = 0;
        out->mAngleY = 0;
        out->mDistance = 0.0f;
        out->mStereoParam.mLevelDistance = 0.0f;
        out->mStereoParam.mFactor = 0.0f;
        field<s32>(out, 0x18) = 0;
        out->mAtOffset.x = 0.0f;
        out->mAtOffset.y = 0.0f;
        out->mAtOffset.z = 0.0f;
        field<s32>(out, 0x28) = 0;
        return;
    }
    field<s32>(out, 0x28) = frames;
}

void NpcZelda::playAnim(u8 anim, s32 blendFrames)
{
    if (mIsDemoShown == 1) {
        NpcBase* demoZelda = mDemoZelda;
        if (demoZelda) {
            s32 demoAnim = (u8)anim;
            if (demoAnim != 4) {
                if (demoAnim == 0xF) {
                    demoAnim = 5;
                } else {
                    if (demoAnim != 16) return;
                    demoAnim = 6;
                }
            }
            demoZelda->playAnim(demoAnim, -1);
            return;
        }
    }
    if (anim < 0xE) NpcBase::playAnim(anim, blendFrames);
}

bool NpcZelda::updateDemoCamera()
{
    CameraParam buffer;
    CameraParam param;
    CameraParam nextParam;
    CameraParam startParam;
    sead::Vector3f curve;
    f32 x;
    s32 timer;
    s32 actionTimer = mActionTimer;
    if (actionTimer == 0) {
        sSoundMgr->playBgm(sNpcZeldaBgmName, 0x3C);
        MainCamera* camera = sCameraMgr->mCamera;
        if (!camera) return true;
        NpcZelda::calcCameraParam(&startParam, this, 1, 0.0f);
        f32 angleX = flt(startParam.mAngleX);
        f32 angleY = flt(startParam.mAngleY);
        f32 distance = startParam.mDistance;
        f32 levelDistance = startParam.mStereoParam.mLevelDistance;
        f32 factor = startParam.mStereoParam.mFactor;
        f32 isReal = field<f32>(&startParam, 0x18);
        f32 atOffsetX = startParam.mAtOffset.x;
        param.mFovy = startParam.mFovy;
        (f32&)param.mAngleX = angleX;
        (f32&)param.mAngleY = angleY;
        param.mDistance = distance;
        param.mStereoParam.mLevelDistance = levelDistance;
        param.mStereoParam.mFactor = factor;
        field<f32>(&param, 0x18) = isReal;
        param.mAtOffset.x = atOffsetX;
        copy<3>(&param.mAtOffset.y, &startParam.mAtOffset.y);
        curve.x = -1.0f;
        curve.y = 0.0f;
        curve.z = -1.0f;
        camera->moveTo(&mCameraRequest, &mPosition, &param, 0, 0, &curve);
        timer = mActionTimer;
    } else {
        if (actionTimer - 0x100 == 0xE) playAnim(0xF, -1);
        if (mAnim == 0xF && isAnimEnd()) playAnim(16, -1);
        MainCamera* movingCamera = sCameraMgr->mCamera;
        if (!movingCamera) return true;
        sMapMgr->setFlag(3, 0, true);
        s32 time = mActionTimer - 0xB4;
        if (time < 0) time = 0;
        NpcZelda::calcCameraParam(&buffer, this, 1, ((f32)time - 0.0f) / 300.0f);
        f32 nextAngleX = flt(buffer.mAngleX);
        f32 nextAngleY = flt(buffer.mAngleY);
        f32 nextDistance = buffer.mDistance;
        f32 nextLevelDistance = buffer.mStereoParam.mLevelDistance;
        f32 nextFactor = buffer.mStereoParam.mFactor;
        f32 nextIsReal = field<f32>(&buffer, 0x18);
        f32 nextAtOffsetX = buffer.mAtOffset.x;
        nextParam.mFovy = buffer.mFovy;
        (f32&)nextParam.mAngleX = nextAngleX;
        (f32&)nextParam.mAngleY = nextAngleY;
        nextParam.mDistance = nextDistance;
        nextParam.mStereoParam.mLevelDistance = nextLevelDistance;
        nextParam.mStereoParam.mFactor = nextFactor;
        field<f32>(&nextParam, 0x18) = nextIsReal;
        nextParam.mAtOffset.x = nextAtOffsetX;
        copy<3>(&nextParam.mAtOffset.y, &buffer.mAtOffset.y);
        movingCamera->updateMove(&mCameraRequest, &mPosition, &nextParam);
        timer = mActionTimer;
        if ((u32)timer >= 0x1E0) return true;
    }
    mActionTimer = timer + 1;
    return false;
}

bool NpcZelda::startTriForceCamera()
{
    sead::Vector3f target;
    CameraParam param;
    sead::Vector3f curve;
    CameraParam waitParam;
    CameraParam newParam;
    s32 isDone;
    f32 x;
    if (mActionTimer == 0) {
        MainCamera* camera = sCameraMgr->mCamera;
        if (camera) {
            target = mPosition;
            ActorMgr* actorMgr = sActorMgr;
            ActorBase** slot = actorMgr->findNextActor(cActorId_ObjTriForce, actorMgr->mTable.mActors);
            ActorBase* triForce = *slot;
            if (triForce) target = triForce->mStartPosition;
            NpcZelda::calcCameraParam(&newParam, this, 5, 0.0f);
            f32 angleX = flt(newParam.mAngleX);
            f32 angleY = flt(newParam.mAngleY);
            f32 distance = newParam.mDistance;
            f32 levelDistance = newParam.mStereoParam.mLevelDistance;
            f32 factor = newParam.mStereoParam.mFactor;
            f32 isReal = field<f32>(&newParam, 0x18);
            f32 atOffsetX = newParam.mAtOffset.x;
            param.mFovy = newParam.mFovy;
            (f32&)param.mAngleX = angleX;
            (f32&)param.mAngleY = angleY;
            param.mDistance = distance;
            param.mStereoParam.mLevelDistance = levelDistance;
            param.mStereoParam.mFactor = factor;
            field<f32>(&param, 0x18) = isReal;
            param.mAtOffset.x = atOffsetX;
            copy<3>(&param.mAtOffset.y, &newParam.mAtOffset.y);
            curve.x = -1.0f;
            curve.y = 0.0f;
            curve.z = -1.0f;
            camera->moveTo(&mCameraRequest, &target, &param, param.mStartFrames, 0, &curve);
            mActionTimer++;
            return false;
        }
    } else {
        NpcZelda::calcCameraParam(&waitParam, this, 5, 0.0f);
        s32 nextTimer = mActionTimer + 1;
        mActionTimer = nextTimer;
        if (waitParam.mStartFrames > (u32)nextTimer) {
            isDone = 0;
            return isDone;
        }
    }
    isDone = 1;
    return isDone;
}

// Stops on her way when the player has stayed behind for 20 frames.
void NpcZelda::waitForPlayer()
{
    s32 buffer[13];
    Rail* rail = mRail;
    if (rail) {
        s32 ptrNum = rail->mPoints.mPtrNum;
        rail = (Rail*)(rail->mNumber + 1);
        if (ptrNum <= (s32)rail) {
            copy<3>((void*)((s32)buffer + 0x24), (void*)&sead::Vector3f::zero);
            Rail* walkRail = mRail;
            RailPoint** p = walkRail->mPoints.ptrs();
            s32 number = walkRail->mNumber;
            ((sead::Vector3f*)buffer)->setSub((p && (u32)walkRail->mPoints.mPtrNum > (u32)number ? p[number] : NULL)->mPosition, mPosition);
            copy<3>((void*)((s32)buffer + 0x24), buffer);
            ((sead::Vector3f*)((s32)buffer + 0x24))->normalize();
            ((sead::Vector3f*)((s32)buffer + 0x24))->setMul(*(sead::Vector3f*)((s32)buffer + 0x24), 5.0f);
            Rail* walkRail2 = mRail;
            RailPoint** walkPoints = walkRail2->mPoints.ptrs();
            s32 walkNumber = walkRail2->mNumber;
            ((sead::Vector3f*)buffer)->setSub((walkPoints && (u32)walkRail2->mPoints.mPtrNum > (u32)walkNumber ? walkPoints[walkNumber] : NULL)->mPosition, mPosition);
            f32 toPointX = field<f32>(buffer, 0x0);
            f32 toPointY = field<f32>(buffer, 0x4);
            f32 toPointZ = field<f32>(buffer, 0x8);
            ((sead::Vector3f*)((s32)buffer + 0x18))->setAdd(*Actor::getPlayerPosition(), *(sead::Vector3f*)((s32)buffer + 0x24));
            copy<3>((void*)((s32)buffer + 0xC), (void*)((s32)buffer + 0x18));
            ((sead::Vector3f*)((s32)buffer + 0x18))->setSub(*(sead::Vector3f*)((s32)buffer + 0xC), mPosition);
            rail = (Rail*)&mPlayerBehindTimer;
            if (!(toPointX * field<f32>(buffer, 0x18) + toPointY * field<f32>(buffer, 0x1C) + toPointZ * field<f32>(buffer, 0x20) < 0.0f)) {
                mPlayerBehindTimer = 0x14;
            } else {
                s32 playerBehindTimer = mPlayerBehindTimer;
                if (playerBehindTimer != 0) {
                    rail->mNumber = playerBehindTimer - 1;
                } else {
                    if ((u8)mStateMachine.mState == cState_Walk) changeState(0, 0);
                    mWaitDelay = 0x14;
                    turnToPlayer(0.02f, 59652324.0f, 238609296.0f);
                }
            }
        }
    }
}

bool NpcZelda::updatePictureFlash()
{
    CameraParam cameraParam;
    CameraParam buffer;
    sead::Vector3f vector;
    CameraParam newParam;
    sead::Vector3f curve;
    f32 x;
    ActorMgr* actorMgr = sActorMgr;
    s32 actionStep = mActionStep;
    if (actionStep == 0) {
        MainCamera* camera = sCameraMgr->mCamera;
        if (!camera) return true;
        vector = mPosition;
        ActorBase** slot = actorMgr->findNextActor(cActorId_ObjPictureZelda, actorMgr->mTable.mActors);
        ActorBase* picture = *slot;
        if (picture) vector = picture->mStartPosition;
        NpcZelda::calcCameraParam(&newParam, this, 7, 0.0f);
        s32 angleX = newParam.mAngleX;
        s32 angleY = newParam.mAngleY;
        f32 distance = newParam.mDistance;
        f32 levelDistance = newParam.mStereoParam.mLevelDistance;
        f32 factor = newParam.mStereoParam.mFactor;
        s32 v4 = field<s32>(&newParam, 0x18);
        f32 x9 = newParam.mAtOffset.x;
        buffer.mFovy = newParam.mFovy;
        buffer.mAngleX = angleX;
        buffer.mAngleY = angleY;
        buffer.mDistance = distance;
        buffer.mStereoParam.mLevelDistance = levelDistance;
        buffer.mStereoParam.mFactor = factor;
        field<s32>(&buffer, 0x18) = v4;
        buffer.mAtOffset.x = x9;
        copy<3>(&buffer.mAtOffset.y, &newParam.mAtOffset.y);
        curve.x = -1.0f;
        curve.y = 0.0f;
        curve.z = -1.0f;
        camera->moveTo(&mCameraRequest, &vector, &buffer, buffer.mStartFrames, 0, &curve);
    } else if (actionStep == 1) {
        NpcZelda::calcCameraParam(&cameraParam, this, 7, 0.0f);
        s32 waitTimer = mActionTimer + 1;
        mActionTimer = waitTimer;
        if ((u32)waitTimer < cameraParam.mStartFrames) return false;
    } else {
        if (actionStep != 2) {
            if (actionStep != 3) return false;
            ActorBase** slot4 = actorMgr->findNextActor(cActorId_ObjPictureZelda, actorMgr->mTable.mActors);
            ActorBase* picture4 = *slot4;
            ObjPictureZelda* talkingPicture = sead::DynamicCast<ObjPictureZelda>(picture4);
            if (!talkingPicture) return true;
            talkingPicture->startEventAction(1);
            return true;
        }
        if (mActionTimer == 0) {
            ActorBase** slot3 = actorMgr->findNextActor(cActorId_ObjPictureZelda, actorMgr->mTable.mActors);
            ActorBase* picture3 = *slot3;
            ObjPictureZelda* flashingPicture = sead::DynamicCast<ObjPictureZelda>(picture3);
            if (flashingPicture) flashingPicture->startEventAction(0);
            sMapMgr->setFlag(0xA, 0, true);
        }
        s32 flashTimer = mActionTimer + 1;
        mActionTimer = flashTimer;
        if ((u32)flashTimer < 0x78) return false;
    }
    mActionStep++;
    return false;
}

// The camera goes from the picture to the player, where the bow appears; it comes down to the player in three seconds.
bool NpcZelda::updateBowOfLight()
{
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    CameraParam cameraParam;
    sead::Vector3f toPlayer2;
    sead::Vector3f target2;
    sead::Vector3f offset2;
    sead::Vector3f param2;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f buffer;
    sead::Vector3f toPlayer;
    sead::Vector3f target;
    sead::Vector3f offset;
    CameraParam param;
    sead::Vector3f buffer2;
    ActorBase** slot3;
    ActorBase* bow3;
    ObjBowOfLight* newBow;
    s32 actionTimer;
    s32 nextStep;
    s32 time2;
    ActorMgr* actorMgr2;
    ActorBase** slot4;
    ActorBase* bow4;
    sead::Vector3f* playerPosition;
    ObjBowOfLight* movingBow;
    MainCamera* camera;
    ActorBase** slot5;
    ActorBase* bow5;
    ObjBowOfLight* lastBow;
    ActorBase** actors;
    s32 time;
    f32 rate;
    ActorBase** slot;
    ActorBase* picture;
    s32 angleX;
    s32 v5;
    f32 x21;
    s32 angleY;
    f32 distance;
    f32 levelDistance;
    f32 factor;
    f32 z;
    s32 v6;
    ActorMgr* actorMgr = sActorMgr;
    switch (mActionStep) {
    case 0:
        camera = sCameraMgr->mCamera;
        if (!camera) return true;
        target = mPosition;
        actors = actorMgr->mTable.mActors;
        time = mActionTimer;
        if (time < 0) time = 0;
        rate = ((f32)time - 0.0f) / 180.0f;
        slot = actorMgr->findNextActor(cActorId_ObjPictureZelda, actors);
        picture = *slot;
        if (picture) target = picture->mStartPosition;
        buffer2.setSub(*sPlayerMgr->mPlayerPosition, target);
        toPlayer = buffer2;
        buffer.setMul(toPlayer, rate);
        offset = buffer;
        target.setAdd(target, offset);
        NpcZelda::calcCameraParam(&cameraParam, this, 8, rate);
        angleX = cameraParam.mAngleX;
        angleY = cameraParam.mAngleY;
        distance = cameraParam.mDistance;
        levelDistance = cameraParam.mStereoParam.mLevelDistance;
        factor = cameraParam.mStereoParam.mFactor;
        v5 = field<s32>(&cameraParam, 0x18);
        x21 = cameraParam.mAtOffset.x;
        param.mFovy = cameraParam.mFovy;
        param.mAngleX = angleX;
        param.mAngleY = angleY;
        param.mDistance = distance;
        param.mStereoParam.mLevelDistance = levelDistance;
        param.mStereoParam.mFactor = factor;
        field<s32>(&param, 0x18) = v5;
        param.mAtOffset.x = x21;
        z = cameraParam.mAtOffset.z;
        v6 = field<s32>(&cameraParam, 0x28);
        param.mAtOffset.y = cameraParam.mAtOffset.y;
        param.mAtOffset.z = z;
        field<s32>(&param, 0x28) = v6;
        camera->updateMove(&mCameraRequest, &target, &param);
        actionTimer = mActionTimer;
        if ((u32)actionTimer < 0xB4) goto L67;
        mActionStep++;
        goto L67;
    case 1:
        slot3 = actorMgr->findNextActor(cActorId_ObjBowOfLight, actorMgr->mTable.mActors);
        bow3 = *slot3;
        newBow = sead::DynamicCast<ObjBowOfLight>(bow3);
        if (newBow) {
            target2.setAdd(*sPlayerMgr->mPlayerPosition, sNpcZeldaBowStartOffset);
            toPlayer2 = target2;
            newBow->appear(&toPlayer2);
        }
        mActionStep++;
        return false;
    case 2:
        actionTimer = mActionTimer;
        if ((u32)actionTimer < 0x3C) goto L67;
        nextStep = 3;
        break;
    case 3:
        time2 = mActionTimer;
        if (time2 < 0) time2 = 0;
        vector2 = mPosition;
        playerPosition = sPlayerMgr->mPlayerPosition;
        vector5.x = playerPosition->x;
        vector5.y = playerPosition->y;
        vector5.z = playerPosition->z;
        vector.setSub(sNpcZeldaBowEndOffset, sNpcZeldaBowStartOffset);
        offset2 = vector;
        vector4.setMul(offset2, interpolate(8, 0.0f, 1.0f, ((f32)time2 - 0.0f) / 180.0f));
        vector3 = vector4;
        vector6.setAdd(sNpcZeldaBowStartOffset, vector3);
        param2 = vector6;
        vector5.setAdd(vector5, param2);
        actorMgr2 = sActorMgr;
        slot4 = actorMgr2->findNextActor(cActorId_ObjBowOfLight, actorMgr2->mTable.mActors);
        bow4 = *slot4;
        movingBow = sead::DynamicCast<ObjBowOfLight>(bow4);
        if (movingBow) movingBow->setPosition(&vector5);
        actionTimer = mActionTimer;
        if ((u32)actionTimer < 0xB4) goto L67;
        nextStep = mActionStep + 1;
        break;
    case 4:
        mActionStep = 5;
        mActionTimer++;
        return false;
    case 5:
        slot5 = actorMgr->findNextActor(cActorId_ObjBowOfLight, actorMgr->mTable.mActors);
        bow5 = *slot5;
        lastBow = sead::DynamicCast<ObjBowOfLight>(bow5);
        if (!lastBow) return true;
        lastBow->hide();
        return true;
    default:
        return false;
    }
    mActionStep = nextStep;
L67:;
    mActionTimer = actionTimer + 1;
    return false;
}

bool NpcZelda::updatePictureRevert()
{
    CameraParam param2;
    CameraParam param;
    s32 actionStep = mActionStep;
    if (actionStep != 0) {
        if (actionStep == 1) {
            ActorMgr* actorMgr2 = sActorMgr;
            ActorBase** slot2 = actorMgr2->findNextActor(cActorId_ObjPictureZelda, actorMgr2->mTable.mActors);
            ActorBase* actor2 = *slot2;
            ObjPictureZelda* shownPicture = sead::DynamicCast<ObjPictureZelda>(actor2);
            if (shownPicture) shownPicture->startEventAction(3);
            MainCamera* camera = sCameraMgr->mCamera;
            if (!camera) return true;
            NpcZelda::calcCameraParam(&param, this, 9, 1.0f);
            camera->CameraBase::release(&mCameraRequest, param.mEndFrames, 0);
        } else {
            if (actionStep != 2) {
                if (actionStep != 3) return false;
                return true;
            }
            mActionTimer++;
            NpcZelda::calcCameraParam(&param2, this, 9, 1.0f);
            if ((u32)mActionTimer < param2.mEndFrames) return false;
        }
        mActionStep++;
        return false;
    }
    if (mActionTimer == 0) {
        sMapMgr->setFlag(0xA, 0, false);
        ActorMgr* actorMgr = sActorMgr;
        ActorBase** slot = actorMgr->findNextActor(cActorId_ObjPictureZelda, actorMgr->mTable.mActors);
        ActorBase* actor = *slot;
        ObjPictureZelda* picture = sead::DynamicCast<ObjPictureZelda>(actor);
        if (picture) picture->startEventAction(2);
    }
    s32 actionTimer = mActionTimer;
    if ((u32)actionTimer > 0x78) mActionStep++;
    mActionTimer = actionTimer + 1;
    return false;
}

bool NpcZelda::updatePictureCamera()
{
    sead::Vector3f target;
    CameraParam param;
    CameraParam newParam;
    sead::Vector3f curve;
    s32 nextStep;
    MainCamera* camera;
    ActorBase** slot;
    f32 x;
    ActorBase* picture;
    ActorMgr* actorMgr;
    f32 angleX;
    f32 angleY;
    f32 distance;
    f32 levelDistance;
    f32 factor;
    f32 isReal;
    f32 atOffsetX;
    s32 waitTimer;
    MainCamera* returnCamera;
    s32 releaseTimer;
    CameraMgr* cameraMgr = sCameraMgr;
    switch (mActionStep) {
    case 0:
        camera = cameraMgr->mCamera;
        if (!camera) return true;
        target = mPosition;
        actorMgr = sActorMgr;
        slot = actorMgr->findNextActor(cActorId_ObjPictureZelda, actorMgr->mTable.mActors);
        picture = *slot;
        if (picture) target = picture->mStartPosition;
        NpcZelda::calcCameraParam(&newParam, this, 0xA, 0.0f);
        angleX = flt(newParam.mAngleX);
        angleY = flt(newParam.mAngleY);
        distance = newParam.mDistance;
        levelDistance = newParam.mStereoParam.mLevelDistance;
        factor = newParam.mStereoParam.mFactor;
        isReal = field<f32>(&newParam, 0x18);
        atOffsetX = newParam.mAtOffset.x;
        param.mFovy = newParam.mFovy;
        (f32&)param.mAngleX = angleX;
        (f32&)param.mAngleY = angleY;
        param.mDistance = distance;
        param.mStereoParam.mLevelDistance = levelDistance;
        param.mStereoParam.mFactor = factor;
        field<f32>(&param, 0x18) = isReal;
        param.mAtOffset.x = atOffsetX;
        copy<3>(&param.mAtOffset.y, &newParam.mAtOffset.y);
        curve.x = -1.0f;
        curve.y = 0.0f;
        curve.z = -1.0f;
        camera->moveTo(&mCameraRequest, &target, &param, 0, 0, &curve);
        mActionTimer = 0;
        mActionStep++;
        return false;
    case 1:
        waitTimer = mActionTimer + 1;
        mActionTimer = waitTimer;
        if ((u32)waitTimer < 0xB4) return false;
        nextStep = 2;
        break;
    case 2:
        returnCamera = cameraMgr->mCamera;
        if (!returnCamera) return true;
        returnCamera->CameraBase::release(&mCameraRequest, 0x5A, 0);
        mActionTimer = 0;
        mActionStep++;
        return false;
    case 3:
        releaseTimer = mActionTimer + 1;
        mActionTimer = releaseTimer;
        if ((u32)releaseTimer < 0x5A) return false;
        nextStep = 4;
        break;
    case 4:
        return true;
    default:
        return false;
    }
    mActionStep = nextStep;
    return false;
}

f32 NpcZelda::interpolate(s32 action, f32 from, f32 to, f32 rate)
{
    f32 startSlope = 0.0f;
    switch (action) {
    case 1:
        startSlope = 1.5f;
        break;
    case 8: case 9:
        return from + (to - from) * rate;
    case 0: case 2: case 3: case 4: case 5: case 6: case 7: default:
        break;
    }
    f32 t = rate / 1.0f;
    f32 tCurve = t * t - t;
    f32 tBlend = t * t - tCurve * t * 2.0f;
    f32 eased = (0.0f - tBlend * 0.0f + tBlend * 1.0f + (tCurve * t - tCurve) * startSlope + tCurve * t * 0.0f) / 1.0f;
    f32 easedCurve = eased * eased - eased;
    f32 easedBlend = eased * eased - easedCurve * eased * 2.0f;
    return from - easedBlend * from + easedBlend * to + (easedCurve * eased - easedCurve) * 0.0f + easedCurve * eased * 0.0f;
}

void NpcZelda::showDemo(bool isShown)
{
    f32 x;
    NpcBase* demoZelda = mDemoZelda;
    NpcBase* wanted = (NpcBase*)isShown;
    s32 isSame = 1;
    if ((u32)(s32)wanted == (u32)isSame) {
        wanted = demoZelda;
        isSame = 0;
    }
    if ((u32)(s32)wanted == (u32)isSame) return;
    mIsDemoShown = isShown;
    if (demoZelda) {
        f32 y = mPosition.y;
        f32 z = mPosition.z;
        demoZelda->mPrevPosition.x = mPosition.x;
        demoZelda->mPrevPosition.y = y;
        demoZelda->mPrevPosition.z = z;
        demoZelda->mPosition = mPosition;
        NpcBase* demo = mDemoZelda;
        if (mIsDemoShown == 1) {
            demo->show(true);
        } else {
            demo->hide();
        }
    }
    if (!mIsDemoShown) {
        show(true);
        return;
    }
    hide();
}

NpcZelda::NpcZelda(ActorParam* a1)
    : NpcZeldaStateBase(a1, 0, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1})), mColorFade(3), mCameraRequest(0)
{
    mPrevActionStep = 0xF;
    mActionStep = 0;
    mActionTimer = 0;
    unk998 = 0;
    mDemoZelda = NULL;
    mIsDemoShown = false;
    mPlayerBehindTimer = 0;
    mSavedLookTurnMax = 0;
    mSavedLookTurnMin = 0;
    initAnim(0xE, 0xC, "\203\133\203\213\203\137" /* ゼルダ */, &sNpcZeldaAnimTable[0]);
    if ((u16)a1->mArgs[1] == 1) {
        mWaitAnim = 5;
        mTalkAnim = 6;
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcZelda::enterWait, &NpcZelda::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcZelda::enterWalk, &NpcZelda::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcZelda::enterEvent, &NpcZelda::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcZelda::enterEventEnd, &NpcZelda::executeEventEnd, &NpcZelda::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcZelda::enterHide, &NpcZelda::executeHide, &NpcZelda::exitHide);
    changeState(mFirstState, 0);
    setParam(&sNpcZeldaParam);
    updateModel();
}

NpcZelda::~NpcZelda()
{

}
