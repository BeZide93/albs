#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/ObjMaple.hpp"
#include "Actor/Object/MapleStep.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/ActorEventTypes.hpp"
#include "Event/BellEvent.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/FlowPlayer.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/WarpButton.hpp"
#include "Menu/WarpChoices.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

extern s32 data_0069B408;
extern s32 data_0069B40C;
extern u8 data_0069B410[];

void BellEvent::end()
{
    mFlowPlayer.FlowPlayer::end();
    CameraEvent::end();
}

bool BellEvent::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    return CameraEvent::calc();
}

void BellEvent::start()
{
    CameraEvent::start();
    if (!mHasMissed) {
        if (!mIsDeparture) {
            mStateMachine.change(cState_TakeOff);
        } else {
            mStateMachine.change(cState_UI);
        }
    } else {
        mStateMachine.change(cState_Miss);
    }
    mHasMissed = false;
    mIsEndRequested = false;
    mIsCameraReleasePending = false;
    mIsCameraMovePending = false;
}

void BellEvent::cancel()
{
    CameraEvent::cancel();
    mStateMachine.change(cState_Wait);
    sMenuMgr->closeWarpMap();
    mHasMissed = false;
    mIsEndRequested = false;
    mIsCameraReleasePending = false;
    mIsCameraMovePending = false;
}

void BellEvent::executeUI()
{
    if (!sMenuMgr->isWarpPointDecided()) {
        if (sMenuMgr->isWarpMapCanceled()) {
            sMenuMgr->closeWarpMap();
            mStateMachine.change(cState_End);
        }
    } else {
        mIsDeparture = false;
        mStateMachine.change(cState_SwingBell);
    }
}

void BellEvent::executeEnd()
{

}

void BellEvent::executeMiss()
{

}

void BellEvent::executeWait()
{

}

void BellEvent::executeWarp()
{
    Actor* maple = sActorMgr->mTable.findById(mMapleId);
    if (maple) {
        ObjMaple* objMaple = sead::DynamicCast<ObjMaple>(maple);
        if (objMaple) {
            if (objMaple->mNeedsWipeOut) {
                sMenuMgr->startWipeOut(true, false, 28.0f, 232.0f, 60.0f);
                objMaple->mNeedsWipeOut = false;
            }
            if (objMaple->mStep == cMapleStep_End) {
                sMenuMgr->requestWarpToSelectedPoint();
                mStateMachine.change(cState_End);
            }
            if (mFlowPlayer.mNodeIndex - 0xFF00 == 0xFF && sMenuMgr->isMessageClosed()) objMaple->mIsTalkDone = true;
        }
    }
}

BellEvent::BellEvent()
    : CameraEvent(sEmptyString, 0, 1, true)
{
    mIsDeparture = true;
    mHasMissed = false;
    mHasFoundTelephone = false;
    mMapleId = 0;
    mFlowDelegate.mOwner = NULL;
    copy<2>((void*)mFlowDelegate.mFunction, (void*)data_0069B410);
    mStateMachine.initialize(this, 7);
    mStateMachine.registerState(cState_Wait, "cState_Wait", NULL, &BellEvent::executeWait, NULL);
    mStateMachine.registerState(cState_UI, "cState_UI", &BellEvent::enterUI, &BellEvent::executeUI, NULL);
    mStateMachine.registerState(cState_SwingBell, "cState_SwingBell", &BellEvent::enterSwingBell, &BellEvent::executeSwingBell, NULL);
    mStateMachine.registerState(cState_Warp, "cState_Warp", &BellEvent::enterWarp, &BellEvent::executeWarp, &BellEvent::exitWarp);
    mStateMachine.registerState(cState_TakeOff, "cState_TakeOff", &BellEvent::enterTakeOff, &BellEvent::executeTakeOff, NULL);
    mStateMachine.registerState(cState_End, "cState_End", &BellEvent::enterEnd, &BellEvent::executeEnd, NULL);
    mStateMachine.registerState(cState_Miss, "cState_Miss", &BellEvent::enterMiss, &BellEvent::executeMiss, NULL);
    mStateMachine.change(cState_Wait);
    s32 v3 = data_0069B408;
    s32 v4 = data_0069B40C;
    mFlowDelegate.mOwner = this;
    mFlowDelegate.mFunction[0] = v3;
    mFlowDelegate.mFunction[1] = v4;
    mFlowPlayer.mEventHandler = &mFlowDelegate;
}

BellEvent::~BellEvent()
{

}

void WarpChoices::requestWarp()
{
    s32 location[3];
    s16 point = mSelectedIcon;
    if ((u32)point >= 0xD) return;
    WarpButton* entry = mButtons[point];
    s32 v = field<s32>(entry, 0x88);
    s32 stage = entry->mLocation.mStage;
    field<s32>(((StageLocation*)location), 0x8) = field<s32>(entry, 0x90);
    field<s32>(((StageLocation*)location), 0x0) = v;
    ((StageLocation*)location)->mStage = stage;
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2) sStageMgr2->requestWarp(((StageLocation*)location));
}

void MenuMgr::requestWarpToSelectedPoint()
{
    if ((u16)mBottomSlot.mIndex == 2) {
        LayoutWindow* window = mBottomSlot.mWindow;
        if (window) ((WarpChoices*)window)->requestWarp();
    }
}

bool BellEvent::isActorActive(ActorBase* actor)
{
    if (actor->mId == mMapleId) return true;
    return ActorEvent::isActorActive(actor);
}

bool MenuMgr::isWarpMapCanceled()
{
    s32 v2;
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (mainSystemBase && mainSystemBase->isWarpMapOpen() && (u16)mBottomSlot.mIndex == 2) {
        LayoutWindow* window = mBottomSlot.mWindow;
        if (window && field<u8>(window, 0xCC) == 4 && field<s16>(window, 0x1B0) < 0) {
            v2 = 1;
            return v2;
        }
    }
    v2 = 0;
    return v2;
}

bool MenuMgr::isWarpPointDecided()
{
    s32 v2;
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (mainSystemBase && mainSystemBase->isWarpMapOpen() && (u16)mBottomSlot.mIndex == 2) {
        LayoutWindow* window = mBottomSlot.mWindow;
        if (window && field<u8>(window, 0xCC) == 5 && field<s16>(window, 0x1B0) >= 0) {
            v2 = 1;
            return v2;
        }
    }
    v2 = 0;
    return v2;
}
