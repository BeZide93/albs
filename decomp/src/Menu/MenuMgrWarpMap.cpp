#include "Layout/InOutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/SharedWindowSlot.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/SelectWarpPoint.hpp"
#include "Menu/WarpPointScroll.hpp"
#include "Message/MessageWindow.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void MenuMgr::setMessagePosition(u8 kind)
{
    MessageWindow* window = mMessageSlot.mWindow;
    if (!window) return;
    window->setPositionKind(kind);
}

void MenuMgr::showWarpPoint(const sead::SafeString& file, const sead::SafeString& label, WarpPointScroll scroll)
{
    if (func_0058DEF4() != 0) {
        if ((u16)mTopSlot.mIndex != 3) {
            LayoutWindow* window = mTopSlot.mWindow;
            if (window && ((u8)window->mState != 0 || (u8)window->mNextState != 0)) {
                window->requestClose();
                mTopSlot.mWindow->skipOut();
            }
            mTopSlot.SharedWindowSlot::create(3);
        }
        LayoutWindow* window2 = mTopSlot.mWindow;
        if (window2) ((SelectWarpPoint*)window2)->showPoint(file, label, scroll);
    }
}

void MenuMgr::openWarpMap()
{
    LayoutWindow* window = mBottomSlot.mWindow;
    if ((u16)mBottomSlot.mIndex == 2) {
        if (window && ((u8)window->mState != 0 || (u8)window->mNextState != 0)) goto L21;
    } else {
        if (window && ((u8)window->mState != 0 || (u8)window->mNextState != 0)) {
            window->requestClose();
            mBottomSlot.mWindow->skipOut();
        }
        window = mBottomSlot.create(2);
        if (!window) goto L21;
    }
    window->mNextState = 1;
L21:;
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (mainSystemBase && (u8)mainSystemBase->mState == 3 && (u8)mainSystemBase->mNextState == 3) mainSystemBase->openWarpMap();
    if (func_0058DEF4() != 0) {
        if ((u16)mTopSlot.mIndex != 3) {
            LayoutWindow* oldWindow = mTopSlot.mWindow;
            if (oldWindow && ((u8)oldWindow->mState != 0 || (u8)oldWindow->mNextState != 0)) {
                oldWindow->requestClose();
                mTopSlot.mWindow->skipOut();
            }
            mTopSlot.SharedWindowSlot::create(3);
        }
        LayoutWindow* topWindow = mTopSlot.mWindow;
        if (topWindow && (u8)topWindow->mState == 0 && (u8)topWindow->mNextState == 0) topWindow->mNextState = 1;
    }
}
