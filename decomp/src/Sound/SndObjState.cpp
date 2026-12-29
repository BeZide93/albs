#include "Sound/SndObjState.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Library/CompareText.hpp"
#include "Library/FallbackFont.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool SndObj::isPlaying(s32 soundId)
{
    u32 soundId2;
    s32 result;
    if (!mIsWaiting) {
        result = mHandle->isAttachedSound();
        if (result == 0) return result;
    }
    bool isAttached = mHandle->isAttachedSound();
    if (!isAttached) {
        soundId2 = mSoundId;
    } else {
        nw::snd::internal::BasicSound* sound = mHandle->mSound;
        soundId2 = sound ? (s32)sound->mSoundId : -1;
    }
    result = (s32)soundId2 == soundId || mBaseSoundId == soundId ? 1 : 0;
    return result;
}

bool SndObj::isActive()
{
    bool result;
    if (!mIsWaiting) {
        result = mHandle->isAttachedSound();
        if (!result) return result;
    }
    result = true;
    return result;
}

// Whether both have the same first characters, or are the same up to where they end before that.
static bool isEqual(const sead::SafeString& a, const sead::SafeString& b, s32 length)
{
    const char* top = a.cstr();
    const char* other = b.cstr();
    if (top == other) return true;
    if (length > sead::SafeString::cMaximumLength) length = sead::SafeString::cMaximumLength;
    for (s32 i = 0; i < length; i++) {
        if (a.mStringTop[i] == '\0' && other[i] == '\0') return true;
        if (a.mStringTop[i] == '\0' || other[i] == '\0' || a.mStringTop[i] != other[i]) return false;
    }
    return true;
}

// Where the text begins in the string, or -1.
static s32 findIndex(const sead::SafeString& string, const sead::SafeString& text)
{
    s32 length = string.calcLength();
    s32 textLength = text.calcLength();
    for (s32 i = 0; i <= length - textLength; i++) {
        if (isEqual(string.mStringTop + i, text, textLength)) return i;
    }
    return -1;
}

bool SndObj::isNameContaining(const sead::SafeString& text)
{
    if (!mIsWaiting && !mHandle->isAttachedSound()) return false;
    const char* soundName = sSoundMgr->getSoundName(mSoundId);
    if (soundName == NULL) return false;
    sead::FixedSafeString<64> name(soundName);
    return findIndex(name, text) != -1;
}

u32 SndObj::getSoundId()
{
    u32 soundId;
    bool isAttached = mHandle->isAttachedSound();
    if (!isAttached) {
        soundId = mSoundId;
    } else {
        nw::snd::internal::BasicSound* sound = mHandle->mSound;
        soundId = sound ? (s32)sound->mSoundId : -1;
    }
    return soundId;
}
