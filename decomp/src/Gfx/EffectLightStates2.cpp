#include "Gfx/EffectLightStates2.hpp"

#include "Actor/Object/ObjFirePillar.hpp"
#include "Gfx/EffectLightKind.hpp"
#include "Gfx/MosaicCaptureFrames.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

void EffectLight::enterFadeIn()
{
    mIsApplied = false;
    EffectLightKind kind = mKind;
    LightSet* sources = mSources;
    LightSet* lights = mLights;
    s8 lightIndex = mLightIndices[safeIndex(kind, 16)];
    (lights->mLights.mPtrNum != 0 ? (Light*)*lights->mLights.ptrs() : NULL)->fadeOut((Light*)field<s32>(sources->mLights.at(lightIndex), 0x6C), true, 1.0f);
    LightSet* lights2 = mLights;
    field<u8>(lights2->mLights.at(0), 0x29) = 1;
}

void EffectLight::enterManual()
{
    mIsApplied = false;
    LightSet* lights = mLights;
    field<u8>(lights->mLights.at(0), 0x29) = 1;
}

void EffectLight::enterFadeOut()
{

}
