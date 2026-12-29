#include "Event/AreaEventTalkEpilogue.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Object/ObjGtEvSwordB.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Camera/CameraBase.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/AreaEventTalk.hpp"
#include "Event/AreaEventTalkEpilogueBranchDelegate.hpp"
#include "Event/AreaEventTalkEpilogueEventDelegate.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_FlowNode.hpp"
#include "Field/Course.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/InterpolateHermite.hpp"
#include "Math/Vector.hpp"
#include "Menu/Epilogue.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgr.hpp"
#include "Raw.hpp"
#include "Scene/ColorFadeColor.hpp"
#include "Scene/FaderBase.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/SimpleFader.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskCreators.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Container.hpp"
#include "System/FramebufferState.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

extern u8 data_006D3A06[];

void AreaEventTalkEpilogue::calc()
{
    AreaEventTalk::calc();
}

void ObjGtEvSwordB::startScaleUp(s32 frames)
{
    AnimRequest request;
    f32 x;
    mModel->setVisible(true);
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mTrackNum = 1;
    request.mBlendFrames = 0;
    request.mKeepsPrevMoving = false;
    request.mTrackBuffer[0].mAnim = 2;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&request);
    mScaleTimer.mDuration = frames;
    if (frames == 0) {
        mScaleTimer.mRate = 0.0f;
    } else {
        mScaleTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mScaleTimer.mTime = 0;
    mScale.x = 1.0f;
    mScale.y = 1.0f;
    mScale.z = 1.0f;
    mModelScale = 1.0f;
    mStateMachine.change(cState_ScaleUp);
}

void PlayerMgr::clearHeldItem()
{
    mStateMgr->clearHeldItem();
}

void PlayerMgr::startSwordReplace(bool holdsSword)
{
    mStateMgr->startSwordReplace(holdsSword);
}

void AreaEventTalkEpilogue::init()
{
    mSwordPlacementId = mLinks[0];
}

bool AreaEventTalkEpilogue::updateSwordReplace()
{
    s32 waitFrames;
    f32 waitRate;
    u8 swordStep = mSwordStep;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (swordStep == 0) {
        sPlayerMgr2->startSwordReplace(false);
        mSwordStep = 1;
    } else if (swordStep == 1) {
        if ((s32)((s32)mSwordTimer.mTime - 0x100) == 0x5E) {
            sPlayerMgr2->setItemLevel(0, 0);
            sPlayerMgr->setItemLevel(0x24, 0);
            sPlayerMgr->clearHeldItem();
            ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(mSwordPlacementId, 0);
            if (actorBase) {
                ObjGtEvSwordB* objGtEvSwordB = sead::DynamicCast<ObjGtEvSwordB>(actorBase);
                objGtEvSwordB->startScaleUp(0x1C2);
            }
        }
        if ((s32)mSwordTimer.mTime == 0x2BC) sMapMgr->setFlag(3, 0, true);
        u32 time = mSwordTimer.mTime;
        if (time >= mSwordTimer.mDuration) {
            if (!mIsWithNpcs) {
                waitFrames = 0x4E2;
                waitRate = 0.0008f;
            } else {
                waitFrames = 0x258;
                waitRate = 0.0016666667f;
            }
            mWaitTimer.mDuration = waitFrames;
            mWaitTimer.mRate = waitRate;
            mWaitTimer.mTime = 0;
            return true;
        }
        mSwordTimer.mTime = (s32)time + 1;
    }
    return false;
}

s32 AreaEventTalkEpilogue::checkBranch(s32 branchNum, s32 branch)
{
    return 0;
}

void AreaEventTalkEpilogue::onEventCalc(Event* event)
{
    if (isFlagOn(0)) {
        if (!mHasCameraStarted) {
            MainCamera* camera = sCameraMgr->mCamera;
            if (camera != NULL) {
                CameraParam cameraParam = sCameraParams[40];
                sead::Vector3f limit = { -1.0f, 0.0f, -1.0f };
                camera->moveTo(&mCameraRequest, &mCameraStart, &cameraParam, 0, 0, &limit);
            }
            mHasCameraStarted = true;
        }
        AreaEventTalk::onEventCalc(event);
        mAreaTalkEvent.addActiveActor(sActorMgr->mTable.findByPlacementId(mSwordPlacementId, 0)->mId);
    }
    if (mIsPlayRecordWanted) {
        SimpleFader* fader = (SimpleFader*)sead::DynamicCast<FaderBase>(sFaderMgr->startFader(cFaderKind_SimpleBlack));
        if (fader != NULL) {
            fader->setFrames(0xF0, 1, 1);
            sead::TaskClassId scene;
            scene.mType = 2;
            scene.mFactory = (s32)&createTaskPlayRecord;
            sSceneMgr->requestScene(scene, cFaderKind_Loading);
            mIsPlayRecordWanted = false;
            fader->resetFrames();
        }
    }
}

bool AreaEventTalkEpilogue::handleEvent(s32 event)
{
    if (!mIsWithNpcs) return handleEventAlone(event);
    return handleEventWithNpcs(event);
}

bool AreaEventTalkEpilogue::handleEventAlone(s32 event)
{
    MainCamera* camera;
    u32 time;
    u32 time2;
    s32 newTime;
    u32 time3;
    bool isOver;
    MenuMgr* sMenuMgr2 = sMenuMgr;
    switch (event) {
    case 0:
        if (mFade.mOutFrames != 0) return false;
        sPlayerMgr->clearItemSlots();
        return true;
    case 1:
        interpolateHermite(&mCameraTarget, &mCameraStart, &mCameraEnd, (f32)(u32)mCameraTimer.mTime, 0.0f, 0.0f, 240.0f, 0.0f);
        camera = sCameraMgr->mCamera;
        if (camera) camera->updateMove(&mCameraRequest, &mCameraTarget, &sCameraParams[40]);
        time = mCameraTimer.mTime;
        if (time >= mCameraTimer.mDuration) return true;
        mCameraTimer.mTime = (s32)time + 1;
        return false;
    case 2:
        return updateSwordReplace();
    case 3:
        if ((s32)mWaitTimer.mTime == 0x320) sMapMgr->setFlag(2, 0, true);
        time2 = mWaitTimer.mTime;
        if (time2 >= mWaitTimer.mDuration) return true;
        newTime = (s32)time2 + 1;
        break;
    case 4:
        time3 = mWaitTimer.mTime;
        if (time3 >= mWaitTimer.mDuration) {
            sMenuMgr2->showEpilogue();
            return true;
        }
        newTime = (s32)time3 + 1;
        break;
    case 5:
        isOver = sMenuMgr2->isEpilogueOver();
        if (!isOver) return isOver;
        mIsPlayRecordWanted = true;
        return true;
    case 6:
        return false;
    default:
        return true;
    }
    mWaitTimer.mTime = newTime;
    return false;
}

bool AreaEventTalkEpilogue::handleEventWithNpcs(s32 event)
{
    void* rail;
    s32 railPoint;
    MainCamera* camera2;
    u32 time;
    u32 time2;
    ActorMgr* sActorMgr2;
    ActorBase** actors;
    MainCamera* camera4;
    MainCamera* camera5;
    MainCamera* camera6;
    bool isOver;
    MainCamera* camera7;
    MainCamera* camera;
    f32 x;
    s32 railIndex;
    MapMgr* sMapMgr2;
    bool hasRails;
    CameraMgr* sCameraMgr2 = sCameraMgr;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    switch (event) {
    case 0:
        if (mFade.mOutFrames != 0) return false;
        sPlayerMgr2->clearItemSlots();
        return true;
    case 1:
        interpolateHermite(&mCameraTarget, &mCameraStart, &mCameraEnd, (f32)(u32)mCameraTimer.mTime, 0.0f, 0.0f, 240.0f, 0.0f);
        camera = sCameraMgr->mCamera;
        if (camera) camera->updateMove(&mCameraRequest, &mCameraTarget, &sCameraParams[40]);
        time = mCameraTimer.mTime;
        if (time >= mCameraTimer.mDuration) {
            sMapMgr->setFlag(2, 0, true);
            return true;
        }
        break;
    case 2:
        return updateSwordReplace();
    case 3:
        time2 = mWaitTimer.mTime;
        if (time2 < mWaitTimer.mDuration) goto L52;
        railIndex = mRailIndex;
        if (railIndex < 0) return false;
        sMapMgr2 = sMapMgr;
        hasRails = sMapMgr2->hasRails();
        if ((hasRails ^ 1) == 0) {
            sead::PtrArrayImpl* rails = sMapMgr2->getRails();
            if ((u32)rails->mPtrNum > (u32)railIndex) {
                rail = rails->mPtrs[railIndex];
                goto L67;
            }
        }
        rail = NULL;
    L67:;
        mCameraStart = mCameraTarget;
        railPoint = field<s32>(rail, 0x28);
        if (railPoint != 0) railPoint = (u32)field<s32>(rail, 0x20) > 2 ? field<s32>(railPoint, 0x8) : 0;
        mCameraEnd.x = field<f32>(railPoint, 0x18);
        mCameraEnd.y = field<f32>(railPoint, 0x1C);
        mCameraEnd.z = field<f32>(railPoint, 0x20);
        mCameraTimer.mDuration = 0xF0;
        mCameraTimer.mRate = 0.004166667f;
        mCameraTimer.mTime = 0;
        return true;
    case 4:
        interpolateHermite(&mCameraTarget, &mCameraStart, &mCameraEnd, (f32)(u32)mCameraTimer.mTime, 0.0f, 0.0f, 240.0f, 0.0f);
        camera2 = sCameraMgr->mCamera;
        if (camera2) camera2->updateMove(&mCameraRequest, &mCameraTarget, &sCameraParams[40]);
        time = mCameraTimer.mTime;
        if (time >= mCameraTimer.mDuration) {
            sead::Vector3f* playerVelocity = sPlayerMgr->mPlayerVelocity;
            if (playerVelocity->x != 0.0f || playerVelocity->z != 0.0f) return false;
            mWaitTimer.mDuration = 0x78;
            mWaitTimer.mRate = 0.008333334f;
            mWaitTimer.mTime = 0;
            AreaEventTalkEpilogue::prepareNpcs();
            return true;
        }
        break;
    case 5:
        time2 = mWaitTimer.mTime;
        if (mWaitTimer.mDuration > time2) goto L52;
        sActorMgr2 = sActorMgr;
        actors = sActorMgr2->mTable.mActors;
        if (sActorMgr2->mTable.mEnd != actors) {
            do {
                ActorBase* actors2 = *actors;
                if (actors2 && !actors2->mIsDead) {
                    ActorBase* npc = (ActorBase*)actors2->checkDerivedRuntimeTypeInfo(NpcBase::getRuntimeTypeInfoStatic());
                    if (npc) npc = actors2;
                    if (npc) {
                        MainCamera* camera3 = sCameraMgr->mCamera;
                        if (camera3) ((NpcBase*)npc)->lookAt(&camera3->mPosition);
                    }
                }
                actors = &actors[1];
            } while (sActorMgr->mTable.mEnd != actors);
        }
        camera4 = sCameraMgr->mCamera;
        if (camera4) sPlayerMgr->requestLookAt(&camera4->mPosition, 3, 0.015f);
        mWaitTimer.mDuration = 0xF0;
        mWaitTimer.mRate = 0.004166667f;
        mWaitTimer.mTime = 0;
        return true;
    case 6:
        camera5 = sCameraMgr2->mCamera;
        if (camera5) sPlayerMgr2->requestLookAt(&camera5->mPosition, 3, 0.015f);
        time2 = mWaitTimer.mTime;
        if (time2 < mWaitTimer.mDuration) goto L52;
        sMenuMgr->showEpilogue();
        return true;
    case 7:
        camera6 = sCameraMgr2->mCamera;
        if (camera6) sPlayerMgr2->requestLookAt(&camera6->mPosition, 3, 0.015f);
        isOver = sMenuMgr->isEpilogueOver();
        if (!isOver) return isOver;
        mIsPlayRecordWanted = true;
        return true;
    case 8:
        camera7 = sCameraMgr2->mCamera;
        if (!camera7) return false;
        sPlayerMgr2->requestLookAt(&camera7->mPosition, 3, 0.015f);
        return false;
    default:
        return true;
    }
    mCameraTimer.mTime = (s32)time + 1;
    return false;
L52:;
    mWaitTimer.mTime = (s32)time2 + 1;
    return false;
}

// Before they look at the camera: their heads turn slower, and what they hold is hidden.
void AreaEventTalkEpilogue::prepareNpcs()
{
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** actors = sActorMgr2->mTable.mActors;
    if (sActorMgr2->mTable.mEnd != actors) {
        do {
            ActorBase* actor = *actors;
            if (actor && !actor->mIsDead) {
                actor = sead::DynamicCast<NpcBase>(actor);
                if (actor) {
                    ActorModel* subModel = (ActorModel*)field<s32>(actor, 0x7A4);
                    field<s32>(actor, 0x8C8) = (s32)data_006D3A06;
                    field<s32>(actor, 0x8C4) = 0x5B05B0;
                    field<u8>(actor, 0x919) = 1;
                    if (subModel) subModel->setVisible(false);
                }
            }
            actors = &actors[1];
        } while (sActorMgr->mTable.mEnd != actors);
    }
}

static RailPoint* pointOf(const Rail* rail, s32 index)
{
    return rail->mPoints.mPtrs != NULL ? rail->mPoints.at(index) : NULL;
}

AreaEventTalkEpilogue::AreaEventTalkEpilogue(ActorParam* param)
    : AreaEventTalk(param),
      mCameraRequest(0),
      mCameraStart(sead::Vector3f::zero),
      mCameraEnd(sead::Vector3f::zero),
      mCameraTarget(sead::Vector3f::zero),
      mSwordStep(0),
      mSwordPlacementId(-1),
      mSavedSwordLevel(sPlayerMgr->getItemLevel(cItem_Sword)),
      mSavedShieldLevel(sPlayerMgr->getItemLevel(cItem_Shield)),
      mSavedClothesLevel(sPlayerMgr->getItemLevel(cItem_Clothes)),
      mCameraTimer(240, 1.0f),
      mSwordTimer(865, 1.0f),
      unkB74(0xFFFF),
      mFade(3),
      mHasCameraStarted(false),
      mIsPlayRecordWanted(false),
      mIsWithNpcs(false)
{
    sPlayerMgr->setItemLevel(cItem_Sword, 3);
    sPlayerMgr->setItemLevel(cItem_Clothes, 2);
    sPlayerMgr->setItemLevel(cItem_Shield, 0);
    mFade.start(1, 240, 240, cColorFadeColor_Black, 3, true);
    mBranchDelegate = AreaEventTalkEpilogueBranchDelegate(this, &AreaEventTalkEpilogue::checkBranch);
    mEventDelegate = AreaEventTalkEpilogueEventDelegate(this, &AreaEventTalkEpilogue::handleEvent);
    mAreaTalkEvent.mFlowPlayer.mBranchHandler = (FlowBranchHandler*)&mBranchDelegate;
    mAreaTalkEvent.mFlowPlayer.mEventHandler = &mEventDelegate;
    sPlayerMgr->setHeldItemRaised(false);
    if (sStageMgr != NULL && sStageMgr->mLocation.mCourse == cCourse_FieldLight && sStageMgr->mLocation.mStage == 0x2B) mIsWithNpcs = true;

    s32 railNumber = param->mRails[0];
    if (railNumber >= 0) {
        Rail* rail = sMapMgr->hasRails() ? ((sead::PtrArray<Rail>*)sMapMgr->getRails())->at(railNumber) : NULL;
        mCameraStart = pointOf(rail, 0)->mPosition;
        mCameraEnd = pointOf(rail, 1)->mPosition;
        mCameraTarget = mCameraStart;
    }
}

AreaEventTalkEpilogue::~AreaEventTalkEpilogue()
{
    if (sCameraMgr->mCamera != NULL) sCameraMgr->mCamera->CameraBase::release(&mCameraRequest, 0, 0);
    sPlayerMgr->setItemLevel(cItem_Sword, mSavedSwordLevel);
    sPlayerMgr->setItemLevel(cItem_Shield, mSavedShieldLevel);
    sPlayerMgr->setItemLevel(cItem_PackageSword, 2);
    sPlayerMgr->setItemLevel(cItem_Clothes, mSavedClothesLevel);
}

void MenuMgr::showEpilogue()
{
    Epilogue* epilogue = mEpilogue;
    if (!epilogue) return;
    epilogue->requestIn();
}

sead::SafeString* AreaEventTalkEpilogue::getEventPlayerName()
{
    return &sEmptyString;
}

bool MenuMgr::isEpilogueOver()
{
    Epilogue* epilogue = mEpilogue;
    return !epilogue || (u8)epilogue->mStateMachine.mState == 2 ? 1 : 0;
}
