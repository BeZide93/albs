#include "Raw.hpp"
#include "Save/SaveFilePlayer.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "System/SafeString.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

bool SoundMgr::isSoundPlaying(sead::SafeString* name)
{
    const char* nameText = name->cstr();
    s32 itemId = ((nw::snd::MemorySoundArchive*)mPlayer->mDataMgr->getArchive())->getItemId(nameText);
    if (itemId == -1) return false;
    return mSndObjPool->isPlaying(itemId);
}
