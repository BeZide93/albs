#include "Effect/EffectSystem.hpp"

#include "Actor/Npc/NpcHinox.hpp"
#include "Effect/Emitter.hpp"
#include "Effect/EventArgELink.hpp"
#include "Library/EffectEmitterSetFind.hpp"
#include "Library/EffectLibrarySystem.hpp"
#include "Library/EmitterCommands.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/ParticleDrawEnd.hpp"
#include "Library/ParticleEmission.hpp"
#include "Library/ParticleUpdates.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

bool nw::eft::System::createEmitterSetID(nw::eft::Handle* handle, sead::Matrix34f* mtx, s32 emitterSetId, s32 resourceId, u8 groupId, s32 emitterMask)
{
    s32 resource = (s32)mResources[resourceId];
    if (resource != 0) {
        if (field<s32>(field<s32>(resource, 0xC), 0x8) > emitterSetId) {
            sead::Random* emitterNum = nw::eft::getRandom();
            s32 i = mResources[resourceId]->mEmitterSets[emitterSetId].mEmitterNum;
            if (i <= mFreeEmitterNum) {
                nw::eft::EmitterSet* emitterSet = allocEmitterSet(handle);
                if (emitterSet) {
                    f32 m = mtx->m[0][1];
                    f32 m2 = mtx->m[0][2];
                    f32 randomValue = mtx->m[0][3];
                    f32 m4 = mtx->m[1][0];
                    f32 m5 = mtx->m[1][1];
                    f32 m6 = mtx->m[1][2];
                    f32 m7 = mtx->m[1][3];
                    emitterSet->mMatrixSRT.m[0][0] = mtx->m[0][0];
                    emitterSet->mMatrixSRT.m[0][1] = m;
                    emitterSet->mMatrixSRT.m[0][2] = m2;
                    emitterSet->mMatrixSRT.m[0][3] = randomValue;
                    emitterSet->mMatrixSRT.m[1][0] = m4;
                    emitterSet->mMatrixSRT.m[1][1] = m5;
                    emitterSet->mMatrixSRT.m[1][2] = m6;
                    emitterSet->mMatrixSRT.m[1][3] = m7;
                    copy<4>((void*)emitterSet->mMatrixSRT.m[2], (void*)mtx->m[2]);
                    f32 m8 = mtx->m[0][1];
                    f32 m9 = mtx->m[0][2];
                    f32 m10 = mtx->m[0][3];
                    f32 m11 = mtx->m[1][0];
                    f32 m12 = mtx->m[1][1];
                    f32 m13 = mtx->m[1][2];
                    f32 m14 = mtx->m[1][3];
                    emitterSet->mMatrixRT.m[0][0] = mtx->m[0][0];
                    emitterSet->mMatrixRT.m[0][1] = m8;
                    emitterSet->mMatrixRT.m[0][2] = m9;
                    emitterSet->mMatrixRT.m[0][3] = m10;
                    emitterSet->mMatrixRT.m[1][0] = m11;
                    emitterSet->mMatrixRT.m[1][1] = m12;
                    emitterSet->mMatrixRT.m[1][2] = m13;
                    emitterSet->mMatrixRT.m[1][3] = m14;
                    copy<4>((void*)emitterSet->mMatrixRT.m[2], (void*)mtx->m[2]);
                    s32 v = 0;
                    emitterSet->mMatrixScale.x = 1.0f;
                    emitterSet->mMatrixScale.y = 1.0f;
                    emitterSet->mMatrixScale.z = 1.0f;
                    emitterSet->mVolumeScale.x = 1.0f;
                    emitterSet->mVolumeScale.y = 1.0f;
                    emitterSet->mVolumeScale.z = 1.0f;
                    emitterSet->mEmissionScale.x = 1.0f;
                    emitterSet->mEmissionScale.y = 1.0f;
                    emitterSet->mParticleScale.x = 1.0f;
                    emitterSet->mParticleScale.y = 1.0f;
                    emitterSet->mStartFrame = 0;
                    emitterSet->mOwnParticleScale.y = 1.0f;
                    emitterSet->mOwnParticleScale.x = 1.0f;
                    emitterSet->mAlpha = 1.0f;
                    emitterSet->mColor.z = 1.0f;
                    emitterSet->mColor.y = 1.0f;
                    emitterSet->mColor.x = 1.0f;
                    emitterSet->mRandomSpeedRatio = 1.0f;
                    emitterSet->mDirectionSpeedRatio = 1.0f;
                    emitterSet->mOutwardSpeedRatio = 1.0f;
                    emitterSet->mAddedVelocity.z = 0.0f;
                    emitterSet->mAddedVelocity.y = 0.0f;
                    emitterSet->mAddedVelocity.x = 0.0f;
                    emitterSet->mHasDirection = false;
                    emitterSet->mIsFading = 0;
                    emitterSet->mIsCalcStopped = false;
                    emitterSet->mIsHidden = false;
                    emitterSet->mHasEndlessParticles = false;
                    emitterSet->mEmissionPointNum = 0;
                    emitterSet->unk285 = 128;
                    emitterSet->mParticleRotation.x = 0.0f;
                    emitterSet->mParticleRotation.y = 0.0f;
                    emitterSet->mParticleRotation.z = 0.0f;
                    s32 v2 = v;
                    do {
                        v2 += 2;
                        s32 v3 = (s32)((u8*)emitterSet + v * 4 + 0x4);
                        emitterSet->mEmitters[v] = NULL;
                        v += 2;
                        field<s32>(v3, 0x10) = 0;
                    } while ((u32)v2 < 16);
                    emitterSet->mCreateId = mCreateId;
                    emitterSet->mResourceId = resourceId;
                    emitterSet->mEmitterSetId = emitterSetId;
                    emitterSet->mNext = NULL;
                    emitterSet->mPrev = NULL;
                    emitterSet->mGroupId = groupId;
                    addEmitterSetToDrawList(emitterSet, groupId);
                    u32 index = emitterNum->mX;
                    emitterNum->mX = emitterNum->mY;
                    s32 v5 = index ^ index << 0xB;
                    emitterNum->mY = emitterNum->mZ;
                    u32 controller_ = emitterNum->mW;
                    emitterNum->mZ = controller_;
                    s32 v6 = controller_ ^ controller_ >> 0x13 ^ (v5 ^ (u32)v5 >> 8);
                    emitterNum->mW = v6;
                    s32 v7 = i - 1;
                    handle->mCreateId = mCreateId;
                    if (i - 1 >= 0) {
                        do {
                            if ((emitterMask & lsl(1, v7)) != 0) {
                                nw::eft::EmitterInstance* emitterInstance = allocEmitter(groupId);
                                if (!emitterInstance) break;
                                s32 emitterNum2 = emitterSet->mEmitterNum;
                                nw::eft::EmitterController* emitterController = &emitterSet->mControllers[v7];
                                nw::eft::EmitterData* data = mResources[resourceId]->mEmitterSets[emitterSetId].mEmitters[v7].mData;
                                emitterSet->mEmitterNum = emitterNum2 + 1;
                                emitterSet->mEmitters[emitterNum2] = emitterInstance;
                                emitterInstance->mController = emitterController;
                                emitterInstance->mEmitterSet = emitterSet;
                                emitterController->mEmitter = emitterInstance;
                                nw::eft::EmitterController* controller = emitterInstance->mController;
                                controller->mEmissionRatio = 1.0f;
                                controller->mIntervalRatio = 1.0f;
                                controller->mLifeRatio = 1.0f;
                                controller->mVisibilityFlags = 0x3F;
                                emitterInstance->mGroupId = groupId;
                                initializeEmitter(emitterInstance, data, resourceId, emitterSetId, v6, false);
                                if (emitterInstance->mData->mParticleLife == 0x7FFFFFFF) emitterSet->mHasEndlessParticles = true;
                            }
                            v7--;
                        } while (v7 >= 0);
                    }
                    emitterSet->mCreatedEmitterNum = emitterSet->mEmitterNum;
                    mActiveEmitterSetNum++;
                    mCreateId++;
                    resource = 1;
                    return resource;
                }
            }
        }
        resource = 0;
    }
    return resource;
}
