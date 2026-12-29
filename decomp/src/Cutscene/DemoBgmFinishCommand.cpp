#include "Cutscene/DemoBgmFinishCommand.hpp"

#include "Cutscene/DemoMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "Types.hpp"

void SoundMgr::stopDemoBgm(s32 fadeFrames)
{
    if (!DemoMgr::isDemoStage()) return;
    mBgmMgr->stopAll(fadeFrames);
}

void DemoBgmFinishCommand::execute(DemoMgr* demoMgr)
{
    sSoundMgr->stopDemoBgm(mFadeOutFrames);
}
