#include "Cutscene/DemoSetItemAnimCommand.hpp"

#include "Cutscene/DemoMgr.hpp"
#include "Cutscene/DemoModel.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void DemoSetItemAnimCommand::execute(DemoMgr* demoMgr)
{
    s32 propIndex = mPropIndex;
    s32 anim = mAnim;
    s32 blendFrame = mBlendFrame;
    f32 nextAnim = flt(mNextAnim);
    f32 nextBlendFrame = flt(mNextBlendFrame);
    DemoModel* demoModel = &demoMgr->mProps[safeIndex(propIndex, 6)];
    if ((anim & 0x20000) != 0) {
        demoModel->playVisibilityAnim((u16)anim);
        return;
    }
    if ((anim & 0x40000) != 0) {
        demoModel->playMaterialAnim((u16)anim, blendFrame);
        (f32&)demoModel->mNextMaterialAnim = nextAnim;
        return;
    }
    demoModel->playAnim((u16)anim, blendFrame);
    (f32&)demoModel->mNextBaseAnim = nextAnim;
    (f32&)demoModel->mNextBaseAnimBlend = nextBlendFrame;
}
