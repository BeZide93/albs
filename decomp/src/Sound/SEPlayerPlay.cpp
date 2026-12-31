#include "Actor/Player/PlayerObject.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "Sound/SoundSource.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void SEPlayer::stop(const sead::SafeString& name, s32 fadeFrames)
{
    s32 soundId = sSoundMgr->getSoundId(name);
    if (soundId == -1) return;
    stop(soundId, fadeFrames);
}

void SEPlayer::stop(s32 soundId, s32 fadeFrames)
{
    if (soundId == -1) return;
    if (mSounds.mCount != 0) {
        s32 soundsOffset = mSoundsOffset;
        SndObj* sndObj = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset);
        s32 node = field<s32>(sndObj, soundsOffset + 0x4);
        s32 endObj = (s32)((u8*)this + -soundsOffset + 0x58);
        while ((u32)(s32)sndObj != (u32)endObj) {
            if (sndObj->isActive()) {
                if (!sndObj->isPlaying(soundId)) goto L2A;
                sndObj->stop(fadeFrames);
                if (fadeFrames != 0) goto L2A;
            }
            ((sead::ListNode*)((u8*)sndObj + mSoundsOffset))->erase();
            mSounds.mCount--;
        L2A:;
            sndObj = (SndObj*)(node - soundsOffset);
            node = field<s32>(node, 0x4);
        }
    }
}

SndObj* SEPlayer::play(const sead::SafeString& name)
{
    s32 result;
    s32 soundId = sSoundMgr->getSoundId(name);
    if (soundId == -1) {
        result = 0;
    } else {
        if (canPlay(soundId)) {
            SndObj* sndObj = sSoundMgr->allocateSndObj();
            if (sndObj) {
                for (;;) {
                    s32 node = (s32)((u8*)sndObj + mSoundsOffset);
                    if (field<s32>(node, 0x4) == 0 && field<s32>(node, 0x0) == 0) break;
                    sSoundMgr->freeSndObj(sndObj);
                    sndObj = sSoundMgr->allocateSndObj();
                    if (!sndObj) goto L23;
                }
                if (sndObj->prepare((nw::snd::SoundStartable*)this, soundId)) {
                    mSounds.mStartEnd.insertFront((sead::ListNode*)((u8*)sndObj + mSoundsOffset));
                    mSounds.mCount++;
                    return sndObj;
                }
                sSoundMgr->freeSndObj(sndObj);
            }
        }
    L23:;
        result = 0;
    }
    return (SndObj*)result;
}

SndObj* SEPlayer::play(s32 soundId)
{
    SndObj* sndObj = (SndObj*)canPlay(soundId);
    if (sndObj) {
        SndObj* sndObj2 = sSoundMgr->allocateSndObj();
        if (sndObj2) {
            for (;;) {
                s32 node = (s32)((u8*)sndObj2 + mSoundsOffset);
                if (field<s32>(node, 0x4) == 0 && field<s32>(node, 0x0) == 0) break;
                sSoundMgr->freeSndObj(sndObj2);
                sndObj2 = sSoundMgr->allocateSndObj();
                if (!sndObj2) return NULL;
            }
            if (sndObj2->prepare((nw::snd::SoundStartable*)this, soundId)) {
                mSounds.mStartEnd.insertFront((sead::ListNode*)((u8*)sndObj2 + mSoundsOffset));
                mSounds.mCount++;
                sndObj = sndObj2;
                return sndObj;
            }
            sSoundMgr->freeSndObj(sndObj2);
        }
        return NULL;
    }
    return sndObj;
}
