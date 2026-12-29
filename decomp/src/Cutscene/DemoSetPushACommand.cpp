#include "Cutscene/DemoSetPushACommand.hpp"

#include "Cutscene/DemoMgr.hpp"
#include "Layout/DemoAButton.hpp"
#include "Layout/InOutWidget.hpp"
#include "Menu/MenuMgr.hpp"

void MenuMgr::showDemoAButton()
{
    DemoAButton* demoAButton = mDemoAButton;
    if (!demoAButton) return;
    demoAButton->requestIn();
}

void DemoSetPushACommand::execute(DemoMgr* demoMgr)
{
    sMenuMgr->showDemoAButton();
    demoMgr->mMessageState = 1;
    demoMgr->mMessageFrame = -1;
    demoMgr->mIsPaused = true;
}
