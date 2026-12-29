#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Hud/DungeonName.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/TextBox.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/WideBufferedSafeString.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersNpcTreasureHunter.hpp"
#include "Types.hpp"

void DungeonName::updateWait()
{
    s32 timer = mTimer - 1;
    mTimer = timer;
    if (timer != 0) return;
    requestOut();
}

void DungeonName::startIn()
{
    InOutWidget::startIn();
    mWaitAnim.play(1.0f);
    updateName();
    mTimer = mShowFrames;
}

void DungeonName::requestShow()
{
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2 && (u32)(sStageMgr2->mLocation.mCourse - 9) <= 0xC) mIsShowRequested = true;
}

void DungeonName::updateName()
{
    MessageInfo message;
    if (mNameTextBox) {
        message.mIndex = -1;
        message.mText = NULL;
        message.mFile = NULL;
        message.mSize = 0;
        sead::FixedSafeString<32> label;
        StageMgr* sStageMgr2 = sStageMgr;
        if (sStageMgr2) {
            switch (sStageMgr2->mLocation.mCourse - 9) {
            case 0:
                label.format("loc_name_east");
                break;
            case 1:
                label.format("loc_name_wind");
                break;
            case 2:
                label.format("loc_name_hera");
                break;
            case 3:
                label.format("loc_name_inside_castle");
                break;
            case 4:
                label.format("loc_name_dark");
                break;
            case 5:
                label.format("loc_name_water");
                break;
            case 6:
                label.format("loc_name_dokuro");
                break;
            case 7:
                label.format("loc_name_hagure_ajito");
                break;
            case 8:
                label.format("loc_name_ice");
                break;
            case 9:
                label.format("loc_name_sand");
                break;
            case 10:
                label.format("loc_name_kame");
                break;
            case 11:
                label.format("loc_name_ganon");
                break;
            case 12:
                label.format("loc_name_Boss");
                break;
            default:
                break;
            }
        }
        if (sMessageMgr->getMessage(&message, "LocationNameUpper", label)) {
            sead::WFixedSafeString<32> text;
            s32 length = message.copyText(&text);
            const char16* string = text.cstr();
            nw::lyt::TextBox* nameTextBox = mNameTextBox;
            nameTextBox->setString(string, 0, (u16)length);
        }
    }
}

void DungeonName::update()
{
    if (mIsShowRequested) {
        MapMgr* sMapMgr2 = sMapMgr;
        if (!sMapMgr2) return;
        if ((u8)mState == 0 && (u8)mNextState == 0 && sMapMgr2->getCurrentMapRoom()) {
            mNextState = 1;
            mIsShowRequested = false;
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

void DungeonName::onHidden()
{
    InOutWidget::onHidden();
    mWaitAnim.stop();
    mIsShowRequested = false;
}

DungeonName::DungeonName()
    : LayoutWindow(1)
{
    mWaitAnim.mMode = 0;
    mWaitAnim.mIndex = -1;
    mWaitAnim.mFrame = 0.0f;
    mWaitAnim.mLayout = NULL;
    mShowFrames = 0x78;
    mNameTextBox = NULL;
    mTimer = 0x78;
    mIsShowRequested = false;
    AnimLayout* newLayout = new AnimLayout();
    mLayout = newLayout;
    (newLayout)->load(sDungeonNameLayoutName, NULL);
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
    nw::lyt::Pane* pane = mLayout->findPane(sDungeonNamePaneName);
    if (pane) {
        s32 runtimeTypeInfo = pane->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo == (u32)(s32)&sTextBoxTypeInfo) goto L56;
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
        } while (runtimeTypeInfo != 0);
    }
    pane = NULL;
L56:;
    mNameTextBox = (nw::lyt::TextBox*)pane;
}
