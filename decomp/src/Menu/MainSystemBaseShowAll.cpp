#include "Menu/MainSystemBase.hpp"
#include "Types.hpp"

void MainSystemBase::closeForGetItem()
{
    if ((u8)mState != 3 || (u8)mNextState != 3) return;
    if ((u8)mStateMachine.mState != 5) return;
    mStateMachine.change(0);
}

void MainSystemBase::showAll()
{
    showButtons();
    showRupeesAndBButton();
}
