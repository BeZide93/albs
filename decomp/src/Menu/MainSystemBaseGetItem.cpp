#include "Layout/InOutWidget.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Types.hpp"

void MainSystemBase::openForGetItem(u8 kind)
{
    if ((u8)mState != 3 || (u8)mNextState != 3) return;
    if ((u8)mStateMachine.mState != 0) return;
    mGetItemKind = kind;
    mStateMachine.change(5);
}

void MainSystemBase::executeStepItemClose()
{
    if (mItemMenu->isClosed()) mStateMachine.change(0);
}

void MainSystemBase::executeStepWarpClose()
{
    if (sMenuMgr->isWarpChoicesClosed()) mStateMachine.change(0);
}
