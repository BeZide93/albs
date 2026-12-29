#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/TouchButtonParts.hpp"
#include "Menu/Epilogue.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/WindowFocusCheck.hpp"

void Epilogue::executeInput()
{
    if (isWindowClicked(sWindowFocusMgr, mWindow) || (mTouchArea->mFlags & 4) != 0) {
        giveUpInput();
        mStateMachine.change(cState_End);
    }
}
