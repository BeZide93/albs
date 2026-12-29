#include "Sound/BgmPlayerDownResurge.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/Fader.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

// When the fairy has given the player hearts, the volume comes back.
void BgmMgr::executePlayerDownResurge()
{
    s32 life = sPlayerMgr->getLife();
    if (life == 0) return;
    (mVolumeFaders.at(1))->set(0x3C, 1.0f);
    ((StateMachine<EnvSoundMgr>*)&mStateMachine)->change(0);
    sSoundMgr->restoreStageSoundVolume(60.0f);
}
