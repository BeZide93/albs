#include "Cutscene/DemoChangeAlphaCommand.hpp"

#include "Actor/ActorModel.hpp"
#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Library/FallbackFont.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

// Fades the actor's alpha; without frames it changes at once, and a start below 0 means the alpha it has now.
void DemoActor::startFade(s32 frameNum, f32 start, f32 end)
{
    if (frameNum == 0) {
        mIsFading = false;
        mFade = end;
        mModel->setDrawAlpha(0, end);
        return;
    }
    if (start < 0.0f) start = mFade;
    mFadeFrame = 0;
    mFadeStart = start;
    mFadeEnd = end;
    mFadeFrameNum = frameNum;
    mIsFading = true;
}

void DemoChangeAlphaCommand::execute(DemoMgr* demoMgr)
{
    s32 actorIndex = mActorIndex;
    s32 frameNum = mFrameNum;
    f32 start = mStart;
    f32 end = mEnd;
    DemoActor* actor = demoMgr->mActors[safeIndex(actorIndex, 16)];
    if (!actor) return;
    actor->startFade(frameNum, start, end);
}
