#include "Menu/MenuMgrDemoAButton.hpp"

#include "Layout/DemoAButton.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Menu/MenuMgr.hpp"
#include "Types.hpp"

bool MenuMgr::isDemoAButtonHidden()
{
    DemoAButton* demoAButton = mDemoAButton;
    return demoAButton && ((u8)demoAButton->mState != 0 || (u8)demoAButton->mNextState != 0) ? 0 : 1;
}

bool MenuMgr::isItemSlideTutorialOpen()
{
    s32 index;
    LayoutWindow* window = mTopSlot.mWindow;
    if (window && ((u8)window->mState != 0 || (u8)window->mNextState != 0)) {
        index = (u16)mTopSlot.mIndex;
        if (index == 1) return index;
    }
    index = 0;
    return index;
}
