#include "Sound/AudioFxNwReverb.hpp"

#include "Library/Sound/FxReverbParam.hpp"
#include "Sound/FxReverb.hpp"
#include "Types.hpp"

bool sead::AudioFxNwReverb::assignWorkBuffer(void* buffer, u32 size)
{
    return mEffect->assignWorkBuffer(buffer, size);
}

bool nw::snd::FxReverb::assignWorkBuffer(void* buffer, u32 size)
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

void sead::AudioFxNwReverb::releaseWorkBuffer()
{
    mEffect->releaseWorkBuffer();
}

void nw::snd::FxReverb::releaseWorkBuffer()
{
    mWorkBuffer = NULL;
}

u32 sead::AudioFxNwReverb::getWorkBufferSize()
{
    return mEffect->getWorkBufferSize();
}

bool sead::AudioFxNwReverb::setParam(nw::snd::FxReverbParam* param, s32 unused1, s32 unused2)
{
    mParam = param;
    return mEffect->setParam(param, unused1, unused2);
}

nw::snd::FxReverb* sead::AudioFxNwReverb::getEffect()
{
    return mEffect;
}

nw::snd::FxReverbParam* sead::AudioFxNwReverb::getParam()
{
    return mParam;
}
