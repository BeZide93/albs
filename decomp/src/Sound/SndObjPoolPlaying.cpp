#include "Sound/SndObjPoolPlaying.hpp"

#include "Raw.hpp"
#include "Sound/SndObjState.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool SoundMgr::isPlayingAnyWith(const sead::SafeString& text)
{
    return mSndObjPool->isPlayingAnyWith(text);
}

bool SndObjPool::isPlayingAnyWith(const sead::SafeString& text)
{
    if (mUsed.mCount != 0) {
        s32 offset = mUsed.mOffset;
        SndObj* sndObj = (SndObj*)((u8*)mUsed.mStartEnd.mNext + -offset);
        s32 end = (s32)((u8*)this + -mUsed.mOffset + 0x24);
        if ((u32)(s32)sndObj != (u32)end) {
            while (!sndObj->isNameContaining(text)) {
                sndObj = (SndObj*)(field<s32>(sndObj, offset + 0x4) - offset);
                if ((u32)(s32)sndObj == (u32)end) return false;
            }
            return true;
        }
    }
    return false;
}

bool SoundMgr::isSoundPlaying(s32 soundId)
{
    return mSndObjPool->isPlaying(soundId);
}

bool SndObjPool::isPlaying(s32 soundId)
{
    if (mUsed.mCount != 0) {
        s32 offset = mUsed.mOffset;
        SndObj* sndObj = (SndObj*)((u8*)mUsed.mStartEnd.mNext + -offset);
        s32 end = (s32)((u8*)this + -mUsed.mOffset + 0x24);
        if ((u32)(s32)sndObj != (u32)end) {
            while (!sndObj->isPlaying(soundId)) {
                sndObj = (SndObj*)(field<s32>(sndObj, offset + 0x4) - offset);
                if ((u32)(s32)sndObj == (u32)end) return false;
            }
            return true;
        }
    }
    return false;
}
