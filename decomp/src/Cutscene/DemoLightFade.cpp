#include "Cutscene/DemoLightFade.hpp"

#include "Gfx/Color4u8.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/LightTransitionTable.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

void DemoLightFade::update(s32 slot)
{
    s32 specular1[1];
    s32 specular0[1];
    s32 ambient[1];
    s32 diffuse[1];
    f32 rate;
    LightSlot* lightSlot;
    s32 lightColors;
    if (mIsActive) {
        s32 frameNum = mFrameNum;
        s32 frame = mFrame + 1;
        mFrame = frame;
        if (frameNum > frame) {
            rate = (f32)frame / (f32)frameNum;
        } else {
            rate = 1.0f;
            mIsActive = false;
        }
        LightMgr* sLightMgr2 = sLightMgr;
        if (slot >= 3) {
            LightTransition* transition = sLightMgr2->mTransition;
            LightSlot** p = &transition->mSlots[safeIndex(slot, 6)];
            if (!*p) return;
            lightSlot = transition->mSlots[safeIndex(slot, 6)];
        } else {
            LightTransition* transition2 = sLightMgr2->mTransition;
            LightSlot** p2 = &transition2->mSlots[safeIndex(slot, 6)];
            if (!*p2) return;
            lightSlot = transition2->mSlots[safeIndex(slot, 6)];
        }
        LightSet* lightSet = lightSlot->mLightSet;
        if (lightSet) {
            if (lightSet->mLights.mPtrNum == 0) {
                lightColors = 0x30;
            } else {
                LightSet* p3 = *lightSet->mLights.ptrs();
                lightColors = (s32)&p3->mLightBuffer[9];
                if (!&p3->mLightBuffer[9]) return;
            }
            if (mHasDiffuse) {
                field<s32>(((sead::Color4u8*)diffuse), 0x0) = field<s32>(this, 0x0);
                ((sead::Color4u8*)diffuse)->setLerp((*(sead::Color4u8*)diffuse), mEndDiffuse, rate);
                field<u8>(lightColors, 0x4) = ((sead::Color4u8*)diffuse)->a;
                field<u8>(lightColors, 0x5) = ((sead::Color4u8*)diffuse)->b;
                field<u8>(lightColors, 0x6) = ((sead::Color4u8*)diffuse)->g;
                field<u8>(lightColors, 0x7) = ((sead::Color4u8*)diffuse)->r;
            }
            if (mHasAmbient) {
                field<s32>(((sead::Color4u8*)ambient), 0x0) = field<s32>(this, 0x4);
                ((sead::Color4u8*)ambient)->setLerp((*(sead::Color4u8*)ambient), mEndAmbient, rate);
                field<u8>(lightColors, 0x0) = ((sead::Color4u8*)ambient)->a;
                field<u8>(lightColors, 0x1) = ((sead::Color4u8*)ambient)->b;
                field<u8>(lightColors, 0x2) = ((sead::Color4u8*)ambient)->g;
                field<u8>(lightColors, 0x3) = ((sead::Color4u8*)ambient)->r;
            }
            if (mHasSpecular0) {
                field<s32>(((sead::Color4u8*)specular0), 0x0) = field<s32>(this, 0x8);
                ((sead::Color4u8*)specular0)->setLerp((*(sead::Color4u8*)specular0), mEndSpecular0, rate);
                field<u8>(lightColors, 0x8) = ((sead::Color4u8*)specular0)->a;
                field<u8>(lightColors, 0x9) = ((sead::Color4u8*)specular0)->b;
                field<u8>(lightColors, 0xA) = ((sead::Color4u8*)specular0)->g;
                field<u8>(lightColors, 0xB) = ((sead::Color4u8*)specular0)->r;
            }
            if (mHasSpecular1) {
                field<s32>(((sead::Color4u8*)specular1), 0x0) = field<s32>(this, 0xC);
                ((sead::Color4u8*)specular1)->setLerp((*(sead::Color4u8*)specular1), mEndSpecular1, rate);
                field<u8>(lightColors, 0xC) = ((sead::Color4u8*)specular1)->a;
                field<u8>(lightColors, 0xD) = ((sead::Color4u8*)specular1)->b;
                field<u8>(lightColors, 0xE) = ((sead::Color4u8*)specular1)->g;
                field<u8>(lightColors, 0xF) = ((sead::Color4u8*)specular1)->r;
            }
            if (mHasRange) {
                f32 startNear = mStartNear;
                f32 startFar = mStartFar;
                f32 x14 = mEndFar - startFar;
                field<f32>(lightSet->mLights.at(0), 0x54) = startNear + (mEndNear - startNear) * rate;
                field<f32>(lightSet->mLights.at(0), 0x58) = startFar + x14 * rate;
            }
            lightSet->mFlags |= 2;
        }
    }
}

DemoLightFade::DemoLightFade()
{
    mStartDiffuse.r = 0xFF;
    mStartDiffuse.g = 0;
    mStartDiffuse.b = 0;
    mStartDiffuse.a = 0;
    mStartAmbient.r = 0xFF;
    mStartAmbient.g = 0;
    mStartAmbient.b = 0;
    mStartAmbient.a = 0;
    mStartSpecular0.r = 0xFF;
    mStartSpecular0.g = 0;
    mStartSpecular0.b = 0;
    mStartSpecular0.a = 0;
    mStartSpecular1.r = 0xFF;
    mStartSpecular1.g = 0;
    mStartSpecular1.b = 0;
    mStartSpecular1.a = 0;
    mStartNear = 25.0f;
    mStartFar = 5.0f;
    mEndDiffuse.r = 0xFF;
    mEndDiffuse.g = 0;
    mEndDiffuse.b = 0;
    mEndDiffuse.a = 0;
    mEndAmbient.r = 0xFF;
    mEndAmbient.g = 0;
    mEndAmbient.b = 0;
    mEndAmbient.a = 0;
    mEndSpecular0.r = 0xFF;
    mEndSpecular0.g = 0;
    mEndSpecular0.b = 0;
    mEndSpecular0.a = 0;
    mEndSpecular1.r = 0xFF;
    mEndSpecular1.g = 0;
    mEndSpecular1.b = 0;
    mEndSpecular1.a = 0;
    mEndNear = 25.0f;
    mEndFar = 5.0f;
    mFrameNum = 0;
    mFrame = 0;
    mIsActive = false;
    mHasDiffuse = false;
    mHasAmbient = false;
    mHasSpecular0 = false;
    mHasSpecular1 = false;
    mHasRange = false;
}
