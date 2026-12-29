#include "Menu/SellKimoBtnIn.hpp"

#include "Menu/SellKimo.hpp"

void SellKimo::executeBtnIn()
{
    if (mButtonsOutAnim.isDone()) mStateMachine.change(cState_SelectWait);
}
