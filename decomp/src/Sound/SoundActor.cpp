#include "Sound/StartInfo.hpp"

#include "Raw.hpp"
#include "Sound/SoundActor.hpp"
#include "Sound/SoundArchivePlayer.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

nw::snd::SoundActor::SoundActor()
{
    mSoundArchivePlayer = NULL;
    mVolume = 1.0f;
    mPitch = 1.0f;
    mPan = 0.0f;
    mIsActive = false;
    mIsFinalized = true;
}

s32 nw::snd::SoundActor::setupSoundImpl(nw::snd::SoundHandle* handle, u32 soundId, nw::snd::StartInfo* startInfo, s32 setupArg)
{
    s32 result;
    if (!mIsActive) {
        result = 16;
    } else {
        result = (u8)mSoundArchivePlayer->setupSoundImpl(handle, soundId, NULL, this, field<s8>(setupArg, 0x0), startInfo);
    }
    return result;
}

s32 nw::snd::SoundActor::setupSound(nw::snd::SoundHandle* handle, u32 soundId, bool isHeld, nw::snd::StartInfo* startInfo)
{
    s32 bc[1];
    field<u8>(bc, 0x0) = isHeld;
    return (u8)setupSoundImpl(handle, soundId, startInfo, (s32)bc);
}

s32 nw::snd::SoundActor::setupSoundWithAmbient(nw::snd::SoundHandle* handle, u32 soundId, nw::snd::StartInfo* startInfo, nw::snd::internal::AmbientInfo* ambientInfo, s32 setupArg)
{
    s32 result;
    if (!mIsActive) {
        result = 16;
    } else {
        result = (u8)mSoundArchivePlayer->setupSoundImpl(handle, soundId, ambientInfo, this, field<s8>(setupArg, 0x0), startInfo);
    }
    return result;
}
