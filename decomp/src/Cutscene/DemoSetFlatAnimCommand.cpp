#include "Cutscene/DemoSetFlatAnimCommand.hpp"

#include "Cutscene/DemoMgr.hpp"
#include "Cutscene/DemoPainting.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void DemoSetFlatAnimCommand::execute(DemoMgr* demoMgr)
{
    s32 paintingIndex = mPaintingIndex;
    s32 anim = mAnim;
    s32 blendFrame = mBlendFrame;
    f32 nextAnim = flt(mNextAnim);
    f32 nextBlendFrame = flt(mNextBlendFrame);
    DemoPainting* painting = demoMgr->mPaintings[safeIndex(paintingIndex, 4)];
    if (painting) {
        if ((anim & 0x40000) == 0) {
            painting->playAnim(anim, blendFrame);
            (f32&)painting->mNextBaseAnim = nextAnim;
            (f32&)painting->mNextBaseAnimBlend = nextBlendFrame;
            return;
        }
        painting->playMaterialAnim((u16)anim, blendFrame);
        (f32&)painting->mNextMaterialAnim = nextAnim;
    }
}
