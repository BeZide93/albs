#include "Event/FlowEvent.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/AreaChangeScene.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/TalkerTypes.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/CameraRequest.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Camera/StairsCamera.hpp"
#include "Event/ActorEventTypes.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/Event.hpp"
#include "Event/FlowPlayer.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/TalkEventTypes.hpp"
#include "Event/TalkFlowPlayer.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/Vector.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Message/MessageFlowMgr.hpp"
#include "Raw.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

s32 func_002E1B70(void*);

void FlowEvent::setCamera(sead::Vector3f* target, CameraParam* param, sead::Vector3f* limit)
{
    CameraEvent::setCamera(target, param, limit);
}

// The camera goes back over these frames.
bool CameraEvent::requestEnd(u16 frames)
{
    mBlendFrames = frames;
    EventMgr* sEventMgr2 = sEventMgr;
    if (sEventMgr2) {
        Event* current = sEventMgr2->mCurrent;
        if (current && current == this) {
            mIsEndRequested = true;
            mIsCameraMovePending = false;
            mIsCameraReleasePending = true;
            mCameraRequest.mFrames = frames;
            return true;
        }
    }
    return false;
}

bool FlowEvent::requestWithCamera(sead::Vector3f* target, CameraParam* param, bool canInterrupt)
{
    return CameraEvent::requestWithCamera(target, param, canInterrupt);
}

bool FlowEvent::requestWithoutCamera(bool canInterrupt)
{
    return CameraEvent::requestWithoutCamera(canInterrupt);
}

bool isCameraBlendEnd()
{
    s32 v;
    CameraMgr* sCameraMgr2 = sCameraMgr;
    if (sCameraMgr2) {
        MainCamera* camera = sCameraMgr2->mCamera;
        if (camera && camera->mBlendFrames >= 1) {
            v = 0;
            return v;
        }
    }
    v = 1;
    return v;
}

bool CameraEvent::releaseCamera()
{
    if (mIsCameraReleasePending) {
        u16 blendFrames = mBlendFrames;
        mIsCameraReleasePending = false;
        mCameraRequest.mFrames = blendFrames;
        if (func_002E1B70(&mCameraRequest) == 0 || sEventMgr->isCameraEventPending()) return true;
    }
    return false;
}

void CameraEvent::moveCamera()
{
    sead::Vector3f vector;
    CameraMgr* sCameraMgr2 = sCameraMgr;
    if (sCameraMgr2) {
        f32 x = mCameraTarget.x;
        f32 y = mCameraTarget.y;
        f32 z = mCameraTarget.z;
        MainCamera* camera = sCameraMgr2->mCamera;
        vector.x = x;
        vector.y = y;
        vector.z = z;
        vector.x = x + mTargetOffsetX;
        vector.z = z + mTargetOffsetZ;
        if (camera) {
            mCameraRequest.mFrames = mBlendFrames;
            mCameraRequest.~CameraRequest();
            if (camera->moveTo(&mCameraRequest, &vector, &mCameraParam, mBlendFrames, 0, &mCameraLimit)) mIsCameraMovePending = false;
        }
    }
}

void FlowEvent::startAreaChange()
{

}

void FlowEvent::end()
{
    CameraEvent::end();
    mIsEndRequested = false;
    mIsCameraReleasePending = false;
    mIsCameraMovePending = false;
    FlowPlayer* flowPlayer = getFlowPlayer();
    flowPlayer->end();
    sMenuMgr->mFlags &= ~9;
}

void FlowEvent::suspend()
{
    MessageFlowMgr* flowMgr = sMessageMgr->mFlowMgr;
    FlowPlayer* flowPlayer = getFlowPlayer();
    if (flowMgr->mPlayer == flowPlayer) flowMgr->mPlayer = NULL;
}

void FlowEvent::start()
{
    CameraEvent::start();
    mIsEndRequested = false;
    mIsCameraReleasePending = false;
    mIsCameraMovePending = false;
    FlowPlayer* flowPlayer = getFlowPlayer();
    flowPlayer->start(mStartLabel);
    MessageFlowMgr* flowMgr = sMessageMgr->mFlowMgr;
    flowMgr->mPlayer = getFlowPlayer();
    u16* p = &sMenuMgr->mFlags;
    s32 v5 = *p | 1;
    *p = v5;
    if (mBlocksMenu) sMenuMgr->mFlags = v5 | 8;
}

void FlowEvent::cancel()
{
    CameraEvent::cancel();
    FlowPlayer* flowPlayer = getFlowPlayer();
    flowPlayer->end();
}

bool TalkEvent::calc()
{
    return FlowEvent::calc();
}

bool FlowEvent::calc()
{
    s32 v16;
    if (!mIsEndRequested) {
        if (!mIsCameraMovePending) {
            if (!mIsCameraReleasePending) {
                mIsStateDone = false;
                mStateMachine.execute();
                if (getFlowPlayer()) {
                    FlowPlayer* flowPlayer6 = getFlowPlayer();
                    if (!flowPlayer6->mIsSceneChangeRequested) {
                        FlowPlayer* flowPlayer12 = getFlowPlayer();
                        if (flowPlayer12->isAtEnd() && sMenuMgr->isMessageClosed() && sCameraMgr->mCamera->mBlendFrames < 1) requestEnd(mBlendFrames);
                    } else {
                        FlowPlayer* flowPlayer18 = getFlowPlayer();
                        if (!flowPlayer18->mIsSceneChangeStarted) {
                            FlowPlayer* flowPlayer24 = getFlowPlayer();
                            if (flowPlayer24->mNextScene == -1) {
                                startAreaChange();
                            } else {
                                FlowPlayer* flowPlayer35 = getFlowPlayer();
                                if (sStageMgr->requestChange((StageLocation*)&getFlowPlayer()->mNextScene, (FaderKind)flowPlayer35->unk144, false)) getFlowPlayer()->mIsSceneChangeStarted = true;
                            }
                        }
                    }
                }
            } else {
                mIsCameraReleasePending = false;
                mCameraRequest.~CameraRequest();
            }
        } else {
            moveCamera();
        }
        v16 = 0;
    } else {
        if (!releaseCamera()) return isCameraBlendEnd();
        v16 = 1;
    }
    return v16;
}

void FlowEvent::resume()
{
    MessageFlowMgr* flowMgr = sMessageMgr->mFlowMgr;
    flowMgr->mPlayer = getFlowPlayer();
}

void FlowEvent::executePop()
{
    if (sCameraMgr->mCamera->mBlendFrames >= 0) return;
    mIsStateDone = true;
    mStateMachine.change(cState_Normal);
}

void FlowEvent::executeWait()
{
    s32 waitFrames = mWaitFrames;
    if (waitFrames != 0) {
        mWaitFrames = waitFrames - 1;
    } else {
        mIsStateDone = true;
    }
}

void FlowEvent::abort()
{
    CameraEvent::abort();
    sMenuMgr->mFlags &= ~9;
}

FlowEvent::FlowEvent(const sead::SafeString& name, s32 actorId, s8 priority, bool endsOnClear)
    : CameraEvent(name, actorId, priority, endsOnClear)
{
    mStateMachine.mOwner = NULL;
    mIsStateDone = false;
    mBlocksMenu = true;
    mCameraActorId = 0;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Normal, "cState_Normal", NULL, &FlowEvent::executeNormal, NULL);
    mStateMachine.registerState(cState_CameraMove, "cState_CameraMove", NULL, &FlowEvent::executeCameraMove, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", NULL, &FlowEvent::executeWait, NULL);
    mStateMachine.registerState(cState_Pop, "cState_Pop", NULL, &FlowEvent::executePop, NULL);
    mStateMachine.change(cState_Normal);
}

FlowEvent::~FlowEvent()
{

}

void TalkEvent::startAreaChange()
{
    Talker* talker = mTalker;
    if (talker) {
        Actor* speaker = talker->getActor();
        u8 linkCount = speaker->mLinkCount;
        for (s32 i = 0; i < linkCount; i++) {
            Actor* actor7 = mTalker->getActor();
            s16 links = actor7->mLinks[i * 3];
            if (links > 0) {
                ActorBase* linked = sActorMgr->mTable.findByPlacementId(links, 0);
                if (linked) {
                    ActorBase* actorBase2 = (ActorBase*)linked->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)AreaChangeScene::getRuntimeTypeInfoStatic());
                    if (actorBase2) actorBase2 = linked;
                    if (actorBase2 && ((AreaChangeScene*)actorBase2)->requestChange() != 0) {
                        getFlowPlayer()->mIsSceneChangeStarted = true;
                        break;
                    }
                }
            }
        }
    }
}

FlowPlayer* TalkEvent::getFlowPlayer()
{
    return &mFlowPlayer;
}

bool TalkEvent::requestTalk(Talker* talker, u8* option, sead::SafeString* label)
{
    if (sEventMgr == NULL || !sEventMgr->request(this, false)) return false;
    mTalker = talker;
    if (talker != NULL) {
        talker->mFlowPlayer = &mFlowPlayer;
        if (label == NULL) label = talker->getActor()->mModelName;
    }
    mStartLabel = *label;
    mFlowPlayer.mReplacesMainTalker = *(bool*)option;
    return true;
}

void TalkEvent::abort()
{
    MessageFlowMgr* flowMgr = sMessageMgr->mFlowMgr;
    FlowPlayer* flowPlayer = getFlowPlayer();
    if (flowMgr->mPlayer == flowPlayer) {
        flowMgr->mPlayer = NULL;
        sMenuMgr->closeMessage();
    }
    FlowEvent::abort();
}

bool TalkEvent::isActorActive(ActorBase* actor)
{
    bool v2;
    if (!ActorEvent::isActorActive(actor)) {
        v2 = mFlowPlayer.TalkFlowPlayer::isActorInvolved((Actor*)actor);
        if (!v2) return v2;
    }
    v2 = true;
    return v2;
}
