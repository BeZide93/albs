#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerActionInfo.hpp"
#include "Actor/Player/PlayerActionKind.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Hud/DoButton.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/WideBufferedSafeString.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "Types.hpp"

void DoButton::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void DoButton::startIn()
{
    LayoutWidget::startIn();
    if (sPlayerMgr->getActionKind() == cPlayerAction_None) {
        mStateMachine.change(cState_Invalidate);
    } else {
        mStateMachine.change(cState_Validate);
    }
    mInvalidAnim.finish();
    mButtonFlags = 0;
    mPositionAnim.mLayout = mLayout;
    mPositionAnim.mIndex = 3;
    mPositionAnim.mMode = 0;
    mPositionAnim.showFirstFrame();
}

void DoButton::executeInvalid()
{
    if (sPlayerMgr->getActionKind() != cPlayerAction_None && (mButtonFlags & 4) == 0) mStateMachine.change(cState_Validate);
}

void DoButton::updateText()
{
    MessageInfo info;
    info.mText = NULL;
    info.mFile = NULL;
    info.mIndex = -1;
    info.mSize = 0;
    u8 action = mAction;
    sMessageMgr->getMessage(&info, "Action", sActionInfos[action].mLabel);
    sead::WFixedSafeString<32> actionText;
    if (info.copyText(&actionText) > 0) {
        GameTextBox* text = mText;
        s32 length = actionText.calcLength();
        const char16* string = actionText.cstr();
        text->setString(string, 0, (u16)length);
    }
}

void DoButton::executeValidate()
{
    if (!mInvalidAnim.isPlaying()) mStateMachine.change(cState_Valid);
}

void DoButton::enterValid()
{
    mWaitAnim.play(1.0f);
    mButtonFlags &= ~1;
}

void DoButton::executeInvalidate()
{
    if (!mInvalidAnim.isPlaying()) mStateMachine.change(cState_Invalid);
}

void DoButton::enterInvalid()
{

}

void DoButton::enterValidate()
{
    mAction = sPlayerMgr->getActionKind();
    updateText();
    mInvalidAnim.mLayout = mLayout;
    mInvalidAnim.mIndex = 1;
    mInvalidAnim.mMode = 2;
    mInvalidAnim.play(1.0f);
}

void DoButton::enterInvalidate()
{
    mInvalidAnim.mLayout = mLayout;
    mInvalidAnim.mIndex = 1;
    mInvalidAnim.mMode = 0;
    mInvalidAnim.play(1.0f);
}

DoButton::DoButton(AnimLayout* parent, const sead::SafeString& name)
{
    s32 v21;
    nw::lyt::Pane* pane3;
    mStateMachine.mOwner = NULL;
    mInvalidAnim.mMode = 0;
    mInvalidAnim.mIndex = -1;
    mInvalidAnim.mFrame = 0.0f;
    mInvalidAnim.mLayout = NULL;
    mWaitAnim.mMode = 0;
    mWaitAnim.mIndex = -1;
    mWaitAnim.mFrame = 0.0f;
    mWaitAnim.mLayout = NULL;
    mChangeAnim.mMode = 0;
    mChangeAnim.mIndex = -1;
    mChangeAnim.mFrame = 0.0f;
    mChangeAnim.mLayout = NULL;
    mPositionAnim.mMode = 0;
    mPositionAnim.mIndex = -1;
    mPositionAnim.mFrame = 0.0f;
    mPositionAnim.mLayout = NULL;
    mText = NULL;
    mAction = 0;
    mButtonFlags = 0;
    AnimLayout* layout = new AnimLayout();
    (layout)->createPart(parent, name);
    mLayout = layout;
    mFlags |= 16;
    (layout)->createTracks(5);
    (layout)->addTrack(0, "Wait", NULL);
    (layout)->addTrack(1, "Invalid", NULL);
    (layout)->addTrack(2, "ChangeAction", NULL);
    (layout)->addTrack(3, "PositionIn", NULL);
    (layout)->addTrack(4, "PositionDecide", NULL);
    mInvalidAnim.mLayout = mLayout;
    mInvalidAnim.mIndex = 1;
    mInvalidAnim.mMode = 0;
    mInvalidAnim.showFirstFrame();
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Invalid, "cState_Invalid", &DoButton::enterInvalid, &DoButton::executeInvalid, NULL);
    mStateMachine.registerState(cState_Validate, "cState_Validate", &DoButton::enterValidate, &DoButton::executeValidate, NULL);
    mStateMachine.registerState(cState_Valid, "cState_Valid", &DoButton::enterValid, &DoButton::executeValid, NULL);
    mStateMachine.registerState(cState_Invalidate, "cState_Invalidate", &DoButton::enterInvalidate, &DoButton::executeInvalidate, NULL);
    mStateMachine.change(cState_Invalid);
    mWaitAnim.mLayout = layout;
    mWaitAnim.mIndex = 0;
    mWaitAnim.mMode = 0;
    mChangeAnim.mLayout = layout;
    mChangeAnim.mIndex = 2;
    mChangeAnim.mMode = 0;
    nw::lyt::Pane* pane2 = mLayout->findPane("T_Action_00");
    if (!pane2) {
        pane3 = NULL;
        mText = NULL;
        if (!pane3) return;
    } else {
        s32 type = pane2->getRuntimeTypeInfo();
        do {
            s32 v20 = type;
            if ((u32)v20 == (u32)(s32)&sTextBoxTypeInfo) {
                pane3 = pane2;
                mText = (GameTextBox*)pane2;
                if (!pane3) return;
                goto L1B5;
            }
            type = field<s32>(type, 0x0);
            v21 = type;
        } while (v21 != 0);
        pane3 = NULL;
        mText = NULL;
        if (!pane3) return;
    }
L1B5:;
    vcall<void>(pane3, 0x5C, 0x199C54, 0);
}
