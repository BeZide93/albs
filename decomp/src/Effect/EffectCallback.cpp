#include "Effect/EventArgELink.hpp"

#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/ObjFirePillar.hpp"
#include "Cutscene/DemoLinkSetLook.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Effect/EffectCallback.hpp"
#include "Effect/Emitter.hpp"
#include "Gfx/EffectLightKind.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/LightTransitionTable.hpp"
#include "Gfx/MosaicCaptureFrames.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/EffectEmitterSetFind.hpp"
#include "Library/EffectLibrarySystem.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/ParticleDrawEnd.hpp"
#include "Library/ParticleUpdates.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void LightMgr::lightEffect(sead::Color4f* color, sead::Vector3f* position, nw::eft::EmitterSet* emitterSet)
{
    sead::Vector3f direction;
    sead::Vector3f toLight;
    s32 isDark;
    s32 slotIndex;
    s32 flags = emitterSet->mSystem->mResources[emitterSet->mResourceId]->mEmitterSets[emitterSet->mEmitterSetId].mUserData;
    s32 usesActorLight = 32 & (u32)flags >> 16;
    if (usesActorLight != 0) usesActorLight = 1;
    s32 isBrightInDark = (s32)(128 & (u32)flags >> 16) != 0 ? 1 : 0;
    if (usesActorLight == 0) {
        slotIndex = getMainSlotIndex();
    } else {
        LightTransition* transition = mTransition;
        if (transition) {
            LightSlot* slots = transition->mSlots[3];
            if (slots) {
                slotIndex = slots->mIndex;
                goto L24;
            }
        }
        slotIndex = 3;
    }
L24:;
    LightSet* lightSet = mSlots[safeIndex(slotIndex, 0x33)].mLightSet;
    f32 scale = 1.0f;
    f32 brightness = 0.5f;
    LightSet* light = lightSet->mLights.at(0);
    sead::Color4f* slotColor = &mSlots[safeIndex(slotIndex, 0x33)].mColor;
    LightSlot* slot3 = &mSlots[safeIndex(slotIndex, 0x33)];
    if (slot3->mLightSet) {
        u8 lightKind = field<u8>(light, 0x28);
        f32 facing = 0.0f;
        if (lightKind == 9) {
            s32 flags2 = emitterSet->mSystem->mResources[emitterSet->mResourceId]->mEmitterSets[emitterSet->mEmitterSetId].mUserData;
            if ((s32)(64 & (u32)flags2 >> 16) == 0) {
                facing = mMainLightFacing;
            } else {
                sead::Matrix34f* viewMatrix = sWorldRenderer->getViewMatrix();
                facing = viewMatrix->m[0][2] * flt((s32)light->mLightBuffer[13]) + viewMatrix->m[1][2] * flt((s32)light->mLightBuffer[14]) + viewMatrix->m[2][2] * flt((s32)light->mLightBuffer[15]);
            }
        } else if (lightKind == 0xA || lightKind == 0xB) {
            sead::Matrix34f* cameraMatrix = sWorldRenderer->getViewMatrix();
            f32 viewZx = cameraMatrix->m[0][2];
            f32 viewZy = cameraMatrix->m[1][2];
            f32 viewZz = cameraMatrix->m[2][2];
            toLight.setSub(*position, *(sead::Vector3f*)&light->mLightBuffer[4]);
            direction = toLight;
            direction.normalize();
            facing = viewZx * direction.x + viewZy * direction.y + viewZz * direction.z;
        }
        brightness = scale;
        if (facing <= -1.0f) {
            brightness = 0.0f;
        } else if (!(facing >= scale)) {
            brightness = scale * (facing - -1.0f) / 2.0f + 0.0f;
        }
    }
    LightTransition* transition2 = mTransition;
    if (!transition2) {
        isDark = 0;
    } else {
        isDark = (s32)transition2->mDarkLights;
        if (isDark != 0) {
            isDark = field<s32>(isDark, 0x4);
            if (isDark != 0) {
                isDark = 1;
                goto L8C;
            }
        }
    }
    scale = mEffectLightParams.x;
L8C:;
    if ((isDark & isBrightInDark) != 0) {
        brightness = 0.5f;
        scale = 1.5f;
        if (transition2 && transition2->mDarkLights) {
        }
    }
    f32 ambientScale = 0.3f;
    color->r = (slotColor->r + ((f32)(u32)field<u8>(light, 0x34) + (f32)(u32)field<u8>(light, 0x38) * (isDark != 0 ? ambientScale : mEffectLightParams.y)) * brightness * 0.003921569f) * scale * color->r;
    color->g = (slotColor->g + ((f32)(u32)field<u8>(light, 0x35) + (f32)(u32)field<u8>(light, 0x39) * (isDark != 0 ? ambientScale : mEffectLightParams.y)) * brightness * 0.003921569f) * scale * color->g;
    u8 diffuseBlue = field<u8>(light, 0x36);
    u8 ambientBlue = field<u8>(light, 0x3A);
    if (isDark == 0) ambientScale = mEffectLightParams.y;
    color->b = (slotColor->b + ((f32)(u32)diffuseBlue + (f32)(u32)ambientBlue * ambientScale) * brightness * 0.003921569f) * scale * color->b;
}

void LightMgr::lightEmitterSet(nw::eft::EmitterSet* emitterSet)
{
    s32 color[4];
    sead::Vector3f position;
    f32 x;
    copy<4>(((sead::Color4f*)color), &emitterSet->mColor);
    position.x = emitterSet->mMatrixSRT.m[0][3];
    position.y = emitterSet->mMatrixSRT.m[1][3];
    position.z = emitterSet->mMatrixSRT.m[2][3];
    lightEffect(((sead::Color4f*)color), &position, emitterSet);
    copy<4>(&emitterSet->mColor, ((sead::Color4f*)color));
}

void LightMgr::darkenEmitterSet(nw::eft::EmitterSet* emitterSet)
{
    sead::Vector3f position;
    s32 color[4];
    f32 x;
    copy<4>(((sead::Color4f*)color), &emitterSet->mColor);
    position.x = emitterSet->mMatrixSRT.m[0][3];
    position.y = emitterSet->mMatrixSRT.m[1][3];
    position.z = emitterSet->mMatrixSRT.m[2][3];
    if (darkenEffect(((sead::Color4f*)color), &position, emitterSet)) copy<4>(&emitterSet->mColor, ((sead::Color4f*)color));
}

// Effects with one of two flags shine: they set an effect light from the color of their first particle.
void EffectCallback::applyLight(xlink::EventArgELink* arg)
{
    s32 particleColor[4];
    EffectLight** effectLight;
    f32 x;
    nw::eft::EmitterSet* emitterSet = arg->mEffect->mEmitterSet;
    s32 flags = (u32)emitterSet->mSystem->mResources[emitterSet->mResourceId]->mEmitterSets[emitterSet->mEmitterSetId].mUserData >> 16;
    if ((flags & 0x18) != 0 && emitterSet->mEmitterNum != 0) {
        emitterSet = (nw::eft::EmitterSet*)emitterSet->getAliveEmitter(0);
        nw::eft::EmitterSet* emitter = emitterSet;
        if (emitter) {
            nw::eft::Particle* emissionRatio = (nw::eft::Particle*)bits(emitter->mControllers[7].mEmissionRatio);
            if (emissionRatio) {
                if ((flags & 16) == 0) {
                    if ((flags & 8) == 0) return;
                    effectLight = &sLightMgr->mEffectLight;
                } else {
                    effectLight = &sLightMgr->mSecondEffectLight;
                }
                Light* light = (*effectLight)->setFromEffect(&emissionRatio->mWorldPosition);
                ((sead::Color4f*)particleColor)->r = 0.0f;
                ((sead::Color4f*)particleColor)->g = 0.0f;
                ((sead::Color4f*)particleColor)->b = 0.0f;
                ((sead::Color4f*)particleColor)->a = 1.0f;
                emissionRatio->calcColor(((sead::Color4f*)particleColor));
                f32 alpha = ((sead::Color4f*)particleColor)->a;
                if (alpha < 0.0f) {
                    alpha = 0.0f;
                } else if (alpha > 1.0f) {
                    alpha = 1.0f;
                }
                f32 diffuseRed = 0.0f + field<f32>(emitter->mControllers[6].mEmitter, 0x430) * alpha;
                if (diffuseRed < 0.0f) {
                    diffuseRed = 0.0f;
                } else if (diffuseRed > 1.0f) {
                    diffuseRed = 1.0f;
                }
                field<u8>(light, 0x34) = toUInt(diffuseRed * 255.0f);
                f32 diffuseGreen = 0.0f + field<f32>(emitter->mControllers[6].mEmitter, 0x434) * alpha;
                if (diffuseGreen < 0.0f) {
                    diffuseGreen = 0.0f;
                } else if (diffuseGreen > 1.0f) {
                    diffuseGreen = 1.0f;
                }
                field<u8>(light, 0x35) = toUInt(diffuseGreen * 255.0f);
                f32 diffuseBlue = 0.0f + field<f32>(emitter->mControllers[6].mEmitter, 0x438) * alpha;
                if (diffuseBlue < 0.0f) {
                    diffuseBlue = 0.0f;
                } else if (diffuseBlue > 1.0f) {
                    diffuseBlue = 1.0f;
                }
                field<u8>(light, 0x36) = toUInt(diffuseBlue * 255.0f);
                f32 ambientRed = 0.0f + field<f32>(emitter->mControllers[6].mEmitter, 0x440) * alpha;
                if (ambientRed < 0.0f) {
                    ambientRed = 0.0f;
                } else if (ambientRed > 1.0f) {
                    ambientRed = 1.0f;
                }
                field<u8>(light, 0x30) = toUInt(ambientRed * 255.0f);
                f32 ambientGreen = 0.0f + field<f32>(emitter->mControllers[6].mEmitter, 0x444) * alpha;
                if (ambientGreen < 0.0f) {
                    ambientGreen = 0.0f;
                } else if (ambientGreen > 1.0f) {
                    ambientGreen = 1.0f;
                }
                field<u8>(light, 0x31) = toUInt(ambientGreen * 255.0f);
                f32 ambientBlue = 0.0f + field<f32>(emitter->mControllers[6].mEmitter, 0x448) * alpha;
                if (ambientBlue < 0.0f) {
                    ambientBlue = 0.0f;
                } else if (ambientBlue > 1.0f) {
                    ambientBlue = 1.0f;
                }
                field<u8>(light, 0x32) = toUInt(ambientBlue * 255.0f);
                f32 specularRed = 0.0f + field<f32>(emitter->mControllers[6].mEmitter, 0x450) * alpha;
                if (specularRed < 0.0f) {
                    specularRed = 0.0f;
                } else if (specularRed > 1.0f) {
                    specularRed = 1.0f;
                }
                field<u8>(light, 0x38) = toUInt(specularRed * 255.0f);
                f32 specularGreen = 0.0f + field<f32>(emitter->mControllers[6].mEmitter, 0x454) * alpha;
                if (specularGreen < 0.0f) {
                    specularGreen = 0.0f;
                } else if (specularGreen > 1.0f) {
                    specularGreen = 1.0f;
                }
                field<u8>(light, 0x39) = toUInt(specularGreen * 255.0f);
                f32 specularBlue = 0.0f + field<f32>(emitter->mControllers[6].mEmitter, 0x458) * alpha;
                if (specularBlue < 0.0f) {
                    specularBlue = 0.0f;
                } else if (specularBlue > 1.0f) {
                    specularBlue = 1.0f;
                }
                field<u8>(light, 0x3A) = toUInt(specularBlue * 255.0f);
                f32 specular2Red = 0.0f + field<f32>(emitter->mControllers[6].mEmitter, 0x460) * alpha;
                if (specular2Red < 0.0f) {
                    specular2Red = 0.0f;
                } else if (specular2Red > 1.0f) {
                    specular2Red = 1.0f;
                }
                field<u8>(light, 0x3C) = toUInt(specular2Red * 255.0f);
                f32 specular2Green = 0.0f + field<f32>(emitter->mControllers[6].mEmitter, 0x464) * alpha;
                if (specular2Green < 0.0f) {
                    specular2Green = 0.0f;
                } else if (specular2Green > 1.0f) {
                    specular2Green = 1.0f;
                }
                field<u8>(light, 0x3D) = toUInt(specular2Green * 255.0f);
                f32 specular2Blue = 0.0f + field<f32>(emitter->mControllers[6].mEmitter, 0x468) * alpha;
                if (specular2Blue < 0.0f) {
                    specular2Blue = 0.0f;
                } else if (specular2Blue > 1.0f) {
                    specular2Blue = 1.0f;
                }
                field<u8>(light, 0x3E) = toUInt(specular2Blue * 255.0f);
                light->mAttenuationStart = emissionRatio->mScale.x;
                emitterSet = (nw::eft::EmitterSet*)bits(emissionRatio->mScale.y);
                light->mAttenuationEnd = flt((s32)emitterSet);
            }
        }
    }
}

// The color the emitter set had without the light is kept in EffectMgr, so that it can be lit anew.
void EffectCallback::applySceneLight(xlink::EventArgELink* arg)
{
    nw::eft::EmitterSet* emitterSet = arg->mEffect->mEmitterSet;
    EventPlayer* player = arg->mUser->mPlayer;
    f32 red = emitterSet->mColor.x;
    f32 green = emitterSet->mColor.y;
    f32 blue = emitterSet->mColor.z;
    f32 alpha = emitterSet->mAlpha;
    player->lightEmitterSet(emitterSet);
    s32 emitterNum = emitterSet->mEmitterNum;
    if (emitterNum > 0) {
        s32 groupId = (u8)emitterSet->mGroupId;
        if (groupId != 0) {
            if (groupId != 1) {
                if (groupId != 9 || (s32)((u32)emitterSet->mSystem->mResources[emitterSet->mResourceId]->mEmitterSets[emitterSet->mEmitterSetId].mUserData >> 16 & 2) == 0) return;
            } else if ((s32)((u32)emitterSet->mSystem->mResources[emitterSet->mResourceId]->mEmitterSets[emitterSet->mEmitterSetId].mUserData >> 16 & 2) == 0) {
                return;
            }
        } else if ((s32)((u32)emitterSet->mSystem->mResources[emitterSet->mResourceId]->mEmitterSets[emitterSet->mEmitterSetId].mUserData >> 16 & 2) == 0) {
            return;
        }
        LitEmitterSet** litSets = &sEffectMgr->mLitEmitterSets;
        LitEmitterSet* litSetNum = litSets[3];
        if ((s32)litSets[1] > (s32)litSetNum) {
            litSets[3] = (LitEmitterSet*)((u8*)litSetNum + 0x1);
            LitEmitterSet* litSetMax = litSets[1];
            LitEmitterSet* litSetBuffer = *litSets;
            s32 index = (s32)((u8*)litSetNum + (s32)litSets[2]);
            if ((s32)litSetMax <= index) index -= (s32)litSetMax;
            s32 offset = index * 3;
            field<s32>(litSetBuffer, offset * 8) = (s32)player;
            s32 litSet = (s32)((u8*)litSetBuffer + offset * 8);
            field<s32>(litSet, 0x4) = (s32)emitterSet;
            field<f32>(litSet, 0x8) = red;
            field<f32>(litSet, 0xC) = green;
            field<f32>(litSet, 0x10) = blue;
            field<f32>(litSet, 0x14) = alpha;
        }
    }
}

Light* EffectLight::setFromEffect(sead::Vector3f* position)
{
    f32 x;
    mKind = cEffectLightKind_Flash;
    mIsSetByEffect = true;
    mPosition.x = position->x;
    mPosition.y = position->y;
    mPosition.z = position->z;
    s8 lastState = mStateMachine.mState;
    if (lastState != 4) {
        if (lastState != -1) {
            StateMachine<EffectLight>::Exit* leaveFunctions = mStateMachine.mExit;
            if (field<s32>(leaveFunctions, lastState * 8) == 0) {
                s32 adjust = field<s32>(leaveFunctions, lastState * 8 + 0x4);
                if ((adjust & 1) == 0 || adjust == 0) goto L23;
            }
            (mStateMachine.mOwner->*leaveFunctions[lastState])(4);
        }
    L23:;
        EventPlayer* events = mStateMachine.mEvents;
        s32 previousState = (u8)mStateMachine.mState;
        mStateMachine.mState = 4;
        mStateMachine.mTimer = 0;
        mStateMachine.mPrevState = previousState;
        if (events) {
            const char* stateName = ((u32)field<s32>(this, 0x14) > 4 ? (sead::SafeString*)(field<s32>(this, 0x18) + 0x90) : (sead::SafeString*)field<s32>(this, 0x18))->cstr();
            mStateMachine.mEvents->start(stateName);
        }
        s8 state3 = mStateMachine.mState;
        StateMachine<EffectLight>::Enter* enterFunctions = mStateMachine.mEnter;
        if (field<s32>(enterFunctions, state3 * 8) == 0) {
            s32 adjust2 = field<s32>(enterFunctions, state3 * 8 + 0x4);
            if ((adjust2 & 1) == 0 || adjust2 == 0) goto L59;
        }
        (mStateMachine.mOwner->*enterFunctions[state3])();
    }
L59:;
    LightSet* light = mLights;
    s32 lightNum = light->mLights.mPtrNum;
    if (lightNum != 0) light = *light->mLights.ptrs();
    if (lightNum == 0) light = NULL;
    return (Light*)light;
}

void EventPlayer::lightEmitterSet(nw::eft::EmitterSet* emitterSet)
{
    s32 groupId = (u8)emitterSet->mGroupId;
    s32 flags = emitterSet->mSystem->mResources[emitterSet->mResourceId]->mEmitterSets[emitterSet->mEmitterSetId].mUserData;
    if (flags << 0xF >= 0) sLightMgr->lightEmitterSet(emitterSet);
    if (groupId != 0 && groupId != 1 && groupId != 9) return;
    sLightMgr->darkenEmitterSet(emitterSet);
}

void EffectCallback::onEvent(xlink::EventArgELink* arg)
{
    arg->mUser->mPlayer->playEffectSound(arg);
}

// Counts only emitters that are still alive.
nw::eft::EmitterInstance* nw::eft::EmitterSet::getAliveEmitter(s32 index)
{
    s32 aliveNum = 0;
    s32 createdEmitterNum = mCreatedEmitterNum;
    s32 emitterIndex = aliveNum;
    if (createdEmitterNum > 0) {
        s32 createId = mCreateId;
        for (;;) {
            nw::eft::EmitterInstance* emitter = mEmitters[emitterIndex];
            if (emitter->mCreateId == createId && emitter->mCalc) {
                if (aliveNum == index) break;
                aliveNum++;
            }
            emitterIndex++;
            if (createdEmitterNum <= emitterIndex) return NULL;
        }
        return mEmitters[emitterIndex];
    }
    return NULL;
}

void nw::eft::Particle::calcColor(sead::Color4f* color)
{
    nw::eft::EmitterInstance* emitter = mEmitter;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    f32 brightness = emitter->mData->mColorScale;
    f32 green = emitterSet->mColor.y * brightness;
    f32 setAlpha = emitterSet->mAlpha;
    f32 x2 = emitterSet->mColor.z * brightness;
    color->r = mColor.x * (emitterSet->mColor.x * brightness) * emitter->mColor.r;
    color->g = mColor.y * green * mEmitter->mColor.g;
    color->b = mColor.z * x2 * mEmitter->mColor.b;
    nw::eft::EmitterInstance* emitter2 = mEmitter;
    color->a = mAlpha * setAlpha * (emitter2->mFade * emitter2->mColor.a) * mFade;
}

void EffectCallback::postCreate(xlink::EventArgELink* arg)
{

}

bool EffectCallback::preCreate(xlink::EventArgELink* arg)
{
    return false;
}
