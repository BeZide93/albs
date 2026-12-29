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

void SEPlayer::playHeartRecover()
{
    s32 heartCount = mHeartCount;
    if (heartCount == 0 || (heartCount & 3) == 0) play(sead::SafeString("SE_S_HEART_RECOVER"));
    s32 heartCount2 = mHeartCount;
    mHeartTimer = 0x1E;
    mHeartCount = heartCount2 + 1;
}

bool SEPlayer::canPlay(s32 soundId)
{
    s32 result;
    s32 soundFlags;
    if (!mIsEnabled) {
        switch (sSoundMgr->getPlayerId(soundId) + (s32)(s32)0xFBFFFFFE) {
        case 0: case 1:
            break;
        case 3: case 4: case 5:
            result = unk85;
            if (result == 0) return result;
            break;
        case 2: default:
            goto L36;
        }
    }
    soundFlags = sSoundMgr->getSoundFlags(soundId);
    if ((soundFlags & 4) == 0) {
        if ((soundFlags & 1) == 0) {
            if ((soundFlags & 8) != 0) goto L3F;
        } else if (soundId != -1) {
            if (mSounds.mCount == 0) {
                if ((soundFlags & 8) != 0) goto L3F;
            } else {
                s32 soundsOffset = mSoundsOffset;
                s32 endObj = (s32)((u8*)this + -soundsOffset + 0x58);
                SndObj* sndObj = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset);
                if ((u32)(s32)sndObj == (u32)endObj) {
                    if ((soundFlags & 8) != 0) goto L3F;
                } else {
                    do {
                        if (sndObj->isPlaying(soundId)) goto L36;
                        sndObj = (SndObj*)(field<s32>(sndObj, soundsOffset + 0x4) - soundsOffset);
                    } while ((u32)(s32)sndObj != (u32)endObj);
                    if ((soundFlags & 8) != 0) goto L3F;
                }
            }
        } else if ((soundFlags & 8) != 0) {
            goto L3F;
        }
    } else {
        if (sSoundMgr->isSoundPlaying(soundId)) goto L36;
        if ((soundFlags & 8) != 0) goto L3F;
    }
    if ((soundFlags & 2) == 0) return true;
    stop(soundId, 0);
    return true;
L3F:;
    sSoundMgr->stopSound(soundId, 0);
    return true;
L36:;
    result = 0;
    return result;
}

SndObj* SEPlayer::hold(const sead::SafeString& name)
{
    s32 soundId = sSoundMgr->getSoundId(name);
    if (soundId == -1) return NULL;
    return hold(soundId);
}

SndObj* SEPlayer::hold(s32 soundId)
{
    SndObj* sndObj;
    SndObj* sndObj2;
    s32 isNew;
    if (!mIsEnabled) {
        s32 playerId = sSoundMgr->getPlayerId(soundId);
        if (playerId != 0x4000003) {
            if (playerId - 4 != 0x4000001 && playerId + (s32)(s32)0xFBFFFFFB != 1 && playerId + (s32)(s32)0xFBFFFFFB != 2) return NULL;
            sndObj = (SndObj*)unk85;
            if (!sndObj) return sndObj;
        }
    }
    if (mSounds.mCount != 0) {
        s32 soundsOffset = mSoundsOffset;
        s32 endObj = (s32)((u8*)this + -soundsOffset + 0x58);
        sndObj2 = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset);
        if ((u32)(s32)sndObj2 != (u32)endObj) {
            while (!sndObj2->isPlaying(soundId)) {
                sndObj2 = (SndObj*)(field<s32>(sndObj2, soundsOffset + 0x4) - soundsOffset);
                if ((u32)(s32)sndObj2 == (u32)endObj) goto L2C;
            }
            isNew = 0;
            if (sndObj2) goto L43;
        }
    }
L2C:;
    sndObj = sSoundMgr->allocateSndObj();
    sndObj2 = sndObj;
    if (!sndObj2) return sndObj;
    for (;;) {
        s32 node = (s32)((u8*)sndObj2 + mSoundsOffset);
        if (field<s32>(node, 0x4) == 0 && field<s32>(node, 0x0) == 0) break;
        sSoundMgr->freeSndObj(sndObj2);
        sndObj2 = sSoundMgr->allocateSndObj();
        if (!sndObj2) return NULL;
    }
    isNew = 1;
L43:;
    if (sndObj2->hold((nw::snd::SoundStartable*)this, soundId)) {
        if (isNew != 0) {
            mSounds.mStartEnd.insertFront((sead::ListNode*)((u8*)sndObj2 + mSoundsOffset));
            mSounds.mCount++;
        }
        sndObj = sndObj2;
        return sndObj;
    }
    if (isNew != 0) sSoundMgr->freeSndObj(sndObj2);
    return NULL;
}
