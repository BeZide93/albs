#include "Library/LinkListConstructors.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

void func_00118648();

nw::snd::internal::driver::HardwareManager::HardwareManager()
{
    mIsInitialized = false;
    mOutputMode = 1;
    mInterpolationType = 2;
    mMasterVolume.mOrigin = 0.0f;
    mMasterVolume.mTarget = 0.0f;
    mMasterVolume.mFrames = 0;
    mMasterVolume.mCounter = 0;
    __aeabi_vec_ctor_nocookie_nodtor((void*)mEffects, (void*)&nw::snd::internal::driver::constructFxList, 0xC, 2);
    __aeabi_vec_ctor_nocookie_nodtor((void*)mEffectTicks, (void*)&func_00118648, 8, 2);
    s32 i = 0;
    mMasterVolume.mOrigin = 1.0f;
    mMasterVolume.mTarget = 1.0f;
    mMasterVolume.mFrames = 0;
    mMasterVolume.mCounter = 0;
    do {
        s32 busSlot = (s32)((u8*)this + i * 16);
        field<f32>(busSlot, 0x14) = 1.0f;
        field<f32>(busSlot, 0x18) = 1.0f;
        field<s32>(busSlot, 0x1C) = 0;
        field<s32>(busSlot, 0x20) = 0;
        field<f32>(busSlot, 0x34) = 1.0f;
        field<f32>(busSlot, 0x38) = 1.0f;
        s32 busTimes = (s32)((u8*)this + i * 4);
        field<s32>(busSlot, 0x3C) = 0;
        field<s32>(busSlot, 0x40) = 0;
        s64* effectTicks = &mEffectTicks[i];
        field<s32>(busTimes, 0x6C) = 0;
        field<s32>(busTimes, 0x274) = 0;
        i++;
        field<s32>(effectTicks, 0x0) = 0;
        field<s32>(effectTicks, 0x4) = 0;
    } while (i < 2);
}
