#include "Sound/NewSoundListIsPlaying.hpp"

#include "Raw.hpp"
#include "Sound/SndObjState.hpp"
#include "Types.hpp"

bool NewSoundList::isPlaying(s32 soundId)
{
    if (mList.mCount != 0) {
        s32 offset = mOffset;
        SndObj* sndObj = (SndObj*)((u8*)mList.mStartEnd.mNext + -offset);
        if ((u32)(s32)sndObj != (u32)(s32)((u8*)this + -offset)) {
            while (!sndObj->isPlaying(soundId)) {
                sndObj = (SndObj*)(field<s32>(sndObj, offset + 0x4) - offset);
                if ((u32)(s32)sndObj == (u32)(s32)((u8*)this + -offset)) return false;
            }
            return true;
        }
    }
    return false;
}
