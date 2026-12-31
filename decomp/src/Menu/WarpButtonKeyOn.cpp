#include "Menu/WarpButton.hpp"

void WarpButton::executeKeyOn()
{
    if (mAnim.isDone()) mStateMachine.change(cState_Decide);
}
