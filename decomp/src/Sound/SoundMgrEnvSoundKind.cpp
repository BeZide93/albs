#include "Library/VramArea.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "Sound/StageSoundKind.hpp"

bool SoundMgr::isEnvSoundKind(StageSoundKind kind)
{
    return mEnvSoundMgr->mKind == kind ? 1 : 0;
}
