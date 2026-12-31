#include "Layout/LayoutWindow.hpp"
#include "Layout/SharedWindowSlot.hpp"
#include "Menu/MainSystemItemTutorial.hpp"
#include "Menu/MenuMgr.hpp"
#include "Types.hpp"

void MenuMgr::showItemMessage(s8 item, bool isRestarted)
{
    if ((u16)mTopSlot.mIndex != 0) {
        LayoutWindow* window = mTopSlot.mWindow;
        if (window && ((u8)window->mState != 0 || (u8)window->mNextState != 0)) {
            window->requestClose();
            mTopSlot.mWindow->skipOut();
        }
        mTopSlot.SharedWindowSlot::create(0);
    }
    LayoutWindow* window2 = mTopSlot.mWindow;
    if (!window2) return;
    ((MainSystemItemTutorial*)window2)->setItem(item, isRestarted);
}
