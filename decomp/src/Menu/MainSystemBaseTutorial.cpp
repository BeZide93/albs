#include "Layout/AnimTouchButton.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/Vector.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"

void MainSystemBase::executeStepCollectClose()
{
    if (sMenuMgr->isCollectMenuClosed()) {
        sMenuMgr->destroyCollectMenu();
        mStateMachine.change(0);
    }
}

void MainSystemBase::exitStepTutorial()
{
    mItemMenu->hideGuides();
    sMenuMgr->enableMapTouch();
    mCollectButton->enableTouch();
}

void MainSystemBase::enterStepBellOpen()
{
    mBellButton->enable(true);
    mBellAnim.mLayout = mLayout;
    mBellAnim.mIndex = 7;
    mBellAnim.mMode = 0;
    mBellAnim.play(1.0f);
    mShownFlags |= 1;
    mStepTimer = 0;
}

void MainSystemBase::enterStepItemOpen()
{

}

void MainSystemBase::enterStepTutorial()
{
    sead::Vector2f position;
    sMenuMgr->disableMapTouch();
    mCollectButton->disableTouch();
    position.x = 94.0f;
    position.y = -108.0f;
    mItemMenu->guideToItem(&position, (mShownFlags & 1) != 0 ? 1 : 0);
}

void MainSystemBase::enterStepWarpOpen()
{
    mStepTimer = 0;
}
