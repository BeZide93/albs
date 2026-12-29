#include "Menu/DungeonMapFloorButton.hpp"

#include "Actor/EventPlayer.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/AutoScaleTextBoxFit.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/ToggleButton.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Message/MessageInfoText.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern const char16* sFloorButtonMissingText;

void DungeonMapFloorButton::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void DungeonMapFloorButton::startWait()
{
    mFlags |= 32;
    if ((u8)mStateMachine.mState == cState_CheckOff && !mIsTouchDisabled) {
        TouchArea* touchArea = mTouchArea;
        touchArea->mFlags |= 64;
        mTouchArea->reset();
        TouchArea* touchArea2 = mTouchArea;
        touchArea2->mFlags |= 2;
    }
    mIsDecided = false;
}

void DungeonMapFloorButton::startIn()
{

}

void DungeonMapFloorButton::updateFloorText()
{
    if (mFloorText == NULL) return;
    sead::FixedSafeString<16> label;
    s32 floor = mFloor;
    if (floor == 0) return;
    if (floor > 0) {
        label.format("FloorNum_%dF", floor);
    } else {
        label.format("FloorNum_B%d", -floor);
    }
    MessageInfo message;
    if (!sMessageMgr->getMessage(&message, "Gm_FloorNumberT", label)) message.mText = sFloorButtonMissingText;
    mFloorText->setString(message.mText, 0);

    // A text that is too wide gets narrower letters.
    f32 width = mFloorText->mOriginalFontSize.x;
    f32 height = mFloorText->mOriginalFontSize.y;
    f32 rate = getTextWidthRate((TextSpan*)&message, mFloorText->mFont, 28.0f);
    if (rate > 1.0f) width = mFloorText->mOriginalFontSize.x * (rate > 1.23f ? 0.65f : 0.8f);
    bool isChanged = mFloorText->mFontSize.x != width || mFloorText->mFontSize.y != height;
    mFloorText->mTextFlags |= isChanged << 2;
    if (isChanged) {
        mFloorText->mFontSize.x = width;
        mFloorText->mFontSize.y = height;
    }
}

void DungeonMapFloorButton::onHidden()
{
    LayoutWidget::onHidden();
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~64;
    mTouchArea->reset();
    TouchArea* touchArea2 = mTouchArea;
    touchArea2->mFlags &= ~2;
}

DungeonMapFloorButton::DungeonMapFloorButton(AnimLayout* parent, const sead::SafeString& name, s32 floor, s32 isOn)
{
    AnimLayout* layout;
    mDecideAnim.mMode = 0;
    mDecideAnim.mIndex = -1;
    mDecideAnim.mFrame = 0.0f;
    mDecideAnim.mLayout = NULL;
    mTouchDecideAnim.mMode = 0;
    mTouchDecideAnim.mIndex = -1;
    mTouchDecideAnim.mFrame = 0.0f;
    mTouchDecideAnim.mLayout = NULL;
    mCheckOffAnim.mMode = 0;
    mCheckOffAnim.mIndex = -1;
    mCheckOffAnim.mFrame = 0.0f;
    mCheckOffAnim.mLayout = NULL;
    mTouchOnAnim.mMode = 0;
    mTouchOnAnim.mIndex = -1;
    mTouchOnAnim.mFrame = 0.0f;
    mTouchOnAnim.mLayout = NULL;
    mTouchOffAnim.mMode = 0;
    mTouchOffAnim.mIndex = -1;
    mTouchOffAnim.mFrame = 0.0f;
    mTouchOffAnim.mLayout = NULL;
    mIconAnim.mMode = 0;
    mIconAnim.mIndex = -1;
    mIconAnim.mFrame = 0.0f;
    mIconAnim.mLayout = NULL;
    mSelectedLoopAnim.mMode = 0;
    mSelectedLoopAnim.mIndex = -1;
    mSelectedLoopAnim.mFrame = 0.0f;
    mSelectedLoopAnim.mLayout = NULL;
    mLinkColorAnim.mMode = 0;
    mLinkColorAnim.mIndex = -1;
    mLinkColorAnim.mFrame = 0.0f;
    mLinkColorAnim.mLayout = NULL;
    mStateMachine.mOwner = NULL;
    mFloorText = NULL;
    mTouchPane = NULL;
    mIconPane = NULL;
    mIsDecided = false;
    mIsTouchDisabled = false;
    mFloor = floor;
    layout = new AnimLayout();
    (layout)->createPart(parent, name);
    mLayout = layout;
    mFlags |= 16;
    (layout)->createTracks(7);
    (layout)->addTrack(0, "Decide", NULL);
    (layout)->addTrack(1, "TouchDecide", NULL);
    (layout)->addTrack(2, "CheckOff", NULL);
    (layout)->addTrack(3, "TouchOn", NULL);
    (layout)->addTrack(4, "IconSet", NULL);
    (layout)->addTrack(5, "SelectedLoop", NULL);
    (layout)->addTrack(6, "LinkColor", NULL);
    mDecideAnim.mLayout = layout;
    mDecideAnim.mIndex = 0;
    mDecideAnim.mMode = 0;
    mTouchDecideAnim.mLayout = layout;
    mTouchDecideAnim.mIndex = 1;
    mTouchDecideAnim.mMode = 0;
    mCheckOffAnim.mLayout = layout;
    mCheckOffAnim.mIndex = 2;
    mCheckOffAnim.mMode = 0;
    mTouchOnAnim.mLayout = layout;
    mTouchOnAnim.mIndex = 3;
    mTouchOnAnim.mMode = 0;
    mTouchOffAnim.mLayout = layout;
    mTouchOffAnim.mIndex = 3;
    mTouchOffAnim.mMode = 2;
    mIconAnim.mLayout = layout;
    mIconAnim.mIndex = 4;
    mIconAnim.mMode = 5;
    mSelectedLoopAnim.mLayout = layout;
    mSelectedLoopAnim.mIndex = 5;
    mSelectedLoopAnim.mMode = 0;
    mLinkColorAnim.mLayout = layout;
    mLinkColorAnim.mIndex = 6;
    mLinkColorAnim.mMode = 5;
    nw::lyt::Pane* pane2 = mLayout->findPane(sFloorButtonTextPaneName);
    if (pane2) {
        s32 runtimeTypeInfo = pane2->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo == (u32)(s32)&sGameTextBoxTypeInfo) goto LB7;
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
        } while (runtimeTypeInfo != 0);
    }
    pane2 = NULL;
LB7:;
    mFloorText = (GameTextBox*)pane2;
    updateFloorText();
    mTouchPane = (layout)->findPane("B_FloorButton_00");
    mPriority = 0x82;
    TouchArea* touchArea_ = new TouchArea();
    mTouchArea = touchArea_;
    (touchArea_)->connect(this, layout);
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_CheckOff, "cState_CheckOff", &DungeonMapFloorButton::enterCheckOff, &DungeonMapFloorButton::executeCheckOff, NULL);
    mStateMachine.registerState(cState_CheckOnAnim, "cState_CheckOnAnim", &DungeonMapFloorButton::enterCheckOnAnim, &DungeonMapFloorButton::executeCheckOnAnim, NULL);
    mStateMachine.registerState(cState_CheckOn, "cState_CheckOn", &DungeonMapFloorButton::enterCheckOn, &DungeonMapFloorButton::executeCheckOn, NULL);
    mStateMachine.registerState(cState_CheckOffAnim, "cState_CheckOffAnim", &DungeonMapFloorButton::enterCheckOffAnim, &DungeonMapFloorButton::executeCheckOffAnim, NULL);
    if (isOn == 0) {
        mStateMachine.change(cState_CheckOff);
    } else {
        mStateMachine.change(cState_CheckOn);
    }
    nw::lyt::Pane* pane3 = (layout)->findPane("N_Icon_00");
    mIconPane = pane3;
    mLayout->setPaneVisible(pane3, 0);
    TouchArea* touchArea2 = mTouchArea;
    touchArea2->mFlags &= ~64;
    mTouchArea->reset();
    TouchArea* touchArea3 = mTouchArea;
    touchArea3->mFlags &= ~2;
}
