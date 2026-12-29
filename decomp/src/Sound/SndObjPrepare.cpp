#include "Sound/GameSound3DEngineAmbient.hpp"
#include "Sound/SndObjState.hpp"
#include "Types.hpp"

void SndObj::setPlayerId(u32 playerId)
{
    if (playerId > 0x4000001 && 0x400000B > playerId) {
        u32 enableFlags = mStartInfo.mEnableFlags;
        mStartInfo.mPlayerId = playerId;
        mStartInfo.mEnableFlags = enableFlags | 2;
    }
}

void SndObj::start(s32 delay)
{
    if (!mIsStarted) {
        if ((u32)delay >= 0x1000000) {
            mGroupDelay = 0;
        } else {
            mGroupDelay = delay;
            if (delay != 0) return;
        }
        if (mStartDelay == 0) startNow();
    }
}

nw::snd::SoundAmbientParam* SndObj::getAmbientParam()
{
    s32 sound = (s32)mHandle->mSound;
    if (sound != 0) sound += 0x30;
    return (nw::snd::SoundAmbientParam*)sound;
}
