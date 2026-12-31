#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Message/MessageWindow.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Demo kind 3 is a sword.
void MenuMgr::showGetItemMessage(const sead::SafeString& label, bool opensItemScreen, s32 demoKind)
{
    MessageWindow* messageWindow = mMessageSlot.create(demoKind == 0 ? 0xD : (demoKind != 1 && demoKind == 2 ? 0xF : 0xE));
    if (messageWindow) messageWindow->mNextState = 1;
    messageWindow->setGetItemMessage(label);
    if (!opensItemScreen) {
        mFlags |= 16;
    } else {
        MainSystemBase* mainSystemBase = mMainSystemBase;
        if (mainSystemBase) mainSystemBase->openForGetItem(1);
    }
}
