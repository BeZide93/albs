#include "Save/SaveFilePlayer.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

bool SoundMgr::readStreamSoundInfo(s32 soundId, nw::snd::StreamSoundInfo* out)
{
    return mPlayer->mDataMgr->getArchive()->readStreamSoundInfo(soundId, out);
}
