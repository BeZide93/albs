#include "Menu/PinMenuWindowParts.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/AnimLayoutAddTrack.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/WindowFocusMgrWindows.hpp"
#include "Library/LayoutGroupContainer.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinColor.hpp"
#include "Menu/PinMenuWindow.hpp"
#include "Menu/WindowFocusCheck.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PinMenuWindow::updateWait()
{
    s32 cancelSound[2];
    sead::Vector2f touchPosition;
    s32 deleteSound[2];
    s32 redSound[2];
    s32 blueSound[2];
    s32 yellowSound[2];
    s32 closeSound[2];
    PinColor color5;
    s32 v;
    u16 flags;
    f32 rate;
    LayoutAnim* layoutAnim;
    PinColor color4;
    PinMenuWindow* pinMenuWindow;
    PinColor color6;
    TouchArea* touchArea = mTouchArea;
    if ((touchArea->mFlags & 8) == 0) {
        v = (s32)data_006F5988;
        flags = mTouchArea->mFlags;
        if ((flags & 16) != 0) goto L16;
    } else if (touchArea->mTouchFrames != 0) {
        v = (s32)data_006F5988;
        flags = mTouchArea->mFlags;
        if ((flags & 16) != 0) goto L16;
    } else {
        mDeleteAnim.mMode = 0;
        mDeleteAnim.play(1.0f);
        v = (s32)data_006F5988;
        flags = mTouchArea->mFlags;
        if ((flags & 16) != 0) goto L16;
    }
    if ((flags & 32) == 0) {
        TouchArea* redTouchArea = mRedTouchArea;
        u16 flags2 = redTouchArea->mFlags;
        if ((flags2 & 8) == 0) {
            if ((flags2 & 16) != 0) goto L33;
        } else {
            if (redTouchArea->mTouchFrames == 0) {
                mRedAnim.play(1.0f);
                mBlueAnim.stop();
                mYellowAnim.stop();
                mRedCheckOutAnim.stop();
                PinColor color = mColor;
                if (color == cPinColor_Blue) goto L54;
                if (color == cPinColor_Yellow) goto L57;
                if ((mTouchArea->mFlags & 16) != 0) goto L101;
                goto LF5;
            }
            if ((flags2 & 16) != 0) goto L33;
        }
        if ((flags2 & 32) == 0) {
            TouchArea* blueTouchArea = mBlueTouchArea;
            u16 flags3 = blueTouchArea->mFlags;
            if ((flags3 & 8) == 0) {
                if ((flags3 & 16) != 0) goto L72;
            } else {
                if (blueTouchArea->mTouchFrames == 0) {
                    mRedAnim.stop();
                    mBlueAnim.play(1.0f);
                    mYellowAnim.stop();
                    mBlueCheckOutAnim.stop();
                    PinColor color2 = mColor;
                    if (color2 == cPinColor_Red) goto LDE;
                    if (color2 == cPinColor_Yellow) goto L57;
                    if ((mTouchArea->mFlags & 16) != 0) goto L101;
                    goto LF5;
                }
                if ((flags3 & 16) != 0) goto L72;
            }
            if ((flags3 & 32) == 0) {
                TouchArea* yellowTouchArea = mYellowTouchArea;
                u16 flags4 = yellowTouchArea->mFlags;
                if ((flags4 & 8) == 0) {
                    if ((flags4 & 16) != 0) goto LA7;
                } else {
                    if (yellowTouchArea->mTouchFrames == 0) {
                        mRedAnim.stop();
                        mBlueAnim.stop();
                        mYellowAnim.play(1.0f);
                        mYellowCheckOutAnim.showLastFrame();
                        PinColor color3 = mColor;
                        if (color3 == cPinColor_Red) goto LDE;
                        if (color3 == cPinColor_Blue) goto L54;
                        if ((mTouchArea->mFlags & 16) != 0) goto L101;
                        goto LF5;
                    }
                    if ((flags4 & 16) != 0) goto LA7;
                }
                if ((flags4 & 32) == 0) {
                    if ((mTouchArea->mFlags & 16) != 0) goto L101;
                    goto LF5;
                }
                mYellowAnim.stop();
                mYellowCheckOutAnim.play(1.0f);
                color4 = mColor;
                if (color4 == cPinColor_Red) goto LB6;
                if (color4 != cPinColor_Blue) {
                    if ((mTouchArea->mFlags & 16) != 0) goto L101;
                    goto LF5;
                }
                mBlueAnim.play(1.0f);
                if ((mTouchArea->mFlags & 16) != 0) goto L101;
                goto LF5;
            LA7:;
                mChoices |= 8;
                mColor = cPinColor_Yellow;
                ((sead::SafeString*)yellowSound)->mStringTop = "SE_S_MAP_PIN_CHANGE_COLOR";
                field<s32>(((sead::SafeString*)yellowSound), 0x0) = v;
                playSE((*(sead::SafeString*)yellowSound), NULL);
                if ((mTouchArea->mFlags & 16) != 0) goto L101;
                goto LF5;
            }
            mBlueAnim.stop();
            mBlueCheckOutAnim.play(1.0f);
            color5 = mColor;
            if (color5 != cPinColor_Red) {
                if (color5 == cPinColor_Yellow) goto LB9;
                if ((mTouchArea->mFlags & 16) != 0) goto L101;
                goto LF5;
            }
        LB6:;
            rate = 1.0f;
            layoutAnim = &mRedAnim;
            goto LE0;
        LDE:;
            rate = 1.0f;
            layoutAnim = &mRedCheckOutAnim;
            goto LE0;
        L72:;
            mChoices |= 4;
            mColor = cPinColor_Blue;
            ((sead::SafeString*)blueSound)->mStringTop = "SE_S_MAP_PIN_CHANGE_COLOR";
            field<s32>(((sead::SafeString*)blueSound), 0x0) = v;
            playSE((*(sead::SafeString*)blueSound), NULL);
            if ((mTouchArea->mFlags & 16) != 0) goto L101;
            goto LF5;
        }
        mRedAnim.stop();
        mRedCheckOutAnim.play(1.0f);
        color6 = mColor;
        if (color6 == cPinColor_Blue) {
            rate = 1.0f;
            layoutAnim = &mBlueAnim;
            goto LE0;
        }
        if (color6 != cPinColor_Yellow) {
            if ((mTouchArea->mFlags & 16) != 0) goto L101;
            goto LF5;
        }
    LB9:;
        rate = 1.0f;
        layoutAnim = &mYellowAnim;
        goto LE0;
    L57:;
        rate = 1.0f;
        layoutAnim = &mYellowCheckOutAnim;
        goto LE0;
    L54:;
        rate = 1.0f;
        layoutAnim = &mBlueCheckOutAnim;
        goto LE0;
    L33:;
        mChoices |= 2;
        mColor = cPinColor_Red;
        ((sead::SafeString*)redSound)->mStringTop = "SE_S_MAP_PIN_CHANGE_COLOR";
        field<s32>(((sead::SafeString*)redSound), 0x0) = v;
        playSE((*(sead::SafeString*)redSound), NULL);
        if ((mTouchArea->mFlags & 16) != 0) goto L101;
        goto LF5;
    }
    rate = 1.0f;
    layoutAnim = &mDeleteAnim;
    mDeleteAnim.mMode = 2;
LE0:;
    layoutAnim->play(rate);
    if ((mTouchArea->mFlags & 16) != 0) goto L101;
    goto LF5;
L16:;
    mChoices |= 1;
    ((sead::SafeString*)deleteSound)->mStringTop = "SE_S_MAP_PIN_POP_MENU_DELETE";
    field<s32>(((sead::SafeString*)deleteSound), 0x0) = v;
    playSE((*(sead::SafeString*)deleteSound), NULL);
    if ((mTouchArea->mFlags & 16) != 0) goto L101;
LF5:;
    if ((mRedTouchArea->mFlags & 16) == 0 && (mBlueTouchArea->mFlags & 16) == 0 && (mYellowTouchArea->mFlags & 16) == 0) {
        if (isWindowClicked(sWindowFocusMgr, NULL)) {
            copy<2>(&touchPosition, (u8*)sWindowFocusMgr + 0x10);
            if (!mDeletePane->isHit(&touchPosition) && !mRedPane->isHit(&touchPosition) && !mBluePane->isHit(&touchPosition) && !mYellowPane->isHit(&touchPosition)) {
                ((sead::SafeString*)closeSound)->mStringTop = "SE_S_MAP_PIN_POP_MENU_CLOSE";
                field<s32>(((sead::SafeString*)closeSound), 0x0) = v;
                playSE((*(sead::SafeString*)closeSound), NULL);
                pinMenuWindow = this;
                pinMenuWindow->requestOut();
                return;
            }
        }
        u8 padIndex = mWindow->mPadIndex;
        if ((s32)(sPadMgr->mPads[padIndex].mBase.mPadHold & 0xFFF7FFF) == 0 && !sEventMgr->mCurrent && sMenuMgr->isItemSelectionDone()) {
            pinMenuWindow = (PinMenuWindow*)sMenuMgr->isFieldMapReady();
            if (pinMenuWindow) return;
        }
        ((sead::SafeString*)cancelSound)->mStringTop = "SE_S_MAP_PIN_POP_MENU_CLOSE";
        field<s32>(((sead::SafeString*)cancelSound), 0x0) = v;
        playSE((*(sead::SafeString*)cancelSound), NULL);
        requestOut();
        return;
    }
L101:;
    mDecideAnim.play(1.0f);
    requestOut();
}

void PinMenuWindow::startWait()
{
    setWindowFocusEnabled(sWindowFocusMgr, true);
    LayoutWidget::startWait();
}

void PinMenuWindow::startIn()
{
    addFocusWindow(sWindowFocusMgr, this);
    setWindowFocusEnabled(sWindowFocusMgr, false);
    InOutWidget::startIn();
    addTouchArea(mTouchArea);
    addTouchArea(mRedTouchArea);
    addTouchArea(mBlueTouchArea);
    addTouchArea(mYellowTouchArea);
    mTouchArea->reset();
    mRedTouchArea->reset();
    mBlueTouchArea->reset();
    mYellowTouchArea->reset();
    mDeleteAnim.showFirstFrame();
    mChoices = 0;
}

bool PinMenuWindow::isOutDone()
{
    s32 isDone = InOutWidget::isOutDone();
    if (mDecideAnim.isPlaying()) isDone = 0;
    return isDone;
}

void PinMenuWindow::startOut()
{
    setWindowFocusEnabled(sWindowFocusMgr, false);
    if (mDecideAnim.isPlaying()) return;
    mDecideAnim.stop();
    ((LayoutAnim*)&mOutMode)->play(1.0f);
}

void PinMenuWindow::onHidden()
{
    removeFocusWindow(sWindowFocusMgr, this);
    setWindowFocusEnabled(sWindowFocusMgr, true);
    InOutWidget::onHidden();
    removeTouchArea(mTouchArea);
    removeTouchArea(mRedTouchArea);
    removeTouchArea(mBlueTouchArea);
    removeTouchArea(mYellowTouchArea);
}

PinMenuWindow::PinMenuWindow()
    : LayoutWindow(0)
{
    f32 x;
    mDeleteAnim.mMode = 0;
    mDeleteAnim.mIndex = -1;
    mDeleteAnim.mFrame = 0.0f;
    mDeleteAnim.mLayout = NULL;
    mRedAnim.mMode = 0;
    mRedAnim.mIndex = -1;
    mRedAnim.mFrame = 0.0f;
    mRedAnim.mLayout = NULL;
    mBlueAnim.mMode = 0;
    mBlueAnim.mIndex = -1;
    mBlueAnim.mFrame = 0.0f;
    mBlueAnim.mLayout = NULL;
    mYellowAnim.mMode = 0;
    mYellowAnim.mIndex = -1;
    mYellowAnim.mFrame = 0.0f;
    mYellowAnim.mLayout = NULL;
    mRedCheckOutAnim.mMode = 0;
    mRedCheckOutAnim.mIndex = -1;
    mRedCheckOutAnim.mFrame = 0.0f;
    mRedCheckOutAnim.mLayout = NULL;
    mBlueCheckOutAnim.mMode = 0;
    mBlueCheckOutAnim.mIndex = -1;
    mBlueCheckOutAnim.mFrame = 0.0f;
    mBlueCheckOutAnim.mLayout = NULL;
    mYellowCheckOutAnim.mMode = 0;
    mYellowCheckOutAnim.mIndex = -1;
    mYellowCheckOutAnim.mFrame = 0.0f;
    mYellowCheckOutAnim.mLayout = NULL;
    mDecideAnim.mMode = 0;
    mDecideAnim.mIndex = -1;
    mDecideAnim.mFrame = 0.0f;
    mDecideAnim.mLayout = NULL;
    mBalloonAnim.mMode = 0;
    mBalloonAnim.mIndex = -1;
    mBalloonAnim.mFrame = 0.0f;
    mBalloonAnim.mLayout = NULL;
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mColor = cPinColor_Red;
    mIsPinLow = true;
    mChoices = 0;
    mRedTouchArea = NULL;
    mBlueTouchArea = NULL;
    mYellowTouchArea = NULL;
    init(sPinMenuWindowLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(0xB);
    layout->addTrack(0, "InBalloon", NULL);
    layout->addTrack(1, "TouchOnDelete", NULL);
    layout->addTrack(2, "Red", NULL);
    layout->addTrack(3, "Blue", NULL);
    layout->addTrack(4, "Yellow", NULL);
    layout->addTrack(5, "CheckOut", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Red_00"))->cstr()));
    layout->addTrack(6, "CheckOut", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Blue_00"))->cstr()));
    layout->addTrack(7, "CheckOut", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Yellow_00"))->cstr()));
    layout->addTrack(8, "OutDecide", NULL);
    layout->addTrack(9, "OutCancel", NULL);
    layout->addTrack(0xA, "BalloonPosition", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 9;
    mOutMode = 0;
    mDeleteAnim.mLayout = layout;
    mDeleteAnim.mIndex = 1;
    mDeleteAnim.mMode = 0;
    mRedAnim.mLayout = layout;
    mRedAnim.mIndex = 2;
    mRedAnim.mMode = 0;
    mBlueAnim.mLayout = layout;
    mBlueAnim.mIndex = 3;
    mBlueAnim.mMode = 0;
    mYellowAnim.mLayout = layout;
    mYellowAnim.mIndex = 4;
    mYellowAnim.mMode = 0;
    mRedCheckOutAnim.mLayout = layout;
    mRedCheckOutAnim.mIndex = 5;
    mRedCheckOutAnim.mMode = 0;
    mBlueCheckOutAnim.mLayout = layout;
    mBlueCheckOutAnim.mIndex = 6;
    mBlueCheckOutAnim.mMode = 0;
    mYellowCheckOutAnim.mLayout = layout;
    mYellowCheckOutAnim.mIndex = 7;
    mYellowCheckOutAnim.mMode = 0;
    mDecideAnim.mLayout = layout;
    mDecideAnim.mIndex = 8;
    mDecideAnim.mMode = 0;
    mBalloonAnim.mLayout = layout;
    mBalloonAnim.mIndex = 0xA;
    mBalloonAnim.mMode = 0;
    mDeletePane = layout->findPane("B_PinBtnDelete_00");
    mRedPane = layout->findPane("B_BrightR_00");
    mBluePane = layout->findPane("B_BrightB_00");
    mYellowPane = layout->findPane("B_BrightY_00");
    TouchArea* touchArea_ = new TouchArea();
    mTouchArea = touchArea_;
    (touchArea_)->connect(this, NULL);
    TouchArea* touchArea2 = mTouchArea;
    s32 deletePane = (s32)mDeletePane;
    touchArea2->mPane = (nw::lyt::Pane*)deletePane;
    if (deletePane != 0) deletePane = 1;
    u16 flags = touchArea2->mFlags;
    touchArea2->mFlags = deletePane != 0 ? flags | 64 : flags & ~64;
    TouchArea* redArea = new TouchArea();
    mRedTouchArea = redArea;
    (redArea)->connect(this, NULL);
    TouchArea* redTouchArea = mRedTouchArea;
    s32 redPane = (s32)mRedPane;
    redTouchArea->mPane = (nw::lyt::Pane*)redPane;
    if (redPane != 0) redPane = 1;
    u16 flags2 = redTouchArea->mFlags;
    redTouchArea->mFlags = redPane != 0 ? flags2 | 64 : flags2 & ~64;
    TouchArea* blueArea = new TouchArea();
    mBlueTouchArea = blueArea;
    (blueArea)->connect(this, NULL);
    TouchArea* blueTouchArea = mBlueTouchArea;
    s32 bluePane = (s32)mBluePane;
    blueTouchArea->mPane = (nw::lyt::Pane*)bluePane;
    if (bluePane != 0) bluePane = 1;
    u16 flags3 = blueTouchArea->mFlags;
    blueTouchArea->mFlags = bluePane != 0 ? flags3 | 64 : flags3 & ~64;
    TouchArea* yellowArea = new TouchArea();
    mYellowTouchArea = yellowArea;
    (yellowArea)->connect(this, NULL);
    TouchArea* yellowTouchArea = mYellowTouchArea;
    s32 yellowPane = (s32)mYellowPane;
    yellowTouchArea->mPane = (nw::lyt::Pane*)yellowPane;
    if (yellowPane != 0) yellowPane = 1;
    u16 flags4 = yellowTouchArea->mFlags;
    yellowTouchArea->mFlags = yellowPane != 0 ? flags4 | 64 : flags4 & ~64;
    mPriority = 0x48;
}
