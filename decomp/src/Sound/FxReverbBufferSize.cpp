#include "Sound/FxReverb.hpp"
#include "Types.hpp"

// How many frames of 160 samples last so long. One takes 4.888 ms, which is also the least that counts; as the game rounds
// toward zero, that gives no frame at all.
static u32 getFrameNum(u32 time)
{
    f32 ms = (f32)time;
    return ms > 4.888f ? (u32)(ms * 0.20458265f) : 0;
}

u32 nw::snd::FxReverb::getWorkBufferSize()
{
    u32 earlySize = getFrameNum(mParam.mEarlyReflectionTime) * 160 * sizeof(s32);
    u32 preDelaySize = getFrameNum(mParam.mPreDelayTime) * 160 * sizeof(s32);
    u32 combSize = (mFilterSize.mCombLengths[0] + mFilterSize.mCombLengths[1]) * sizeof(s32);
    u32 allPassSize = mFilterSize.mAllPassLength * sizeof(s32);
    return (earlySize + preDelaySize + combSize + allPassSize) * mChannelNum + 32;
}
