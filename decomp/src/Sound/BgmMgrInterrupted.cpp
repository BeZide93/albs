#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 BgmMgr::getBgmPosition(const sead::SafeString& name)
{
    if (mPlaying.mCount != 0) {
        s32 offset = mPlaying.mOffset;
        Bgm* bgm = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset);
        s32 end = (s32)((u8*)this + -offset + 0x14);
        if ((u32)(s32)bgm != (u32)end) {
            while (!bgm->isPlaying(name)) {
                bgm = (Bgm*)(field<s32>(bgm, offset + 0x4) - offset);
                if ((u32)(s32)bgm == (u32)end) return -1;
            }
            return bgm->getPlaySamplePosition();
        }
    }
    return -1;
}

bool SoundMgr::isBgmInterruptedBy(const sead::SafeString& name)
{
    return mBgmMgr->isInterruptedBy(name);
}

bool BgmMgr::isInterruptedBy(const sead::SafeString& name)
{
    s32 soundId = sSoundMgr->getSoundId(name);
    if (soundId == -1) return false;
    return isInterruptedBy(soundId);
}

bool BgmMgr::isInterruptedBy(s32 soundId)
{
    if (mPlaying.mCount != 0) {
        s32 offset = mPlaying.mOffset;
        s32 bgm = (s32)((u8*)mPlaying.mStartEnd.mNext + -offset);
        s32 end = (s32)((u8*)this + -mPlaying.mOffset + 0x14);
        if (bgm != end) {
            while (field<u8>(bgm, 0x6A) == 0 || !((Bgm*)bgm)->isPlaying(soundId)) {
                bgm = field<s32>(bgm, offset + 0x4) - offset;
                if (bgm == end) return false;
            }
            return true;
        }
    }
    return false;
}
