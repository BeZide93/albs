#include "Library/OffsetListConstruct.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void SoundMgr::stopSound(const sead::SafeString& name, s32 fadeFrames)
{
    mSndObjPool->stop(name, fadeFrames);
}

void SndObjPool::stop(const sead::SafeString& name, s32 fadeFrames)
{
    sead::OffsetListHead* count = (sead::OffsetListHead*)sSoundMgr->getSoundId(name);
    if ((s32)count != -1) {
        sead::OffsetListHead* soundId_ = count;
        count = (sead::OffsetListHead*)mUsed.mCount;
        if (count) {
            s32 offset = mUsed.mOffset;
            SndObj* sndObj = (SndObj*)((u8*)mUsed.mStartEnd.mNext + -offset);
            s32 next = field<s32>(sndObj, offset + 0x4);
            count = &mUsed;
            s32 listEnd = (s32)((u8*)count + -offset);
            while ((u32)(s32)sndObj != (u32)listEnd) {
                if (sndObj->isActive()) {
                    count = (sead::OffsetListHead*)sndObj->isPlaying((s32)soundId_);
                    if (!count) goto L29;
                    sndObj->stop(fadeFrames);
                    if (fadeFrames != 0) goto L29;
                }
                free(sndObj);
            L29:;
                sndObj = (SndObj*)(next - offset);
                next = field<s32>(next, 0x4);
            }
        }
    }
}

void SoundMgr::stopSound(s32 soundId, s32 fadeFrames)
{
    mSndObjPool->stop(soundId, fadeFrames);
}

void SndObjPool::stop(s32 soundId, s32 fadeFrames)
{
    if (mUsed.mCount != 0) {
        s32 offset = mUsed.mOffset;
        SndObj* sndObj = (SndObj*)((u8*)mUsed.mStartEnd.mNext + -offset);
        s32 next = field<s32>(sndObj, offset + 0x4);
        s32 listEnd = (s32)((u8*)this + -offset + 0x24);
        while ((u32)(s32)sndObj != (u32)listEnd) {
            if (sndObj->isActive()) {
                if (!sndObj->isPlaying(soundId)) goto L24;
                sndObj->stop(fadeFrames);
                if (fadeFrames != 0) goto L24;
            }
            free(sndObj);
        L24:;
            sndObj = (SndObj*)(next - offset);
            next = field<s32>(next, 0x4);
        }
    }
}
