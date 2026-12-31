#include "Raw.hpp"
#include "Save/SaveFilePlayer.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool SoundMgr::loadData(const sead::SafeString& name)
{
    bool isLoaded;
    const char* nameText = name.cstr();
    s32 itemId = ((nw::snd::MemorySoundArchive*)mPlayer->mDataMgr->getArchive())->getItemId(nameText);
    if (itemId == -1) {
        isLoaded = false;
    } else {
        isLoaded = mPlayer->mDataMgr->loadData(itemId, -1, 0, NULL);
    }
    return isLoaded;
}
