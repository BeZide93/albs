#include "Minigame/ShadowLinkResultEventParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraRequest.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/FlowEvent.hpp"
#include "Event/LMS_FlowNode.hpp"
#include "Event/MessageEvent.hpp"
#include "Layout/InOutWidget.hpp"
#include "Library/BitFlagUtil.hpp"
#include "Math/Vector.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/SRCMedalWindow.hpp"
#include "Menu/SRCResult.hpp"
#include "Menu/SRCResultTimeUp.hpp"
#include "Menu/ShadowLinkMenu.hpp"
#include "Minigame/ShadowLinkBattle.hpp"
#include "Minigame/ShadowLinkBattleState.hpp"
#include "Minigame/ShadowLinkResultCamera.hpp"
#include "Minigame/ShadowLinkResultEvent.hpp"
#include "Minigame/ShadowLinkResultStep.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern s32 data_0069B368;
extern s32 data_0069B36C;
extern s32 data_0069B370;
extern s32 data_0069B374;
extern u8 data_0069B378[];
extern u8 data_0069B380[];

void ShadowLinkMenu::showResult(s32 rupees, bool isClosing)
{
    SRCResult* result = mResult;
    if (!result || (u8)result->mState != 0 || (u8)result->mNextState != 0) return;
    result->show(rupees, isClosing);
}

void ShadowLinkMenu::showMedals(u32* newMedals)
{
    SRCMedalWindow* medalWindow = mMedalWindow;
    if (!medalWindow || (u8)medalWindow->mState != 0 || (u8)medalWindow->mNextState != 0) return;
    medalWindow->open(&sShadowLinkMgr->mMedals[0], newMedals);
}

void ShadowLinkMenu::showResultTimeUp(bool isShadowLink)
{
    SRCResultTimeUp* resultTimeUp = mResultTimeUp;
    if (resultTimeUp && (u8)resultTimeUp->mState == 0 && (u8)resultTimeUp->mNextState == 0) {
        resultTimeUp->setOpponent(isShadowLink);
        mResultTimeUp->mNextState = 1;
    }
}

void PlayerMgr::onBattleEnd()
{
    mPlayer->onBattleEnd();
}

// Whoever lost less wins.
s32 ShadowLinkBattle::judgeTimeUp()
{
    s32 playerDamage = mPlayerDamage;
    s32 shadowLinkDamage = mShadowLinkDamage;
    if (playerDamage == shadowLinkDamage) {
        changeState(cShadowLinkBattleState_Draw);
        return 1;
    }
    if ((u32)playerDamage <= (u32)shadowLinkDamage) {
        changeState(cShadowLinkBattleState_Win);
        return 2;
    }
    changeState(cShadowLinkBattleState_Lose);
    return 0;
}

void ShadowLinkResultCamera::changeState(u8 state)
{
    mState = state;
    mFrame = 0;
}

void ShadowLinkResultCamera::start()
{
    sead::Vector3f axes;
    f32 x;
    f32 y;
    ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
    if (sShadowLinkMgr2) {
        EnemyShadowLink* enemyShadowLink = sShadowLinkMgr2->getShadowLink();
        if (enemyShadowLink) {
            x = enemyShadowLink->mSmoothPosition.x;
            y = enemyShadowLink->mSmoothPosition.y;
            mShadowLinkPosition.z = enemyShadowLink->mSmoothPosition.z;
            mShadowLinkPosition.x = x;
            mShadowLinkPosition.y = y;
        }
    }
    MainCamera* camera = sCameraMgr->mCamera;
    if (camera) camera->addFocus(&mShadowLinkPosition, 0x64);
    CameraMgr* sCameraMgr2 = sCameraMgr;
    MainCamera* camera2 = sCameraMgr2->mCamera;
    if (camera2) {
        sCameraMgr2->update();
        axes.x = -1.0f;
        axes.y = 0.0f;
        axes.z = -1.0f;
        camera2->moveTo(&mRequest, (sead::Vector3f*)&sead::Vector3f::zero, &sCameraParams[73], 0, 0, &axes);
        sCameraMgr->update();
        mRequest.~CameraRequest();
    }
}

bool ShadowLinkResultEvent::updateAction(s32 action)
{
    ShadowLinkResultEvent* self = this;
    s32 nextStep;
    ShadowLinkResultEvent* shadowLinkResultEvent = self;
    if (action != 0) {
        if (action == 1) {
            if (shadowLinkResultEvent->mStep == cShadowLinkResultStep_Wait && 0x78 > (u32)shadowLinkResultEvent->mStepFrame) return false;
        } else if (action == 2) {
            ShadowLinkResultStep step = shadowLinkResultEvent->mStep;
            if (step == cShadowLinkResultStep_Wait) {
                nextStep = 4;
            } else {
                MenuMgr* sMenuMgr2 = sMenuMgr;
                if (step != cShadowLinkResultStep_Rupees) {
                    if (step != cShadowLinkResultStep_Medals || !sMenuMgr2->mShadowLinkMenu->isMedalsDone()) return false;
                    return true;
                }
                if (!shadowLinkResultEvent->mIsRewardGiven || !sMenuMgr2->mShadowLinkMenu->isResultDone()) return false;
                u32* newMedals = shadowLinkResultEvent->mNewMedals;
                s32 newMedalNum = 0;
                s32 word = newMedalNum;
                do {
                    s32 bitNum = sead::BitFlagUtil::countOnBit(newMedals[word]);
                    word++;
                    newMedalNum += bitNum;
                } while ((u32)word < 2);
                if (newMedalNum == 0) return true;
                nextStep = 5;
                self = shadowLinkResultEvent;
            }
            self->changeStep((ShadowLinkResultStep)nextStep);
            return false;
        }
        return true;
    }
    if (shadowLinkResultEvent->mStep != cShadowLinkResultStep_End) shadowLinkResultEvent->changeStep(cShadowLinkResultStep_End);
    return false;
}

void ShadowLinkResultEvent::changeStep(ShadowLinkResultStep step)
{
    MenuMgr* sMenuMgr2 = sMenuMgr;
    switch (step) {
    case cShadowLinkResultStep_TimeUp:
        sMenuMgr->mShadowLinkMenu->showResultTimeUp(!sShadowLinkMgr->mOpponent->mIsPractice ? 1 : 0);
        break;
    case cShadowLinkResultStep_Rupees:
        sMenuMgr2->mShadowLinkMenu->showResult(mReward, true);
        break;
    case cShadowLinkResultStep_Medals:
        sMenuMgr2->mShadowLinkMenu->showMedals(mNewMedals);
        break;
    case cShadowLinkResultStep_None: case cShadowLinkResultStep_Camera: case cShadowLinkResultStep_Wait: default:
        break;
    }
    mStep = step;
    mStepFrame = 0;
}

s32 ShadowLinkResultEvent::evaluateBranch(s32 kind, s32 index)
{
    s32 result;
    if (index != 0) {
        if (index == 1 && mStep == cShadowLinkResultStep_TimeUp) {
            if (!sMenuMgr->mShadowLinkMenu->isResultTimeUpDone()) return -1;
            result = mBattle->judgeTimeUp();
            if (result == 0 || result == 1) return result;
            if (result == 2) {
                changeStep(cShadowLinkResultStep_Wait);
                return 2;
            }
        }
        return 0;
    }
    if (mStep == cShadowLinkResultStep_Camera && mCamera->isDone()) {
        if (!mIsTimeUp) {
            changeStep(cShadowLinkResultStep_Wait);
            return 1;
        }
        changeStep(cShadowLinkResultStep_TimeUp);
        result = 0;
        return result;
    }
    return -1;
}

void ShadowLinkBattle::startStage()
{
    mResultEvent->startCamera();
}

void ShadowLinkResultEvent::startCamera()
{
    mCamera->start();
}

void ShadowLinkResultEvent::start()
{
    FlowEvent::start();
    ShadowLinkResultCamera* camera = mCamera;
    if (camera->mState == 0) camera->changeState(1);
    sPlayerMgr->onBattleEnd();
    ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
    if (sShadowLinkMgr2) {
        EnemyShadowLink* shadowLink = sShadowLinkMgr2->getShadowLink();
        if (shadowLink) {
            shadowLink->mIsResultWanted = true;
            ShadowLinkState* currentState = shadowLink->mStateMgr->mCurrentState;
            currentState->startEventResult();
        }
    }
}

bool ShadowLinkResultEvent::calc()
{
    ShadowLinkResultStep step = mStep;
    mStepFrame++;
    switch (step) {
    case cShadowLinkResultStep_Rupees:
        if (!mIsRewardGiven) mIsRewardGiven = sPlayerMgr->addRupees(mReward);
        break;
    case cShadowLinkResultStep_None: case cShadowLinkResultStep_Camera: case cShadowLinkResultStep_TimeUp: case cShadowLinkResultStep_Wait: default:
        break;
    }
    return FlowEvent::calc();
}

ShadowLinkResultEvent::ShadowLinkResultEvent(ShadowLinkBattle* battle, s32 reward)
    : MessageEvent("\202\267\202\352\210\341\202\242\203\157\203\147\203\213\202\314\214\213\211\312\203\103\203\170\203\223\203\147" /* すれ違いバトルの結果イベント */, 0, 0, true)
{
    mActionDelegate.mObject = NULL;
    copy<2>(&mActionDelegate.mFunction, (void*)data_0069B378);
    mBranchDelegate.mObject = NULL;
    copy<2>(&mBranchDelegate.mFunction, (void*)data_0069B380);
    mBattle = battle;
    mCamera = new ShadowLinkResultCamera(this);
    mStep = cShadowLinkResultStep_None;
    mReward = reward;
    mStepFrame = 0;
    mIsRewardGiven = false;
    mIsTimeUp = false;
    mNewMedals = NULL;
    s32 v2 = data_0069B368;
    s32 v3 = data_0069B36C;
    mActionDelegate.mObject = this;
    mActionDelegate.mFunction = v2;
    mActionDelegate.mAdjust = v3;
    s32 v4 = data_0069B370;
    s32 v5 = data_0069B374;
    mBranchDelegate.mObject = this;
    mBranchDelegate.mFunction = v4;
    mBranchDelegate.mAdjust = v5;
    mFlowPlayer.mBranchHandler = (FlowBranchHandler*)&mBranchDelegate;
    mFlowPlayer.mEventHandler = &mActionDelegate;
}

ShadowLinkResultEvent::~ShadowLinkResultEvent()
{

}

bool ShadowLinkMenu::isResultDone()
{
    SRCResult* result = mResult;
    if (!result) return true;
    return result->isDone();
}

bool ShadowLinkMenu::isMedalsDone()
{
    SRCMedalWindow* medalWindow = mMedalWindow;
    return medalWindow && ((u8)medalWindow->mState != 0 || (u8)medalWindow->mNextState != 0) ? 0 : 1;
}

bool ShadowLinkMenu::isResultTimeUpDone()
{
    SRCResultTimeUp* resultTimeUp = mResultTimeUp;
    return resultTimeUp && ((u8)resultTimeUp->mState != 0 || (u8)resultTimeUp->mNextState != 0) ? 0 : 1;
}

bool ShadowLinkResultCamera::isDone()
{
    return mState == 1 && (u32)mFrame >= 0x78 ? 1 : 0;
}

bool ShadowLinkResultEvent::isActorActive(ActorBase* actor)
{
    s32 actorId = ((Actor*)actor)->getActorId();
    return actorId == cActorId_EnemyShadowLink ? 1 : 0;
}

bool SRCResult::isDone()
{
    if (mIsClosing == 1) {
        if ((u8)mState != 0 || (u8)mNextState != 0) return false;
    } else if ((u8)mStateMachine.mState != cState_Idle) {
        return false;
    }
    return true;
}
