#include "Cutscene/DemoChangeGAParamCommand.hpp"

#include "Actor/Boss/ObjMediumGanonBallChild.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern sead::Color4f* sDemoActorLights[10];

void DemoLightFades::startActorLight(sead::Color4f* color, s32 frameNum)
{
    f32 b;
    f32 r;
    f32 g;
    LightMgr* sLightMgr2 = sLightMgr;
    if (!sLightMgr2) return;
    f32 red = 0.0f;
    f32 green = red;
    f32 blue = red;
    f32 alpha = cColorElementMax;
    s32 i = 0;
    if (sLightMgr2->mTransitions.mPtrNum > 0) {
        s32 ptrNum = sLightMgr2->mTransitions.mPtrNum;
        for (;;) {
            void* transition = (u32)ptrNum > (u32)i ? sLightMgr2->mTransitions.mPtrs[i] : NULL;
            if (field<s16>(transition, 0x6) == -1) break;
            i++;
            if (ptrNum <= i) goto L24;
        }
        s32 startColor = field<s32>((u32)ptrNum > (u32)i ? sLightMgr2->mTransitions.mPtrs[i] : NULL, 0x8) + 0x18;
        red = field<f32>(startColor, 0x0);
        green = field<f32>(startColor, 0x4);
        blue = field<f32>(startColor, 0x8);
        alpha = field<f32>(startColor, 0xC);
    }
L24:;
    mIsActorLightFading = true;
    mActorLightFrameNum = frameNum;
    mActorLightFrame = 0;
    mActorLightStart.r = red;
    mActorLightStart.g = green;
    mActorLightStart.b = blue;
    mActorLightStart.a = alpha;
    r = color->r;
    g = color->g;
    b = color->b;
    mActorLightEnd.a = color->a;
    mActorLightEnd.r = r;
    mActorLightEnd.g = g;
    mActorLightEnd.b = b;
}

void DemoChangeGAParamCommand::execute(DemoMgr* demoMgr)
{
    s32 number = demoMgr->mNumber;
    s32 param = mParam;
    s32 frameNum = mFrameNum;
    if (sDemoActorLightNums[number] < (u32)param) return;
    ((DemoLightFades*)demoMgr->mLightFades)->startActorLight(&sDemoActorLights[number][param], frameNum);
}
