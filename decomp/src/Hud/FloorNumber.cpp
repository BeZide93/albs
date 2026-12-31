#include "Hud/FloorNumberParts.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Field/MapRoom.hpp"
#include "Hud/FloorNumber.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/TextBox.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMojHyruleSoliderPaint.hpp"
#include "Types.hpp"

extern const char16* sFloorNumberMissingText;

void FloorNumber::updateWait()
{
    s32 timer = mTimer - 1;
    mTimer = timer;
    if (timer != 0) return;
    requestOut();
}

void FloorNumber::startIn()
{
    InOutWidget::startIn();
    mWaitAnim.play(1.0f);
    updateText();
    mTimer = mShowFrames;
    sSoundMgr->playSE(sead::SafeString("SE_S_FLOOR_CHANGE"), NULL);
}

void FloorNumber::reset()
{
    mFloor = 0;
}

void FloorNumber::updateText()
{
    if (mText == NULL) return;
    sead::FixedSafeString<16> label;
    s32 floor = mFloor;
    if (floor == 0) return;
    if (floor > 0) {
        label.format("FloorNum_%dF", floor);
    } else {
        label.format("FloorNum_B%d", -floor);
    }
    MessageInfo message;
    if (!sMessageMgr->getMessage(&message, sFloorNumberTLayoutName, label)) message.mText = sFloorNumberMissingText;
    mText->setString(message.mText, 0);
}

// Shows itself when the room's floor isn't the one it knows; the first floor in a course only in the battle tower.
void FloorNumber::update()
{
    s16 floor = mFloor;
    MapMgr* sMapMgr2 = sMapMgr;
    if (sMapMgr2 && sMapMgr2->getCurrentMapRoom()) {
        MapRoom* currentMapRoom2 = sMapMgr2->getCurrentMapRoom();
        s16 args = currentMapRoom2->mParam.mArgs[1];
        mFloor = args;
        if (args != floor && (floor != 0 || (u32)(sStageMgr->mLocation.mCourse - 0x18) <= 2)) {
            if ((u8)mState != 0 || (u8)mNextState != 0) {
                requestClose();
                skipOut();
            }
            mNextState = 1;
        }
    }
    sead::ListNode* next = mWidgets.mStartEnd.mNext;
    s32 widgetsOffset = mWidgetsOffset;
    for (;;) {
        Widget* widget = (Widget*)((u8*)next + -widgetsOffset);
        if ((u32)(s32)widget == (u32)(s32)((u8*)this + -mWidgetsOffset + 0x48)) break;
        if (widget->isActive()) widget->update();
        next = (sead::ListNode*)field<s32>(widget, widgetsOffset + 0x4);
    }
    Widget::update();
}

void FloorNumber::onHidden()
{
    InOutWidget::onHidden();
    mWaitAnim.stop();
}

FloorNumber::FloorNumber()
    : LayoutWindow(1)
{
    mWaitAnim.mMode = 0;
    mWaitAnim.mIndex = -1;
    mWaitAnim.mFrame = 0.0f;
    mWaitAnim.mLayout = NULL;
    mShowFrames = 0x78;
    mText = NULL;
    mTimer = 0x78;
    mFloor = 0;
    AnimLayout* newLayout = new AnimLayout();
    mLayout = newLayout;
    (newLayout)->load(sFloorNumberTLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(3);
    layout->addTrack(0, "In", NULL);
    layout->addTrack(1, "Out", NULL);
    layout->addTrack(2, "Wait", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    mWaitAnim.mLayout = layout;
    mWaitAnim.mIndex = 2;
    mWaitAnim.mMode = 0;
    nw::lyt::Pane* pane = mLayout->findPane(sFloorNumberTextPaneName);
    if (pane) {
        s32 runtimeTypeInfo = pane->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo == (u32)(s32)&sTextBoxTypeInfo) goto L56;
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
        } while (runtimeTypeInfo != 0);
    }
    pane = NULL;
L56:;
    mText = (nw::lyt::TextBox*)pane;
}
