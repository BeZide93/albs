#include "Sound/PanParam.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Math/Acos.hpp"
#include "Math/FloatFunctions.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/GameSound3DEngineAmbient.hpp"
#include "Sound/Sound3DActorFinalize.hpp"
#include "Sound/Sound3DEngine.hpp"
#include "Sound/Sound3DListener.hpp"
#include "Sound/Sound3DManager.hpp"
#include "Types.hpp"

nw::snd::Sound3DEngine::Sound3DEngine()
{
    mPanParam.mStereoSpeakerAngle = 0.7853982f;
    mPanParam.mFrontSpeakerAngle = 0.5235988f;
    mPanParam.mRearSpeakerAngle = 2.0943952f;
    mPanParam.mSurroundPanOffset = 0.0f;
}

s32 nw::snd::Sound3DEngine::getAmbientPriority(nw::snd::Sound3DManager* manager, nw::snd::Sound3DParam* param, u32 soundId)
{
    nw::snd::SoundAmbientParam ambientParam;
    ambientParam.mVolume = 1.0f;
    ambientParam.mPitch = 1.0f;
    ambientParam.mPan = 0.0f;
    ambientParam.mSurroundPan = 0.0f;
    ambientParam.mFxSend = 0.0f;
    ambientParam.mLowPassFilterFrequency = 0.0f;
    ambientParam.mBiquadFilterValue = 0.0f;
    ambientParam.mPriority = 0;
    ambientParam.mBiquadFilterType = 0;
    ambientParam.mUserData = 0;
    s32 updateFlags = 0x1000000;
    if ((param->mControlFlags & 2) != 0) updateFlags |= 2;
    updateAmbientParam(manager, param, soundId, updateFlags, &ambientParam);
    return ambientParam.mPriority;
}

// With more than one listener, pan and pitch are left alone.
void nw::snd::Sound3DEngine::updateAmbientParam(nw::snd::Sound3DManager* manager, nw::snd::Sound3DParam* param, u32 soundId, s32 updateFlags, nw::snd::SoundAmbientParam* ambientParam)
{
    f32 b60;
    s32 b5c[2];
    s32 b54[3];
    sead::Vector3f direction;
    f32 b38;
    s32 b34[2];
    s32 flags = updateFlags;
    if ((flags & 1) != 0) ambientParam->mVolume = 0.0f;
    if ((flags & 2) != 0) ambientParam->mPriority = -manager->mMaxPriorityReduction;
    if ((flags & 16) != 0) ambientParam->mBiquadFilterValue = 0.0f;
    if (manager->mListenerList.mCount > 1) flags &= ~0x2C;
    nw::ut::internal::LinkListNode* next = manager->mListenerList.mNode.mNext;
    while (next != &manager->mListenerList.mNode) {
        f32 distance = 0.0f;
        nw::snd::Sound3DListener* sound3DListener = (nw::snd::Sound3DListener*)((u8*)next + -0x64);
        if ((flags & 0x33) != 0) {
            f32 x2 = param->mPosition.x - sound3DListener->mPosition.x;
            direction.x = x2;
            f32 x3 = param->mPosition.y - sound3DListener->mPosition.y;
            direction.y = x3;
            f32 x4 = param->mPosition.z - sound3DListener->mPosition.z;
            direction.z = x4;
            distance = __builtin_sqrtf(x2 * x2 + x3 * x3 + x4 * x4);
        }
        if ((flags & 3) == 0) {
            if ((flags & 0xC) == 0) goto L58;
        } else {
            nw::snd::Sound3DEngine::calculateVolumeAndPriority(manager, sound3DListener, param, distance, &b38, (s32*)b5c);
            if ((flags & 1) == 0) {
                if ((flags & 2) == 0) {
                    if ((flags & 0xC) == 0) goto L58;
                    goto L4A;
                }
            } else {
                f32 volume = ambientParam->mVolume;
                f32 x9 = b38;
                if (!(x9 < volume)) volume = x9;
                ambientParam->mVolume = volume;
                if ((flags & 2) == 0) {
                    if ((flags & 0xC) == 0) goto L58;
                    goto L4A;
                }
            }
            s32 priority = ambientParam->mPriority;
            s32 v4 = field<s32>(b5c, 0x0);
            if (v4 >= priority) priority = v4;
            ambientParam->mPriority = priority;
            if ((flags & 0xC) == 0) goto L58;
        }
    L4A:;
        field<s32>(b5c, 0x0) = (s32)&b38;
        nw::snd::Sound3DEngine::calculatePan(manager, sound3DListener, param, &mPanParam, (f32*)b54, (f32*)field<s32>(b5c, 0x0));
        if ((flags & 4) != 0) ambientParam->mPan = field<f32>(b54, 0x0);
        if ((flags & 8) != 0) ambientParam->mSurroundPan = b38;
    L58:;
        if ((flags & 32) != 0) {
            nw::snd::Sound3DEngine::calculatePitch(manager, sound3DListener, param, &direction, distance, (f32*)b34);
            ambientParam->mPitch = field<f32>(b34, 0x0);
        }
        if ((flags & 16) != 0) {
            nw::snd::Sound3DEngine::calculateBiquadFilterValue(manager, sound3DListener, param, &b60, distance);
            ambientParam->mBiquadFilterType = manager->mBiquadFilterType;
            f32 biquadFilterValue = ambientParam->mBiquadFilterValue;
            f32 x22 = b60;
            if (x22 < biquadFilterValue) x22 = biquadFilterValue;
            ambientParam->mBiquadFilterValue = x22;
        }
        next = next->mNext;
    }
}

void nw::snd::Sound3DEngine::updateAmbientParam(nw::snd::Sound3DManager* manager, nw::snd::Sound3DParam* param, u32 soundId, nw::snd::SoundAmbientParam* ambientParam)
{
    s32 v = 0;
    s32 controlFlags = param->mControlFlags;
    if ((controlFlags & 1) != 0) v = 1;
    if ((controlFlags & 2) != 0) v |= 2;
    if ((controlFlags & 4) != 0) v |= 4;
    if ((controlFlags & 8) != 0) v |= 8;
    u8 dopplerFactor = param->mDopplerFactor;
    if ((controlFlags & 16) != 0) v |= 16;
    if (dopplerFactor != 0) v |= 32;
    updateAmbientParam(manager, param, soundId, v, ambientParam);
}

void nw::snd::Sound3DEngine::vf00()
{

}

void nw::snd::Sound3DEngine::calculatePanFromAngle(sead::Vector3f* position, f32* outPan, f32* outSurroundPan, f32 interiorSize, f32 distance, f32 panRange, f32 frontAngle, f32 rearAngle, f32 surroundOffset)
{
    f32 angleBuffer;
    s32 distanceRatioBuffer[2];
    f32 pan;
    f32 surroundPan;
    nw::snd::Sound3DEngine::calculateAngleAndDistance(position, &angleBuffer, (f32*)distanceRatioBuffer, distance, interiorSize);
    f32 angleBuffer2 = angleBuffer;
    if (!(angleBuffer2 < -rearAngle)) {
        if ((u32)(s32)(s32)0xBFC90FDB >= (u32)bits(angleBuffer2)) {
            if (!(angleBuffer2 < -frontAngle)) {
                if (!(angleBuffer2 < frontAngle)) {
                    if (angleBuffer2 >= 1.5707964f) {
                        if (!(angleBuffer2 < rearAngle)) {
                            pan = nw::snd::interpolate(angleBuffer2, rearAngle, 3.1415927f, 1.0f, 0.0f);
                            surroundPan = 1.0f;
                        } else {
                            pan = 1.0f;
                            surroundPan = nw::snd::interpolate(angleBuffer2, 1.5707964f, rearAngle, 0.0f, 1.0f);
                        }
                    } else {
                        pan = 1.0f;
                        surroundPan = nw::snd::interpolate(angleBuffer2, frontAngle, 1.5707964f, -1.0f, 0.0f);
                    }
                } else {
                    surroundPan = -1.0f;
                    pan = nw::snd::interpolate(angleBuffer2, -frontAngle, frontAngle, -1.0f, 1.0f);
                }
            } else {
                pan = -1.0f;
                surroundPan = nw::snd::interpolate(angleBuffer2, -1.5707964f, -frontAngle, 0.0f, -1.0f);
            }
        } else {
            pan = -1.0f;
            surroundPan = nw::snd::interpolate(angleBuffer2, -rearAngle, -1.5707964f, 1.0f, 0.0f);
        }
    } else {
        pan = nw::snd::interpolate(angleBuffer2, -3.1415927f, -rearAngle, 0.0f, -1.0f);
        surroundPan = 1.0f;
    }
    f32 x24 = cosF(frontAngle);
    f32 x28 = (x24 + cosF(rearAngle)) * 0.5f;
    f32 x29 = cosF(rearAngle);
    f32 distanceRatio = field<f32>(distanceRatioBuffer, 0x0);
    f32 x34 = surroundPan * panRange * distanceRatio + x28 / (x28 - x29) * (1.0f - distanceRatio);
    *outPan = pan * panRange * distanceRatio;
    *outSurroundPan = x34 + 1.0f + surroundOffset;
}

void nw::snd::Sound3DEngine::calculateAngleAndDistance(sead::Vector3f* position, f32* outAngle, f32* outDistanceRatio, f32 distance, f32 interiorSize)
{
    f32 x3;
    f32 x2;
    f32 x = 0.0f;
    if (distance == x) {
        x2 = x;
        x3 = x;
    } else {
        f32 x4 = position->x;
        f32 z = position->z;
        f32 length = __builtin_sqrtf(x4 * x4 + x * x + z * z);
        if (length > interiorSize) {
            f32 scale = interiorSize / length;
            x4 = scale * x4;
            z = scale * z;
        }
        x3 = x;
        f32 x7 = __builtin_sqrtf(x4 * x4 + x * x + z * z);
        x = position->x * x7 / distance;
        x2 = position->z * x7 / distance;
    }
    *outAngle = atan2F(x, -x2);
    *outDistanceRatio = __builtin_sqrtf(x * x + x3 * x3 + x2 * x2) / interiorSize;
}

void nw::snd::Sound3DEngine::calculateBiquadFilterValue(nw::snd::Sound3DManager* manager, nw::snd::Sound3DListener* listener, nw::snd::Sound3DParam* param, f32* outValue, f32 distance)
{
    f32 maxVolumeDistance = listener->mMaxVolumeDistance;
    f32 value = 0.0f;
    f32 maxBiquadFilterValue = listener->mMaxBiquadFilterValue;
    if (distance > maxVolumeDistance) {
        value = (distance - maxVolumeDistance) / listener->mUnitDistance * listener->mUnitBiquadFilterValue;
        if (value > maxBiquadFilterValue) value = maxBiquadFilterValue;
    }
    *outValue = value;
}

void nw::snd::Sound3DEngine::calculateVolumeAndPriority(nw::snd::Sound3DManager* manager, nw::snd::Sound3DListener* listener, nw::snd::Sound3DParam* param, f32 distance, f32* volume, s32* priority)
{
    f32 maxVolumeDistance = listener->mMaxVolumeDistance;
    s32 maxPriorityReduction = manager->mMaxPriorityReduction;
    f32 ratio = 1.0f;
    f32 unitDistance = listener->mUnitDistance;
    f32 decayRatio = param->mDecayRatio;
    u8 decayCurve = param->mDecayCurve;
    if (distance > maxVolumeDistance) {
        if (decayCurve == 1) {
            ratio = powf(decayRatio, (distance - maxVolumeDistance) / unitDistance);
        } else if (decayCurve == 2) {
            ratio = 1.0f - (distance - maxVolumeDistance) / unitDistance * (1.0f - decayRatio);
            if (ratio < 0.0f) ratio = 0.0f;
        }
    }
    *volume = ratio;
    *priority = -toInt((1.0f - ratio) * (f32)maxPriorityReduction);
}

void nw::snd::Sound3DEngine::calculatePan(nw::snd::Sound3DManager* manager, nw::snd::Sound3DListener* listener, nw::snd::Sound3DParam* param, nw::snd::PanParam* panParam, f32* outPan, f32* outSurroundPan)
{
    sead::Vector3f position;
    f32 x;
    nn::math::VEC3Transform(&position, &listener->mMatrix, &param->mPosition);
    f32 x5 = position.x;
    f32 y = position.y;
    f32 z = position.z;
    nw::snd::Sound3DEngine::calculatePanFromAngle(&position, outPan, outSurroundPan, listener->mInteriorSize, __builtin_sqrtf(x5 * x5 + y * y + z * z), manager->mPanRange, panParam->mFrontSpeakerAngle, panParam->mRearSpeakerAngle, panParam->mSurroundPanOffset);
}

// The Doppler effect.
void nw::snd::Sound3DEngine::calculatePitch(nw::snd::Sound3DManager* manager, nw::snd::Sound3DListener* listener, nw::snd::Sound3DParam* param, sead::Vector3f* direction, f32 distance, f32* outPitch)
{
    f32 sourceSpeed;
    f32 x9;
    f32 x = 0.0f;
    f32 sonicVelocity = manager->mSonicVelocity;
    f32 x2 = direction->x;
    f32 y = direction->y;
    f32 z = direction->z;
    if (sonicVelocity == x) {
        *outPitch = 1.0f;
    } else {
        f32 x3 = x;
        if (distance > x3) {
            f32 x4 = 1.0f / distance;
            x2 *= x4;
            y *= x4;
            z *= x4;
        }
        f32 dopplerScale = (f32)(u32)param->mDopplerFactor * 0.03125f;
        if (!(distance > x3)) {
            f32 x6 = param->mVelocity.x;
            f32 y2 = param->mVelocity.y;
            f32 z2 = param->mVelocity.z;
            sourceSpeed = -__builtin_sqrtf(x6 * x6 + y2 * y2 + z2 * z2);
            f32 x8 = listener->mVelocity.x;
            f32 y3 = listener->mVelocity.y;
            f32 z3 = listener->mVelocity.z;
            x9 = __builtin_sqrtf(x8 * x8 + y3 * y3 + z3 * z3);
        } else {
            sourceSpeed = -(x2 * param->mVelocity.x + y * param->mVelocity.y + z * param->mVelocity.z);
            x9 = -(x2 * listener->mVelocity.x + y * listener->mVelocity.y + z * listener->mVelocity.z);
        }
        f32 scaledListenerSpeed = x9 * dopplerScale;
        f32 scaledSourceSpeed = sourceSpeed * dopplerScale;
        if (!(scaledListenerSpeed > sonicVelocity)) x = scaledSourceSpeed >= sonicVelocity ? 65535.0f : (sonicVelocity - scaledListenerSpeed) / (sonicVelocity - scaledSourceSpeed);
        *outPitch = x;
    }
}

f32 nw::snd::interpolate(f32 x, f32 x1, f32 x2, f32 y1, f32 y2)
{
    if (x1 != x2) return (y1 - y2) * x / (x1 - x2) + (x1 * y2 - x2 * y1) / (x1 - x2);
    return (y1 + y2) * 0.5f;
}
