#include "Scene/TaskStaffrollStates.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/CameraRequest.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Field/MapField.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightTables.hpp"
#include "Gfx/NameTree.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Layout/StaffCreditMgrDestructor.hpp"
#include "Library/ThreadStart.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Save/FileOutputStream.hpp"
#include "Save/SaveFileLocation.hpp"
#include "Save/SaveMgrFile.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StaffrollPicture.hpp"
#include "Scene/StaffrollStage.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskCreators.hpp"
#include "Scene/TaskFileSelect.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Scene/TaskStaffroll.hpp"
#include "Scene/TaskStaffrollParts.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

void TaskStaffroll::executeFadein()
{
    bool isFadeHidden = sStaffCreditMgr->isFadeHidden();
    if (isFadeHidden) {
        sStaffCreditMgr->startStaffCredit();
        StaffrollPicture* picture = mPicture;
        s8 state = picture->mStateMachine.mState;
        if (state != -1) {
            StateMachine<StaffrollPicture>::Exit* exit = picture->mStateMachine.mExit;
            if (field<s32>(exit, state * 8) == 0) {
                s32 exitAdjust = field<s32>(exit, state * 8 + 0x4);
                if ((exitAdjust & 1) == 0 || exitAdjust == 0) goto L25;
            }
            (picture->mStateMachine.mOwner->*exit[state])(3);
        }
    L25:;
        EventPlayer* events = picture->mStateMachine.mEvents;
        s32 state2 = (u8)picture->mStateMachine.mState;
        picture->mStateMachine.mState = 3;
        picture->mStateMachine.mTimer = 0;
        picture->mStateMachine.mPrevState = state2;
        if (events) {
            const char* stateName = ((u32)field<s32>(picture, 0x18) > 3 ? (sead::SafeString*)(field<s32>(picture, 0x1C) + 0x6C) : (sead::SafeString*)field<s32>(picture, 0x1C))->cstr();
            picture->mStateMachine.mEvents->start(stateName);
        }
        s8 state3 = picture->mStateMachine.mState;
        StateMachine<StaffrollPicture>::Enter* enter = picture->mStateMachine.mEnter;
        if (field<s32>(enter, state3 * 8) == 0) {
            s32 enterAdjust = field<s32>(enter, state3 * 8 + 0x4);
            if ((enterAdjust & 1) == 0 || enterAdjust == 0) goto L54;
        }
        (picture->mStateMachine.mOwner->*enter[state3])();
    L54:;
        mPicture->setPictureFrame(sStaffrollStages[1].mPictureFrame);
        mStateMachine.change(cState_Picture);
    }
}

void TaskStaffroll::startCameraAnim()
{
    f32 x;
    ActorBase* mapFieldActor;
    mCameraAnimPlayer->mIsPaused = true;
    mCameraAnimPlayer->stop();
    s32 stageIndex = mStageIndex;
    StaffrollStage* staffrollStage = &sStaffrollStages[stageIndex];
    if (*staffrollStage->mCameraAnimName.mStringTop != 0) {
        H3dResource* h3dResource = mCameraAnimResource->mH3dResource;
        const char* animName = staffrollStage->mCameraAnimName.cstr();
        H3dCamera*** cameras = &h3dResource->mContents->mCameras;
        s32 animIndex = ((NameTree*)&cameras[1])->find(animName, getStringLength(animName));
        if (animIndex - 0xFF00 != 0xFF) {
            CameraAnimPlayer* cameraAnimPlayer = mCameraAnimPlayer;
            cameraAnimPlayer->mAnimation = NULL;
            cameraAnimPlayer->mRequest.~CameraRequest();
            cameraAnimPlayer->mParam.mStereoParam.mLevelDistance = 4.0f;
            cameraAnimPlayer->mParam.mStereoParam.mFactor = 0.5f;
            field<s32>(cameraAnimPlayer, 0x24) = 0;
            cameraAnimPlayer->mBaseView[0] = 0.0f;
            cameraAnimPlayer->mBaseView[1] = 0.0f;
            cameraAnimPlayer->mBaseView[2] = 0.0f;
            cameraAnimPlayer->mBaseView[3] = 0.0f;
            cameraAnimPlayer->mBasePosition.x = 0.0f;
            cameraAnimPlayer->mBasePosition.y = 0.0f;
            cameraAnimPlayer->mBasePosition.z = 0.0f;
            cameraAnimPlayer->mAt.x = 0.0f;
            cameraAnimPlayer->mAt.y = 0.0f;
            cameraAnimPlayer->mAt.z = 0.0f;
            cameraAnimPlayer->mUp.x = 0.0f;
            cameraAnimPlayer->mUp.y = 0.0f;
            cameraAnimPlayer->mUp.z = 0.0f;
            cameraAnimPlayer->mOffset.x = 0.0f;
            cameraAnimPlayer->mOffset.y = 0.0f;
            cameraAnimPlayer->mOffset.z = 0.0f;
            cameraAnimPlayer->mBaseProjection[0] = 0.0f;
            cameraAnimPlayer->mBaseProjection[1] = 0.0f;
            cameraAnimPlayer->mBaseProjection[2] = 0.0f;
            cameraAnimPlayer->mBaseProjection[3] = 0.0f;
            cameraAnimPlayer->mSteepness = 1.0f;
            cameraAnimPlayer->mFrame = 0.0f;
            cameraAnimPlayer->mSpeed = 1.0f;
            cameraAnimPlayer->mIsPaused = true;
            mCameraAnimPlayer->setAnimation(animIndex, mCameraAnimResource);
            s32 stageIndex2 = mStageIndex;
            CameraAnimPlayer* cameraAnimPlayer2 = mCameraAnimPlayer;
            cameraAnimPlayer2->mParam.mStereoParam.mLevelDistance = sStaffrollStages[stageIndex2].mLevelDistance;
            cameraAnimPlayer2->mParam.mStereoParam.mFactor = 0.5f;
            field<s32>(cameraAnimPlayer2, 0x24) = 0;
            mCameraAnimPlayer->mSpeed = 1.0f;
            mCameraAnimPlayer->updateParam();
            sWorldRenderer->mCanUseCullingThread = false;
            CameraAnimPlayer* cameraAnimPlayer3 = mCameraAnimPlayer;
            cameraAnimPlayer3->mOffset = sead::Vector3f::zero;
            ActorMgr* sActorMgr2 = sActorMgr;
            ActorBase** mapField = sActorMgr2->findNextActor(cActorId_MapField, sActorMgr2->mTable.mActors);
            ActorBase** end = sActorMgr2->mTable.mEnd;
            if (mapField != end) {
                for (;;) {
                    mapFieldActor = *mapField;
                    if (mapFieldActor) {
                        mapFieldActor = sead::DynamicCast<MapField>(mapFieldActor);
                        if (field<u8>(mapFieldActor, 0x564) == 0) break;
                    }
                    ActorBase** nextMapField = sActorMgr2->findNextActor(cActorId_MapField, &mapField[1]);
                    mapField = nextMapField;
                    if (nextMapField == end) return;
                }
                CameraAnimPlayer* cameraAnimPlayer4 = mCameraAnimPlayer;
                cameraAnimPlayer4->mOffset.x = field<f32>(mapFieldActor, 0x3D0);
                cameraAnimPlayer4->mOffset.y = field<f32>(mapFieldActor, 0x3D4);
                cameraAnimPlayer4->mOffset.z = field<f32>(mapFieldActor, 0x3D8);
            }
        }
    }
}

void TaskStaffroll::executeEndWait()
{
    if ((s32)((s32)mStateMachine.mTimer - 0x100) == 0x3B) sStaffCreditMgr->closeStaffCredit();
    if (sStaffCreditMgr->isStaffCreditClosed()) mStateMachine.change(cState_End);
}

void TaskStaffroll::executeFadeout()
{
    if (sStaffCreditMgr->isFadeShown()) mStateMachine.change(cState_Copyright);
}

void TaskStaffroll::enterEnd()
{
    SaveFile* file = sSaveMgr->mFile;
    StageLocation& location = sSceneMgr->mStartLocation;
    location.mCourse = cCourse_FieldLight;
    location.mStage = file != NULL && file->mPlayerInfo.mIsHardMode ? 43 : 40;
    location.mEntrance = 0;
    location.mHasEntrance = true;

    sead::TaskClassId scene;
    scene.mType = 2;
    scene.mFactory = (s32)&createTaskMainGame;
    sSceneMgr->requestScene(scene, cFaderKind_SimpleBlack);
}

void TaskStaffroll::executePicture()
{
    StaffrollPicture* picture = mPicture;
    s8 state = picture->mStateMachine.mState;
    if (picture->mIsLast && state == 2) {
        mStateMachine.change(cState_FadeoutWait);
    } else {
        if (state == 3) {
            bool isFadedOut = picture->mHasTurnedToBack;
            if (isFadedOut) {
                s32 stageIndex2 = mStageIndex;
                mStageIndex = stageIndex2 + 1;
                if (stageIndex2 + 1 >= 0xC) goto L52;
                StaffrollStage* staffrollStage = &sStaffrollStages[stageIndex2 + 1];
                f32 stage = flt(staffrollStage->mStage);
                field<s32>(this, 0xBC) = isFadedOut & ~0xFF | staffrollStage->mCourse;
                (f32&)mStageLocation.mStage = stage;
                field<s32>(this, 0xC4) = (u32)stageIndex2 >> 16 << 16 & ~0xFF0000 | 0x3F | 0x10000 & 0xFF0000;
                if (stageIndex2 + 2 < 0xC) mPicture->setPictureFrame(field<f32>(staffrollStage, 0x24));
                mNeedsStageChange = true;
                if (stageIndex2 + 1 != 0xB) goto L52;
                mPicture->mIsLast = true;
                goto L52;
            }
        }
        if (state == 3 && !picture->mIsNextReady && (s32)picture->mStateMachine.mTimer > 0xF && !sStageMgr->mIsStageLoading) {
            picture->mIsNextReady = true;
            startCameraAnim();
            s32 stageIndex = mStageIndex;
            sPlayerMgr->setPlayerShown(sStaffrollStages[stageIndex].mIsPlayerVisible ? 1 : 0);
            sPlayerMgr->clearItemSlots();
        }
    L52:;
        if ((u8)mPicture->mStateMachine.mState == cState_Fadeout) mCameraAnimPlayer->mIsPaused = false;
    }
}

void TaskStaffroll::enterWait()
{
    s32 tickHigh;
    s32 tickLow = svc<0x28, 0x0>(tickHigh);
    field<s32>(this, 0x140) = tickLow;
    field<s32>(this, 0x144) = tickHigh;
    unk148 = 0;
    sSoundMgr->prepareBgm(sStaffrollBgmName);
    sStaffCreditMgr->showStaffCredit();
}

void TaskStaffroll::executeCopyright()
{
    if ((s32)mStateMachine.mTimer == 0x14) {
        sStaffCreditMgr->startRights();
        mStateMachine.change(cState_EndWait);
    }
}

void TaskStaffroll::enterFadein()
{
    sStaffCreditMgr->closeFade();
}

void TaskStaffroll::executeFadeoutWait()
{
    if ((s32)mStateMachine.mTimer >= 0x32C && sStaffCreditMgr->areNamesDone()) mStateMachine.change(cState_Fadeout);
}

void TaskStaffroll::enterFadeout()
{
    sStaffCreditMgr->setFadeRate(0.3f);
    sStaffCreditMgr->fadeIn();
}

void TaskStaffroll::enterPicture()
{

}

void TaskStaffroll::onEventCalc(Event* event)
{
    if (mNeedsStageChange && sStageMgr->requestChange(&mStageLocation, cFaderKind_None, false)) mNeedsStageChange = false;
}
