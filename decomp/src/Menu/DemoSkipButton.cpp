#include "Menu/DemoSkipButtonParts.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Cutscene/DemoMgrRead6.hpp"
#include "Field/Course.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/AnimLayoutAddTrack.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/WindowFocusMgrWindows.hpp"
#include "Library/FaderTaskBaseTypes.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/DemoSkipButton.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/WindowTouchedCheck.hpp"
#include "Raw.hpp"
#include "Scene/FaderBase.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/LoadingFader.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskCreators.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/FramebufferState.hpp"
#include "System/SafeString.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

void DemoSkipButton::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void DemoSkipButton::startWait()
{
    LayoutWidget::startWait();
    addFocusWindow(sWindowFocusMgr, this);
    setWindowFocusEnabled(sWindowFocusMgr, true);
    mStateMachine.change(cState_Wait);
}

void DemoSkipButton::executeBtnOut()
{
    if (mInOutAnim.isPlaying()) return;
    DemoMgr::skip();
}

void DemoSkipButton::executeBtnWait()
{
    if (!isWindowTouched(sWindowFocusMgr)) {
        if (mIsTouched) {
            mTouchAnim.mLayout = mLayout;
            mTouchAnim.mIndex = 3;
            mTouchAnim.mMode = 0;
            mTouchAnim.play(1.0f);
            mStateMachine.change(cState_BtnOut);
        }
    } else {
        if (mButtonPane->isHit((sead::Vector2f*)((u8*)sWindowFocusMgr + 0x10))) {
            mTouchAnim.mLayout = mLayout;
            mTouchAnim.mIndex = 2;
            mTouchAnim.mMode = 3;
            mTouchAnim.play(1.0f);
            mIsTouched = true;
            return;
        }
        if (mIsTouched) {
            mTouchAnim.mLayout = mLayout;
            mTouchAnim.mIndex = 2;
            mTouchAnim.mMode = 1;
            mTouchAnim.play(1.0f);
        }
    }
    mIsTouched = false;
}

void DemoSkipButton::updateVisibility()
{
    bool isDemo = DemoMgr::isDemoStage();
    s32 state = (u8)mState;
    if (!isDemo) {
        if (state != 0 || (u8)mNextState != 0) {
            onHidden();
            mNextState = 0;
            mState = 0;
        }
    } else if (state != 3 || (u8)mNextState != 3) {
        mNextState = 3;
    }
}

void DemoSkipButton::enterWait()
{
    mInOutAnim.mLayout = mLayout;
    mInOutAnim.mIndex = 0;
    mInOutAnim.mMode = 1;
    mInOutAnim.play(1.0f);
}

void DemoSkipButton::enterBtnIn()
{
    mInOutAnim.mLayout = mLayout;
    mInOutAnim.mIndex = 0;
    mInOutAnim.mMode = 0;
    mInOutAnim.play(1.0f);
}

void DemoSkipButton::enterBtnOut()
{
    mInOutAnim.mLayout = mLayout;
    mInOutAnim.mIndex = 1;
    mInOutAnim.mMode = 0;
    mInOutAnim.play(1.0f);
    playSE(sead::SafeString("SE_S_DEMO_SKIP"), NULL);
    sSoundMgr->onDemoSkip();
}

void DemoSkipButton::enterBtnWait()
{
    mInOutAnim.stop();
    mIsTouched = false;
}

void DemoSkipButton::onHidden()
{
    InOutWidget::onHidden();
    removeFocusWindow(sWindowFocusMgr, this);
    setWindowFocusEnabled(sWindowFocusMgr, true);
}

void DemoSkipButton::executeWait()
{
    sead::TaskClassId fileSelectTask;
    bool isDemo10 = isDemo10Stage();
    u8 padIndex = mPadIndex;
    u32 padTrig = sPadMgr->mPads[padIndex].mBase.mPadTrig;
    if (!isDemo10) {
        if ((s32)(padTrig & 0x800) != 0 && DemoMgr::isDemoStage()) mStateMachine.change(cState_BtnIn);
    } else if ((s32)(padTrig & 0x881B) != 0) {
        sead::FaderTaskBase* faderTaskBase = sFaderMgr->startFader(cFaderKind_Loading);
        FaderBase* faderBase = sead::DynamicCast<FaderBase>(faderTaskBase);
        if (faderBase) ((LoadingFader*)faderBase)->setFrames(0x78, 2, 0x1E);
        fileSelectTask.mType = 2;
        fileSelectTask.mFactory = (s32)&createTaskFileSelect;
        sSceneMgr->requestScene(fileSelectTask, cFaderKind_Loading);
        if (faderBase) ((LoadingFader*)faderBase)->resetFrames();
    }
}

DemoSkipButton::DemoSkipButton()
    : LayoutWindow(0)
{
    mInOutAnim.mMode = 0;
    mInOutAnim.mIndex = -1;
    mInOutAnim.mFrame = 0.0f;
    mInOutAnim.mLayout = NULL;
    mTouchAnim.mMode = 0;
    mTouchAnim.mIndex = -1;
    mTouchAnim.mFrame = 0.0f;
    mTouchAnim.mLayout = NULL;
    mStateMachine.mOwner = NULL;
    mButtonPane = NULL;
    mIsTouched = false;
    init(sDemoSkipButtonLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(4);
    layout->addTrack(0, "In", NULL);
    layout->addTrack(1, "Out", NULL);
    layout->addTrack(2, "TouchOn", NULL);
    layout->addTrack(3, "TouchDecide", NULL);
    mButtonPane = layout->findPane("B_SkipBtn_00");
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &DemoSkipButton::enterWait, &DemoSkipButton::executeWait, NULL);
    mStateMachine.registerState(cState_BtnIn, "cState_BtnIn", &DemoSkipButton::enterBtnIn, &DemoSkipButton::executeBtnIn, NULL);
    mStateMachine.registerState(cState_BtnWait, "cState_BtnWait", &DemoSkipButton::enterBtnWait, &DemoSkipButton::executeBtnWait, NULL);
    mStateMachine.registerState(cState_BtnOut, "cState_BtnOut", &DemoSkipButton::enterBtnOut, &DemoSkipButton::executeBtnOut, NULL);
    mStateMachine.change(cState_Wait);
    mPriority = 64;
}

bool DemoMgr::isDemoStage()
{
    s32 isDemo;
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2) {
        Course course = sStageMgr2->mLocation.mCourse;
        if (course == cCourse_Demo || course == cCourse_TestDemo) {
            isDemo = 1;
            return isDemo;
        }
    }
    isDemo = 0;
    return isDemo;
}

void DemoMgr::skip()
{
    DemoMgr* sDemoMgr2 = sDemoMgr;
    if (sDemoMgr2) {
        sDemoMgr2->mIsSkipped = true;
        s32 ptrNum = sDemoMgr2->mCommands.mPtrNum;
        if (ptrNum > 0) {
            while (ptrNum > 0) {
                void** ptrs = sDemoMgr2->mCommands.mPtrs;
                sDemoMgr2->mCommands.mPtrNum = ptrNum - 1;
                void* ptrs2 = ptrs[ptrNum - 1];
                if (ptrs2) {
                    s32 kind = field<s32>(ptrs2, 0x8);
                    if (kind == 0x2D || kind == 0x35) vcall<void>(ptrs2, 0x0, (s32)sDemoMgr2);
                }
                ptrNum = sDemoMgr2->mCommands.mPtrNum;
                if (ptrNum <= 0) break;
            }
        }
    }
}

void SoundMgr::onDemoSkip()
{
    mIsDemoSkipped = true;
}
