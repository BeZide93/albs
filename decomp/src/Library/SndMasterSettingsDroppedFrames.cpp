#include "Library/SndMasterSettingsAuxEffects.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

void nn::snd::MasterSettings::updateDroppedFrameCount()
{
    s32 droppedFrameNum = sDspInterface.getDroppedFrameNum();
    if (droppedFrameNum >= 0) mDroppedFrameCount = droppedFrameNum + mDroppedFrameCount;
}
