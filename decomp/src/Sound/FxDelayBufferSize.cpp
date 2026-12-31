#include "Sound/FxDelay.hpp"
#include "Types.hpp"

u32 nw::snd::FxDelay::getWorkBufferSize()
{
    s32 lineFrames = mDelayFrames * mChannelNum;
    return lineFrames * 0x280 + 32;
}
