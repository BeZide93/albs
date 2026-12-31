#include "Raw.hpp"
#include "Save/SaveFilePlayer.hpp"
#include "Sound/AudioPlayer.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundArchivePlayer.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Sound/SoundPlayer.hpp"
#include "System/SafeString.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

s64 func_0056D3E4(void*, void*);

// The player after the one for the music.
nw::snd::SoundPlayer* SoundMgr::getSecondSoundPlayer()
{
    return ((nw::snd::SoundArchivePlayer&)*mPlayer).getSoundPlayer(0x4000001);
}

bool SoundMgr::isReadingRiddle()
{
    bool isReading;
    const char* riddleName = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("SE_S_READ_RIDDLE"))->cstr();
    s32 itemId = ((nw::snd::MemorySoundArchive*)mPlayer->mDataMgr->getArchive())->getItemId(riddleName);
    if (itemId == -1 || !mSndObjPool->isPlaying(itemId)) {
        const char* shortRiddleName = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("SE_S_READ_RIDDLE_S"))->cstr();
        s32 shortItemId = ((nw::snd::MemorySoundArchive*)mPlayer->mDataMgr->getArchive())->getItemId(shortRiddleName);
        if (shortItemId == -1) {
            isReading = false;
            return isReading;
        }
        isReading = mSndObjPool->isPlaying(shortItemId);
        if (!isReading) return isReading;
    }
    isReading = true;
    return isReading;
}

bool SoundMgr::hasSound(const sead::SafeString& name)
{
    s64 q1;
    const char* nameText = name.cstr();
    q1 = func_0056D3E4(mPlayer->mDataMgr->getArchive(), (void*)nameText);
    s32 itemId = (s32)q1;
    s32 itemId2 = (s32)(q1 >> 32);
    return itemId != -1 ? 1 : 0;
}
