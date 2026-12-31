#include "Sound/AudioFxNwDelay.hpp"

#include "Library/Sound/FxDelayParam.hpp"
#include "Sound/FxDelay.hpp"
#include "Types.hpp"

bool sead::AudioFxNwDelay::assignWorkBuffer(void* buffer, u32 size)
{
    return mEffect->assignWorkBuffer(buffer, size);
}

bool nw::snd::FxDelay::assignWorkBuffer(void* buffer, u32 size)
{
    s32 isAssigned;
    if (buffer) {
        mWorkBuffer = buffer;
        mWorkBufferSize = size;
        isAssigned = 1;
    } else {
        isAssigned = 0;
    }
    return isAssigned;
}

void sead::AudioFxNwDelay::releaseWorkBuffer()
{
    mEffect->releaseWorkBuffer();
}

void nw::snd::FxDelay::releaseWorkBuffer()
{
    mWorkBuffer = NULL;
}

u32 sead::AudioFxNwDelay::getWorkBufferSize()
{
    return mEffect->getWorkBufferSize();
}

bool sead::AudioFxNwDelay::setParam(nw::snd::FxDelayParam* param)
{
    mParam = param;
    return mEffect->setParam(param);
}

nw::snd::FxDelay* sead::AudioFxNwDelay::getEffect()
{
    return mEffect;
}

nw::snd::FxDelayParam* sead::AudioFxNwDelay::getParam()
{
    return mParam;
}
