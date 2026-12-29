#include "Gfx/EffectLightStates.hpp"

#include "Actor/Object/ObjFirePillar.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Gfx/EffectLightInfo.hpp"
#include "Gfx/EffectLightKind.hpp"
#include "Gfx/MosaicCaptureFrames.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

// Kinds by the names of their lights: 0 hit_swordA, 1 hit_swordB, 2 rebound_swordA, 3 rebound_swordB, 4 rebound_shield, 5 hit_stamp, 6 getevent_normal, 7 rodfire, 8 rodfire_snow, 9 kandelaar, 10 rodfire, 11 and 12 treasurebox, 13 rodfireball, 14 rodfireball_snow, 15 flash.
void EffectLight::start(EffectLightKind kind, sead::Vector3f* position)
{
    f32 x;
    EffectLightKind oldKind = mKind;
    if (oldKind == cEffectLightKind_None || (u32)(u8)sEffectLightInfos[oldKind].mPriority <= (u32)(u8)sEffectLightInfos[kind].mPriority) {
        mKind = kind;
        mOwnerId = 0;
        mPosition.x = position->x;
        mPosition.y = position->y;
        mPosition.z = position->z;
        mStateMachine.change(1);
    }
}

void EffectLight::executeFadeIn()
{
    EffectLightKind kind = mKind;
    bool isLoop = sEffectLightInfos[kind].mIsLoop;
    LightSet* sources = mSources;
    LightSet* lights = mLights;
    s8 lightIndex = mLightIndices[safeIndex(kind, 16)];
    f32 rate = (f32)(s32)((s32)mStateMachine.mTimer + 1) / (f32)(kind == cEffectLightKind_Flash ? 0x3C : (kind == cEffectLightKind_TreasureFocus ? 0x1E : (isLoop ? 8 : 3)));
    (lights->mLights.mPtrNum != 0 ? (Light*)*lights->mLights.ptrs() : NULL)->lerp((Light*)field<s32>(sources->mLights.at(lightIndex), 0x6C), true, rate);
    mIsOff = true;
    if (rate >= 1.0f) {
        EffectLightKind shownKind = mKind;
        if (!sEffectLightInfos[shownKind].mIsLoop) {
            mStateMachine.change(3);
            return;
        }
        mStateMachine.change(2);
    }
}

void EffectLight::executeManual()
{
    bool isSetByEffect = mIsSetByEffect;
    mIsOff = true;
    if (isSetByEffect) return;
    mStateMachine.change(0);
}

void EffectLight::executeFadeOut()
{
    EffectLightKind kind = mKind;
    f32 frameNum = 30.0f;
    EffectLightKind v = kind;
    s32 v2 = 0xF;
    if (v != v2) {
        v = kind;
        v2 = 0xC;
    }
    if (v != v2 && !sEffectLightInfos[kind].mIsLoop) frameNum = 20.0f;
    LightSet* sources = mSources;
    LightSet* lights = mLights;
    s8 lightIndex = mLightIndices[safeIndex(kind, 16)];
    f32 rate = (f32)(s32)((s32)mStateMachine.mTimer + 1) / frameNum;
    (lights->mLights.mPtrNum != 0 ? (Light*)*lights->mLights.ptrs() : NULL)->fadeOut((Light*)field<s32>(sources->mLights.at(lightIndex), 0x6C), false, rate);
    mIsOff = true;
    if (rate >= 1.0f) mStateMachine.change(0);
}

void EffectLight::setPosition(EffectLightKind kind, s32* ownerId, sead::Vector3f* position)
{
    if (mKind == kind && mOwnerId == *ownerId) {
        mIsSetByEffect = true;
        mPosition.x = position->x;
        mPosition.y = position->y;
        mPosition.z = position->z;
    }
}

void EffectLight::enterLoop()
{

}
