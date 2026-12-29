#include "Gfx/LightCommandsSlot.hpp"

#include "Types.hpp"

RecordedLight::RecordedLight()
{
    mIsEnabled = false;
    mIsSpot = false;
}

LightCommandBuffer::LightCommandBuffer()
{
    mRanges = NULL;
    mRangeNum = 0;
    mLeftCommands = NULL;
    mRightCommands = NULL;
    mCommandSize = 0;
    unk14 = 0;
    unk18 = 0;
    mIsRecorded = false;
}
