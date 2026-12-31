#include "Cutscene/DemoChangeLightParamCommand.hpp"

#include "Cutscene/DemoLightFade.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/LightTransitionTable.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

extern DemoLightParam* sDemoLightParams[10];

void DemoLightFade::start(DemoLightFade* fades, DemoLightParam* param, s32 slot, s32 frameNum)
{
    s32 r10;
    s32 r11;
    s32 r14;
    s32 r5;
    LightSlot** p2;
    LightMgr* sLightMgr2 = sLightMgr;
    if (sLightMgr2) {
        if (slot >= 3) {
            LightTransition* transition = sLightMgr2->mTransition;
            LightSlot** p = &transition->mSlots[safeIndex(slot, 6)];
            if (!*p) return;
            p2 = &transition->mSlots[safeIndex(slot, 6)];
        } else {
            LightTransition* transition2 = sLightMgr2->mTransition;
            LightSlot** p3 = &transition2->mSlots[safeIndex(slot, 6)];
            if (!*p3) return;
            p2 = &transition2->mSlots[safeIndex(slot, 6)];
        }
        LightSet* lightSet = (*p2)->mLightSet;
        if (lightSet) {
            LightSet* light = lightSet->mLights.at(0);
            s32 diffuse = (((field<u8>(light, 0x37) | r5 & ~0xFF) & ~0xFF00 | field<u8>(light, 0x36) << 8 & 0xFF00) & ~0xFF0000 | field<u8>(light, 0x35) << 16 & 0xFF0000) & 0xFFFFFF | field<u8>(light, 0x34) << 0x18;
            s32 ambient = (((field<u8>(light, 0x33) | r10 & ~0xFF) & ~0xFF00 | field<u8>(light, 0x32) << 8 & 0xFF00) & ~0xFF0000 | field<u8>(light, 0x31) << 16 & 0xFF0000) & 0xFFFFFF | field<u8>(light, 0x30) << 0x18;
            s32 specular0 = (((field<u8>(light, 0x3B) | r11 & ~0xFF) & ~0xFF00 | field<u8>(light, 0x3A) << 8 & 0xFF00) & ~0xFF0000 | field<u8>(light, 0x39) << 16 & 0xFF0000) & 0xFFFFFF | field<u8>(light, 0x38) << 0x18;
            s32 specular1 = (((field<u8>(light, 0x3F) | r14 & ~0xFF) & ~0xFF00 | field<u8>(light, 0x3E) << 8 & 0xFF00) & ~0xFF0000 | field<u8>(light, 0x3D) << 16 & 0xFF0000) & 0xFFFFFF | field<u8>(light, 0x3C) << 0x18;
            s32 lightNum = lightSet->mLights.mPtrNum;
            f32 near = field<f32>(lightSet->mLights.at(0), 0x54);
            LightSet* light2 = lightNum != 0 ? *lightSet->mLights.ptrs() : NULL;
            if ((u32)slot < 6) fades = &fades[slot];
            f32 x2 = field<f32>(light2, 0x58);
            fades->mIsActive = true;
            fades->mFrameNum = frameNum;
            fades->mFrame = 0;
            field<s32>(fades, 0x0) = diffuse;
            field<s32>(fades, 0x4) = ambient;
            field<s32>(fades, 0x8) = specular0;
            field<s32>(fades, 0xC) = specular1;
            fades->mStartNear = near;
            fades->mStartFar = x2;
            field<s32>(fades, 0x18) = field<s32>(param, 0x0);
            field<s32>(fades, 0x1C) = field<s32>(param, 0x4);
            field<s32>(fades, 0x20) = field<s32>(param, 0x8);
            field<s32>(fades, 0x24) = field<s32>(param, 0xC);
            fades->mEndNear = param->mNear;
            fades->mEndFar = param->mFar;
            fades->mHasDiffuse = diffuse != field<s32>(param, 0x0) ? 1 : 0;
            fades->mHasAmbient = ambient != field<s32>(param, 0x4) ? 1 : 0;
            fades->mHasSpecular0 = specular0 != field<s32>(param, 0x8) ? 1 : 0;
            fades->mHasSpecular1 = specular1 != field<s32>(param, 0xC) ? 1 : 0;
            fades->mHasRange = near != param->mNear || x2 != param->mFar ? 1 : 0;
        }
    }
}

void DemoChangeLightParamCommand::execute(DemoMgr* demoMgr)
{
    s32 number = demoMgr->mNumber;
    s32 param = mParam;
    s32 slot = mSlot;
    s32 frameNum = mFrameNum;
    if (sDemoLightParamNums[number] < (u32)param) return;
    DemoLightFade::start(&demoMgr->mLightFades[0], &sDemoLightParams[number][param], slot, frameNum);
}
