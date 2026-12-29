#include "Menu/DemoSkipButton.hpp"

void DemoSkipButton::executeBtnIn()
{
    if (!mInOutAnim.isPlaying()) mStateMachine.change(cState_BtnWait);
}
