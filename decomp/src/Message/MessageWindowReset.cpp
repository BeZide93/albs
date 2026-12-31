#include "Message/MessageWindow.hpp"

void MessageWindow::executecBaseState_Reset()
{
    if (isReady()) mStateMachine.change(cState_cBaseState_RunMsg);
}
