#include "Cutscene/DemoAngleSettingCommand.hpp"

#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void DemoAngleSettingCommand::execute(DemoMgr* demoMgr)
{
    s32 actorIndex = mActorIndex;
    f32 frontTilt = flt(mFrontTilt);
    f32 backTilt = flt(mBackTilt);
    DemoActor* actor = demoMgr->mActors[safeIndex(actorIndex, 16)];
    if (actor) {
        (f32&)actor->mFrontTilt = frontTilt;
        (f32&)actor->mBackTilt = backTilt;
    }
}
