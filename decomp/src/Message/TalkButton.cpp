#include "Actor/EventPlayer.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/ToggleButton.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Message/TalkButton.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void TalkButton::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void TalkButton::executeDecide()
{
    s16 index = mAnim.mIndex;
    AnimLayout* layout = mLayout;
    if (index >= 0) {
        AnimLayoutTrack* animLayoutTrack = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
        if (animLayoutTrack->mIsPlaying) return;
    }
    mStateMachine.change(cState_Decided);
}

void TalkButton::executeToIdle()
{
    s16 index = mAnim.mIndex;
    AnimLayout* layout = mLayout;
    if (index >= 0) {
        AnimLayoutTrack* animLayoutTrack = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
        if (animLayoutTrack->mIsPlaying) return;
    }
    mStateMachine.change(cState_Idle);
}

void TalkButton::startOut()
{

}

void TalkButton::executeDecided()
{

}

void TalkButton::enterIdle()
{
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 0;
    mAnim.mMode = 0;
    mAnim.showFirstFrame();
}

void TalkButton::executeSelected()
{
    if (!mIsEnabled) return;
    if ((mTouchArea->mFlags & 4) == 0) return;
    mStateMachine.change(cState_Decide);
}

void TalkButton::enterDecide()
{
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 2;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
    sSoundMgr->stopSound(sead::SafeString("SE_S_TALK_SELECT_START"), 0);
    if (!mIsYes) {
        playSE(sead::SafeString("SE_S_TALK_DECIDE_NO"), NULL);
        return;
    }
    playSE(sead::SafeString("SE_S_TALK_DECIDE_YES"), NULL);
}

void TalkButton::enterToIdle()
{
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 0;
    mAnim.mMode = 2;
    mAnim.play(1.0f);
}

void TalkButton::executeToSelected()
{
    s16 index = mAnim.mIndex;
    AnimLayout* layout = mLayout;
    if (index >= 0) {
        AnimLayoutTrack* animLayoutTrack = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
        if (animLayoutTrack->mIsPlaying) return;
    }
    mStateMachine.change(cState_Selected);
}

void TalkButton::enterDecided()
{

}

void TalkButton::exitSelected(s32 next)
{
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~2;
    mLoopAnim.stop();
}

void TalkButton::enterSelected()
{
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags |= 2;
    mLoopAnim.play(1.0f);
}

void TalkButton::enterToSelected()
{
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 0;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
}

void TalkButton::onHidden()
{
    mTouchArea->reset();
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~2;
    mIsEnabled = false;
    mStateMachine.change(cState_ToIdle);
    mAnim.finish();
    mStateMachine.change(cState_Idle);
    InOutWidget::onHidden();
}

void TalkButton::executeIdle()
{

}

TalkButton::TalkButton(AnimLayout* parent, const sead::SafeString& name)
{
    AnimLayout* layout;
    mStateMachine.mOwner = NULL;
    mAnim.mMode = 0;
    mAnim.mIndex = -1;
    mAnim.mFrame = 0.0f;
    mAnim.mLayout = NULL;
    mLoopAnim.mMode = 0;
    mLoopAnim.mIndex = -1;
    mLoopAnim.mFrame = 0.0f;
    mLoopAnim.mLayout = NULL;
    mText = NULL;
    mIsYes = true;
    mIsEnabled = false;
    layout = new AnimLayout();
    (layout)->createPart(parent, name);
    mLayout = layout;
    mFlags |= 16;
    (layout)->createTracks(3);
    (layout)->addTrack(0, "OnOff", NULL);
    (layout)->addTrack(1, "Loop", NULL);
    (layout)->addTrack(2, "Decide", NULL);
    mLoopAnim.mLayout = layout;
    mLoopAnim.mIndex = 1;
    mLoopAnim.mMode = 0;
    TouchArea* touchArea_ = new TouchArea();
    mTouchArea = touchArea_;
    (touchArea_)->connect(this, layout);
    mTouchArea->mButtons = 1;
    TouchArea* touchArea2 = mTouchArea;
    touchArea2->mFlags &= ~64;
    nw::lyt::Pane* textPane = mLayout->findPane("T_Btn_00");
    if (textPane) {
        s32 typeInfo = textPane->getRuntimeTypeInfo();
        do {
            if ((u32)typeInfo == (u32)(s32)&sGameTextBoxTypeInfo) goto L71;
            typeInfo = field<s32>(typeInfo, 0x0);
        } while (typeInfo != 0);
    }
    textPane = NULL;
L71:;
    mText = (GameTextBox*)textPane;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_ToIdle, "cState_ToIdle", &TalkButton::enterToIdle, &TalkButton::executeToIdle, NULL);
    mStateMachine.registerState(cState_Idle, "cState_Idle", &TalkButton::enterIdle, &TalkButton::executeIdle, NULL);
    mStateMachine.registerState(cState_ToSelected, "cState_ToSelected", &TalkButton::enterToSelected, &TalkButton::executeToSelected, NULL);
    mStateMachine.registerState(cState_Selected, "cState_Selected", &TalkButton::enterSelected, &TalkButton::executeSelected, &TalkButton::exitSelected);
    mStateMachine.registerState(cState_Decide, "cState_Decide", &TalkButton::enterDecide, &TalkButton::executeDecide, NULL);
    mStateMachine.registerState(cState_Decided, "cState_Decided", &TalkButton::enterDecided, &TalkButton::executeDecided, NULL);
    mStateMachine.change(cState_Idle);
}
