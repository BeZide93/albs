#include "Actor/Player/PlayerObject.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void SndObjPool::stop(const sead::SafeString& name, s32 delay, s32 fadeFrames)
{
    if (mUsed.mCount != 0) {
        s32 soundId = sSoundMgr->getSoundId(name);
        if (soundId != -1) {
            s32 offset = mUsed.mOffset;
            SndObj* sndObj = (SndObj*)((u8*)mUsed.mStartEnd.mNext + -offset);
            s32 next = field<s32>(sndObj, offset + 0x4);
            s32 listEnd = (s32)((u8*)this + -offset + 0x24);
            while ((u32)(s32)sndObj != (u32)listEnd) {
                if (!sndObj->isActive()) {
                    free(sndObj);
                } else if (sndObj->isPlaying(soundId)) {
                    sndObj->stopAfter(delay, fadeFrames);
                }
                sndObj = (SndObj*)(next - offset);
                next = field<s32>(next, 0x4);
            }
        }
    }
}

void SndObjPool::stopForStage(s32 fadeFrames)
{
    if (mUsed.mCount != 0) {
        s32 offset = mUsed.mOffset;
        SndObj* sndObj = (SndObj*)((u8*)mUsed.mStartEnd.mNext + -offset);
        s32 next = field<s32>(sndObj, offset + 0x4);
        s32 listEnd = (s32)((u8*)this + -offset + 0x24);
        while ((u32)(s32)sndObj != (u32)listEnd) {
            if (sndObj->isActive()) {
                u32 soundId = sndObj->getSoundId();
                s32 playerId = sSoundMgr->getPlayerId(soundId);
                if (playerId == 0x4000002 || playerId == 0x4000003 || sSoundMgr->hasSoundFlag(sndObj->getSoundId(), 16)) goto L2F;
                sndObj->stop(fadeFrames);
                if (fadeFrames != 0) goto L2F;
            }
            free(sndObj);
        L2F:;
            sndObj = (SndObj*)(next - offset);
            next = field<s32>(next, 0x4);
        }
    }
}
