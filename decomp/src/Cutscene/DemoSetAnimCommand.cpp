#include "Cutscene/DemoSetAnimCommand.hpp"

#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void DemoSetAnimCommand::execute(DemoMgr* demoMgr)
{
    s32 actorIndex = mActorIndex;
    s32 anim = mAnim;
    s32 blendFrame = mBlendFrame;
    f32 nextAnim = flt(mNextAnim);
    f32 nextBlendFrame = flt(mNextBlendFrame);
    DemoActor* actor = demoMgr->mActors[safeIndex(actorIndex, 16)];
    if (actor) {
        if ((anim & 0x20000) != 0) {
            actor->playVisibilityAnim((u16)anim);
            return;
        }
        if ((anim & 0x40000) == 0) {
            actor->playAnim(anim, blendFrame);
            (f32&)actor->mNextBaseAnim = nextAnim;
            (f32&)actor->mNextBaseAnimBlend = nextBlendFrame;
            return;
        }
        actor->playMaterialAnim((u16)anim, blendFrame);
        (f32&)actor->mNextMaterialAnim = nextAnim;
    }
}
