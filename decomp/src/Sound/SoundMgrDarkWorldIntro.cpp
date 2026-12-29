#include "Sound/SoundMgrDarkWorldIntro.hpp"

#include "Actor/AreaLoad.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Raw.hpp"
#include "Save/SaveFilePlayer.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "Sound/SoundPlayer.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern const char* sBgmFieldDarkName;
extern const char* sBgmFieldDarkFinalName;

s32 SoundMgr::getPlayerId(s32 soundId)
{
    nw::snd::SoundInfo soundInfo;
    u32 playerId = mPlayer->mDataMgr->getArchive()->readSoundInfo(soundId, &soundInfo);
    u32 isFound = playerId;
    if ((s32)isFound != 0) playerId = soundInfo.mPlayerId;
    if ((s32)isFound == 0) playerId = -1;
    return playerId;
}

bool SoundMgr::isPlayerPaused()
{
    return mPlayer->mIsPaused;
}

bool SoundMgr::isMissing(const sead::SafeString& name)
{
    s32 result;
    const char* nameText = name.cstr();
    if (((nw::snd::MemorySoundArchive*)mPlayer->mDataMgr->getArchive())->getItemId(nameText) == -1) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

// True where one arrives in the dark world from a dungeon that isn't finished yet.
bool SoundMgr::playsDarkWorldIntro(StageLocation* location)
{
    bool isDarkBgmPlaying;
    EventMgr* sEventMgr2 = sEventMgr;
    if (sEventMgr2) {
        if (!mBgmMgr->isPlaying(sead::SafeString(sBgmFieldDarkName)) && !mBgmMgr->isPlaying(sead::SafeString(sBgmFieldDarkIntroName))) {
            isDarkBgmPlaying = mBgmMgr->isPlaying(sead::SafeString(sBgmFieldDarkFinalName));
            if (!isDarkBgmPlaying) goto L23;
        }
        isDarkBgmPlaying = true;
    L23:;
        if (!isDarkBgmPlaying && location->mCourse == cCourse_FieldDark) {
            s32 stage = location->mStage;
            s16 entrance = location->mEntrance;
            if (stage == 0x12) {
                if (sEventMgr2->isFlagOn(0x20C) || entrance != 2) return false;
            } else if (stage >= 0x12) {
                if (stage == 0x1E) {
                    if (sEventMgr2->isFlagOn(0x26C)) return false;
                    if (entrance != 0xC) {
                        if (entrance > 0xC) {
                            if (entrance != 0xD && entrance != 0xF) return false;
                        } else if (entrance != 1 && entrance != 0xA && entrance != 0xB) {
                            return false;
                        }
                    }
                } else {
                    if (stage >= 0x1E) {
                        if (stage == 0x22) {
                            if (!sEventMgr2->isFlagOn(0x280) && (entrance == 0x14 || entrance == 1 || entrance == 2)) return true;
                            return false;
                        }
                        if (stage != 0x23) {
                            if (stage == 0x24 && !sEventMgr2->isFlagOn(0x26C) && (entrance == 3 || entrance == 1)) return true;
                            return false;
                        }
                        if (!sEventMgr2->isFlagOn(0x280) && entrance == 2) return true;
                    } else {
                        if (stage == 0x15) {
                            if (sEventMgr2->isFlagOn(0x20C) || entrance != 4) return false;
                            return true;
                        }
                        if (stage != 0x1B) {
                            if (stage == 0x1C) {
                                if (!sEventMgr2->isFlagOn(0x280) && (entrance == 5 || entrance == 3)) return true;
                                return false;
                            }
                            if (stage != 0x1D || sEventMgr2->isFlagOn(0x20C) || entrance != 0x14) return false;
                            return true;
                        }
                    }
                    if (sEventMgr2->isFlagOn(0x280) || entrance != 4) return false;
                }
            } else {
                switch (stage) {
                case 0:
                    if (sEventMgr2->isFlagOn(0x230) || entrance != 0x19) return false;
                    break;
                case 1:
                    if (sEventMgr2->isFlagOn(0x230) || entrance != 3) return false;
                    break;
                case 3:
                    if (sEventMgr2->isFlagOn(0x258) || (entrance != 3 && entrance != 7)) return false;
                    break;
                case 10:
                    if (sEventMgr2->isFlagOn(0x20B) || entrance != 3) return false;
                    break;
                case 11:
                    if (sEventMgr2->isFlagOn(0x20B) || entrance != 0x14) return false;
                    break;
                case 12:
                    if (sEventMgr2->isFlagOn(0x20C) || (entrance != 4 && entrance != 2)) return false;
                    break;
                case 14:
                    if (sEventMgr2->isFlagOn(0x20C) || entrance != 0) return false;
                    break;
                case 15:
                    if (sEventMgr2->isFlagOn(0x230) || entrance != 0xD) return false;
                    break;
                case 2: case 4: case 5: case 6: case 7: case 8: case 9: case 13: default:
                    return false;
                }
            }
            return true;
        }
    }
    return false;
}
