#include "Layout/LayoutWindow.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Message/MessageWindow.hpp"
#include "Message/SpeakerKind.hpp"
#include "Types.hpp"

void MenuMgr::cancelItemSelection()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return;
    mainSystemBase->cancelItemSelection();
}

void MenuMgr::requestCloseKinStaWindow()
{
    s16 index = mBottomSlot.mIndex;
    if (index == 4 || index == 5) {
        LayoutWindow* window = mBottomSlot.mWindow;
        if (window) window->requestClose();
    }
}

void MenuMgr::closeMessage()
{
    MessageWindow* window = mMessageSlot.mWindow;
    if (window) window->requestClose();
    mSpeakerKind = (SpeakerKind)255;
}
