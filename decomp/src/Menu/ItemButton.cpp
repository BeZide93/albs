#include "Actor/EventPlayer.hpp"
#include "Layout/ToggleButton.hpp"
#include "Library/LayoutGroupContainer.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ItemButtonTypes.hpp"
#include "Menu/ItemMenu.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ItemButton::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

ItemButton::ItemButton(AnimLayout* parent, const sead::SafeString& name, ItemMenu* menu, bool isY)
{
    AnimLayout* layout;
    mStateMachine.mOwner = NULL;
    mMenu = menu;
    mAnim.mMode = 0;
    mAnim.mIndex = -1;
    mAnim.mFrame = 0.0f;
    mAnim.mLayout = NULL;
    mModeAnim.mMode = 0;
    mModeAnim.mIndex = -1;
    mModeAnim.mFrame = 0.0f;
    mModeAnim.mLayout = NULL;
    mScrollTopAnim.mMode = 0;
    mScrollTopAnim.mIndex = -1;
    mScrollTopAnim.mFrame = 0.0f;
    mScrollTopAnim.mLayout = NULL;
    mScrollBottomAnim.mMode = 0;
    mScrollBottomAnim.mIndex = -1;
    mScrollBottomAnim.mFrame = 0.0f;
    mScrollBottomAnim.mLayout = NULL;
    mButtonPane = NULL;
    mItem = -1;
    unkE8 = 0.0f;
    unkEC = 0.0f;
    mTouchStartY = 0.0f;
    mTapFrames = 0;
    mIsY = isY;
    mIsEnabled = true;
    layout = new AnimLayout();
    (layout)->createPart(parent, name);
    mLayout = layout;
    mFlags |= 16;
    (layout)->createTracks(0x12);
    (layout)->addTrack(0, "TouchOnOffDefault", NULL);
    (layout)->addTrack(1, "TouchDecideDefault", NULL);
    void* sameLayout = layout;
    if (!isY) {
        ((AnimLayout*)sameLayout)->addTrack(2, "TouchOnOffScrollX", NULL);
        (layout)->addTrack(3, "TouchOnOffScrollBtnX", ((nw::lyt::GroupContainer*)field<s32>(field<s32>(layout, 0x0), 0x14))->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_ScrollBtnT_00"))->cstr()));
        (layout)->addTrack(4, "TouchOnOffScrollBtnX", ((nw::lyt::GroupContainer*)field<s32>(field<s32>(layout, 0x0), 0x14))->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_ScrollBtnB_00"))->cstr()));
        (layout)->addTrack(5, "TouchDecideScrollX", NULL);
    } else {
        ((AnimLayout*)sameLayout)->addTrack(2, "TouchOnOffScrollY", NULL);
        (layout)->addTrack(3, "TouchOnOffScrollBtnY", ((nw::lyt::GroupContainer*)field<s32>(field<s32>(layout, 0x0), 0x14))->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_ScrollBtnT_00"))->cstr()));
        (layout)->addTrack(4, "TouchOnOffScrollBtnY", ((nw::lyt::GroupContainer*)field<s32>(field<s32>(layout, 0x0), 0x14))->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_ScrollBtnB_00"))->cstr()));
        (layout)->addTrack(5, "TouchDecideScrollY", NULL);
    }
    (layout)->addTrack(6, "Select", NULL);
    (layout)->addTrack(7, "SelectEmpty", NULL);
    (layout)->addTrack(8, "Default", NULL);
    (layout)->addTrack(9, "Disable", NULL);
    (layout)->addTrack(0xA, "Normal", NULL);
    (layout)->addTrack(0xB, "ShortCut", NULL);
    (layout)->addTrack(0xC, "OpenNormal", NULL);
    (layout)->addTrack(0xD, "OpenShortCut", NULL);
    (layout)->addTrack(0xE, "ChangeShortCut", NULL);
    (layout)->addTrack(0xF, "InIcon", NULL);
    (layout)->addTrack(16, "Set", NULL);
    (layout)->addTrack(0x11, "OutIcon", NULL);
    mScrollTopAnim.mLayout = layout;
    mScrollTopAnim.mIndex = 3;
    mScrollTopAnim.mMode = 0;
    mScrollBottomAnim.mLayout = layout;
    mScrollBottomAnim.mIndex = 4;
    mScrollBottomAnim.mMode = 0;
    mIcon.create(layout, "L_Item_00");
    mIcon.setItemVisible(0);
    mButtonPane = (layout)->findPane("N_BtnAll_00");
    TouchArea* touchArea_ = new TouchArea();
    mTouchArea = touchArea_;
    (touchArea_)->connect(this, mLayout);
    mStateMachine.initialize(this, 15);
    mStateMachine.registerState(cState_OffIdle, "cState_OffIdle", &ItemButton::enterOffIdle, &ItemButton::executeOffIdle, NULL);
    mStateMachine.registerState(cState_BarIn, "cState_BarIn", &ItemButton::enterBarIn, &ItemButton::executeBarIn, NULL);
    mStateMachine.registerState(cState_BarTap, "cState_BarTap", &ItemButton::enterBarTap, &ItemButton::executeBarTap, NULL);
    mStateMachine.registerState(cState_BarDecide, "cState_BarDecide", &ItemButton::enterBarDecide, &ItemButton::executeBarDecide, NULL);
    mStateMachine.registerState(cState_Slot, "cState_Slot", &ItemButton::enterSlot, &ItemButton::executeSlot, NULL);
    mStateMachine.registerState(cState_BarWait, "cState_BarWait", &ItemButton::enterBarWait, &ItemButton::executeBarWait, NULL);
    mStateMachine.registerState(cState_BarOut, "cState_BarOut", &ItemButton::enterBarOut, &ItemButton::executeBarOut, NULL);
    mStateMachine.registerState(cState_PushOn, "cState_PushOn", &ItemButton::enterPushOn, &ItemButton::executePushOn, NULL);
    mStateMachine.registerState(cState_OnIdle, "cState_OnIdle", &ItemButton::enterOnIdle, &ItemButton::executeOnIdle, NULL);
    mStateMachine.registerState(cState_OnPush, "cState_OnPush", &ItemButton::enterOnPush, &ItemButton::executeOnPush, NULL);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &ItemButton::enterHide, &ItemButton::executeHide, &ItemButton::exitHide);
    mStateMachine.registerState(cState_Set, "cState_Set", &ItemButton::enterSet, &ItemButton::executeSet, &ItemButton::exitSet);
    mStateMachine.registerState(cState_Disable, "cState_Disable", &ItemButton::enterDisable, &ItemButton::executeDisable, NULL);
    mStateMachine.registerState(cState_Open, "cState_Open", &ItemButton::enterOpen, &ItemButton::executeOpen, NULL);
    mStateMachine.registerState(cState_Change, "cState_Change", &ItemButton::enterChange, &ItemButton::executeChange, NULL);
    mStateMachine.change(cState_OffIdle);
}
