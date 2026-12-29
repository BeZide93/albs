#include "Resource/ResourceMgrLoad.hpp"

#include "Library/CompareText.hpp"
#include "Raw.hpp"
#include "Resource/Decompressor.hpp"
#include "Resource/GameResourceMgrFind.hpp"
#include "Resource/Path.hpp"
#include "Resource/ResourceFactory.hpp"
#include "Resource/ResourceMgr.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundPlayer.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "System/TaskMgr.hpp"
#include "Types.hpp"

sead::Resource* sead::ResourceMgr::tryLoad(GameLoadArg* arg, const sead::SafeString& factoryName, sead::Decompressor* decompressor)
{
    const char* stringTop;
    sead::Resource* result;
    sead::Decompressor* decompressor2 = decompressor;
    sead::FixedSafeString<32> extension;
    if (!decompressor2) {
        result = (sead::Resource*)sead::Path::getExt(&extension, arg->mPath);
        if (!result) return result;
        sead::ListNode* next = mDecompressors.mStartEnd.mNext;
        while ((s32)next != (s32)&mDecompressors) {
            if (!((sead::SafeString*)(field<s32>(next, 0x8) + 32))->isEqual(extension)) {
                next = next->mNext;
                continue;
            }
            decompressor2 = (sead::Decompressor*)field<s32>(next, 0x8);
            if (decompressor2) goto L14;
        L3F:;
            stringTop = extension.mStringTop;
            goto L40;
        }
        decompressor2 = NULL;
        goto L3F;
    }
L14:;
    stringTop = factoryName.mStringTop;
L40:;
    const char* resourceExtension = stringTop;
    sead::ResourceFactory* factory = arg->mFactory;
    if (!factory) factory = findFactory(resourceExtension);
    if (!decompressor2) return factory->tryLoad((sead::ResourceLoadArg*)arg);
    result = factory->tryLoadWithDecomp((sead::ResourceLoadArg*)arg, decompressor2);
    return result;
}

void nw::snd::SoundHandle::pause(s32 fadeFrames)
{
    nw::snd::internal::BasicSound* sound = mSound;
    if (!sound) return;
    sound->pause(true, fadeFrames);
}

void SndObj::applyPan(f32 pan)
{
    mHandle->setPan(pan);
}

void nw::snd::SoundHandle::setPan(f32 pan)
{
    nw::snd::internal::BasicSound* sound = mSound;
    if (!sound) return;
    sound->setPan(pan);
}

void nw::snd::SoundHandle::resume(s32 fadeFrames)
{
    nw::snd::internal::BasicSound* sound = mSound;
    if (!sound) return;
    sound->pause(false, fadeFrames);
}

void nw::snd::SoundHandle::setPitch(f32 pitch)
{
    nw::snd::internal::BasicSound* sound = mSound;
    if (!sound) return;
    sound->setPitch(pitch);
}

void Bgm::setVolume(s32 frames, f32 volume)
{
    mHandle.setVolume(frames, volume);
}

void nw::snd::SoundHandle::setVolume(s32 frames, f32 volume)
{
    nw::snd::internal::BasicSound* sound = mSound;
    if (!sound) return;
    sound->moveVolume(frames, volume);
}
