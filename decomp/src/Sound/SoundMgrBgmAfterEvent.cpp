#include "Raw.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void SoundMgr::playBgmAfterEvent(sead::SafeString* name, s32 delay)
{
    mBgmMgr->play(*name, delay, true, true);
    mEnvSoundMgr->onBgmPlayed();
}
