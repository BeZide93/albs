#include "Input/PadMgrPause.hpp"

#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void PadMgr::pausePad(s32 pad, s32 frames)
{
    s32 pauseFrames = mPauseFrames[pad];
    if (pauseFrames <= frames) pauseFrames = frames;
    mPauseFrames[pad] = pauseFrames;
    mPads[pad].unregister();
    if (field<u8>(this, 0x670) == 0 || pad != 2) return;
    mPads[2].setIdle();
}
