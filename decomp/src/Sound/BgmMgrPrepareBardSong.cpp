#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Library/BitFlagUtil.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "Save/HardModeCheck.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/Fader.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Types.hpp"

// Chooses a song at random that has not been played yet; how far the story is decides which there are.
void BgmMgr::prepareBardSong()
{
    s32 song;
    s32 isMountain;
    EventMgr* eventMgr = sEventMgr;
    if (eventMgr) {
        s32 firstSong = sSoundMgr->getSoundId("BGM_BARD_L_FIELD_LIGHT");
        s32 lastSong = sSoundMgr->getSoundId("BGM_BARD_D_FIELD_DARK") - 1;
        s32 hasDarkSongs = eventMgr->isFlagOn(0x1FE);
        if (!sPlayerMgr->isHardMode()) {
            if (hasDarkSongs == 0) {
                if (!eventMgr->isFlagOn(0x104)) lastSong = sSoundMgr->getSoundId("BGM_BARD_L_LENTO") - 1;
            } else if (!eventMgr->isFlagOn(0x258)) {
                lastSong = sSoundMgr->getSoundId("BGM_BARD_D_MOUNTAIN") - 1;
            } else {
                lastSong = sSoundMgr->getSoundId("BGM_BARD_B_DUNGEON_GANON") - 1;
            }
        } else {
            lastSong = sSoundMgr->getSoundId("BGM_BARD_END") - 1;
            hasDarkSongs = 1;
        }
        u32 index = 0;
        s32 songNum = lastSong - firstSong + 1;
        if ((s16)mBardSongCount > 0xA && (s32)sPadMgr->mRandom.getU32(0xA) == 0) {
            song = mBardFanfareL;
            if (hasDarkSongs != 0 && (s32)sPadMgr->mRandom.getU32(2) == 0) song = mBardFanfareD;
            mBardSongCount = 0;
        } else {
            index = sPadMgr->mRandom.getU32(songNum);
            song = index + firstSong;
            if (sead::BitFlagUtil::countOnBit(mPlayedBardSongs) < songNum) {
                s32 tryNum = 0;
                if ((s32)(mPlayedBardSongs & lsl(1, index)) != 0) {
                    for (;;) {
                        index = sPadMgr->mRandom.getU32(songNum);
                        tryNum++;
                        song = index + firstSong;
                        if (tryNum == songNum * 0xA) break;
                        if ((s32)(mPlayedBardSongs & lsl(1, index)) == 0) goto LA7;
                    }
                    while (mLastBardSong == song) {
                        index = sPadMgr->mRandom.getU32(songNum);
                        song = index + firstSong;
                    }
                }
            } else {
                mPlayedBardSongs = 0;
                while (mLastBardSong == song) {
                    index = sPadMgr->mRandom.getU32(songNum);
                    song = index + firstSong;
                }
            }
        }
    LA7:;
        mBardSongIndex = index;
        freeWaiting();
        mBardSong = song;
        if (sSoundMgr->getSoundId("BGM_BARD_D_MOUNTAIN") == song) {
            isMountain = 1;
        } else {
            isMountain = 0;
        }
        if (isMountain != 0 && (s32)sPadMgr->mRandom.getU32(0xA) == 0) mBardSong = sSoundMgr->getSoundId("BGM_BARD_D_MOUNTAIN_SP");
        prepare(sSoundMgr->getSoundName(mBardSong));
    }
}

void BgmMgr::resetFilters()
{
    mSoundPlayer->setBiquadFilter(2, 0.0f);
    mSoundPlayer->mLowPassFilterFrequency = 0.0f;
    mSoundPlayer->setFxSend(0, 0.0f);
    mSoundPlayer->setFxSend(1, 0.0f);
    mSoundPlayer->mMainSend = 0.0f;
    (mVolumeFaders.at(0))->set(0xA, 1.0f);
    mFlags &= ~1;
    if (mPlaying.mCount != 0) {
        s32 offset = mPlaying.mOffset;
        s32 end = (s32)((u8*)this + -offset + 0x14);
        Bgm* bgm = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset);
        while ((u32)(s32)bgm != (u32)end) {
            bgm->resetSurroundPan();
            bgm = (Bgm*)(field<s32>(bgm, offset + 0x4) - offset);
        }
    }
    if (mStopping.mCount != 0) {
        s32 stoppingOffset = mPlaying.mOffset;
        Bgm* stoppingBgm = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -stoppingOffset);
        s32 stoppingEnd = (s32)((u8*)this + -stoppingOffset + 0x14);
        while ((u32)(s32)stoppingBgm != (u32)stoppingEnd) {
            stoppingBgm->resetSurroundPan();
            stoppingBgm = (Bgm*)(field<s32>(stoppingBgm, stoppingOffset + 0x4) - stoppingOffset);
        }
    }
    sSoundMgr->setEnvFrontBypass(true);
}
