#include "Sound/GameSound3DEngineParts.hpp"

#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/RayPlane.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudio3DMgr.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/GameSound3DEngine.hpp"
#include "Sound/GameSound3DEngineAmbient.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/Sound3DActorFinalize.hpp"
#include "Sound/Sound3DEngine.hpp"
#include "Sound/Sound3DListener.hpp"
#include "Sound/Sound3DManager.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern f32 data_006A36A8[];
extern s32 sAmbientPlaneNormalGuard;
extern sead::Vector3f sAmbientPlaneNormal;

GameSound3DEngine::GameSound3DEngine(GameAudio3DMgr* mgr, sead::Vector3f* viewDirection)
    : mFxSend(1.0f)
{
    mMgr = mgr;
    mViewDirection = viewDirection;
    mCenterHeight = 0.0f;
    mHalfWidthPerHeight = 0.29641333f;
    mHalfDepthPerHeight = 0.29641333f;
    mDefaultFxSend = 0.0f;
    mBaseFxSend = 0.0f;
    mIsScreenBased = true;
}

// Volume, pan and send go to their new values in small steps, except the first time.
void GameSound3DEngine::updateAmbientParam(nw::snd::Sound3DManager* manager, nw::snd::Sound3DParam* param, u32 soundId, s32 updateFlags, nw::snd::SoundAmbientParam* ambientParam)
{
    f32 bbc[32];
    f32 x10;
    s32 v4;
    s32 v5;
    f32 x34;
    f32 x39;
    s32 v25;
    f32 x43;
    f32 x45;
    s32 v13;
    s32 v14;
    f32 x50;
    f32 halfDepth;
    f32 height;
    f32 halfWidthPerHeight;
    f32 halfDepthPerHeight;
    f32 y;
    f32 z;
    f32 x = 0.0f;
    if (sCameraMgr && mMgr->mIsCameraKnown) {
        s32 v = 0;
        s32 v2 = v;
        bbc[10] = flt(v);
        if ((updateFlags & 0x1000000) != 0) {
            v = 1;
            v2 = v;
        } else if ((s32)ambientParam->mUserData == 0) {
            v = 1;
            ambientParam->mUserData = 1;
        }
        bbc[19] = flt(sSoundMgr->getSoundFlags(soundId));
        s32 v3 = v2;
        nw::snd::Sound3DListener* sound3DListener = (nw::snd::Sound3DListener*)((u8*)manager->mListenerList.mNode.mNext + -0x64);
        if (v3 == 0) bbc[10] = flt(1 & ~((u32)bits(bbc[19]) >> 0x1E));
        f32 distance = x;
        if ((bits(bbc[10]) | updateFlags & 0x3F) != 0) {
            f32 x3 = param->mPosition.x - sound3DListener->mPosition.x;
            bbc[11] = x3;
            f32 x4 = param->mPosition.y - sound3DListener->mPosition.y;
            bbc[12] = x4;
            f32 x5 = param->mPosition.z - sound3DListener->mPosition.z;
            bbc[13] = x5;
            distance = __builtin_sqrtf(x3 * x3 + x4 * x4 + x5 * x5);
        }
        f32 halfWidth = x;
        bool isScreenBased = mIsScreenBased;
        if (isScreenBased) {
            halfDepth = halfWidth;
            if ((updateFlags & 7) == 0) goto L50;
        } else {
            halfDepth = halfWidth;
            if (!isScreenBased) goto L50;
        }
        height = mCenterHeight - param->mPosition.y;
        halfWidthPerHeight = mHalfWidthPerHeight;
        halfDepthPerHeight = mHalfDepthPerHeight;
        if (!(height > x)) height = -height;
        halfWidth = halfWidthPerHeight * height;
        halfDepth = halfDepthPerHeight * height;
    L50:;
        f32 soundDistance = distance;
        if (!isScreenBased) {
            x10 = 0.2f;
            v4 = updateFlags & 3;
            v5 = (isScreenBased >= 0);
            if (v4 == 0) goto L101;
        } else {
            if ((sAmbientPlaneNormalGuard & 1) == 0 && __cxa_guard_acquire(&sAmbientPlaneNormalGuard) != 0) {
                sAmbientPlaneNormal.x = x;
                sAmbientPlaneNormal.y = 1.0f;
                sAmbientPlaneNormal.z = x;
            }
            copy<3>(&bbc[25], &sound3DListener->mPosition);
            f32 x11 = param->mPosition.x;
            y = param->mPosition.y;
            z = param->mPosition.z;
            f32 x12 = sAmbientPlaneNormal.x;
            bbc[21] = x12;
            f32 y2 = sAmbientPlaneNormal.y;
            bbc[22] = y2;
            f32 z2 = sAmbientPlaneNormal.z;
            bbc[23] = z2;
            bbc[24] = x12 * x11 + y2 * y + z2 * z;
            bbc[28] = 1.0f;
            sead::Vector3f* viewDirection = mViewDirection;
            copy<3>(&bbc[3], &bbc[25]);
            s32 x13 = bits(viewDirection->x);
            s32 y3 = bits(viewDirection->y);
            bbc[8] = viewDirection->z;
            bbc[6] = flt(x13);
            bbc[7] = flt(y3);
            s32 v6 = intersectRayPlane((Ray*)&bbc[3], (Plane*)&bbc[21], &bbc[28]);
            if (v6 == 1) {
                ((sead::Vector3f*)&bbc[29])->setMul(*mViewDirection, bbc[28]);
                copy<3>(&bbc[15], &bbc[29]);
                ((sead::Vector3f*)&bbc[25])->setAdd(*(sead::Vector3f*)&bbc[25], *(sead::Vector3f*)&bbc[15]);
            }
            f32 x25 = param->mPosition.x - bbc[25];
            f32 x26 = param->mPosition.z - bbc[27];
            f32 x27 = bbc[12];
            if ((bits(bbc[19]) & 0x20000000) == 0) {
                if (!(x25 < x)) {
                    if (!(halfWidth >= x25)) {
                        x25 -= halfWidth;
                        goto LA9;
                    }
                } else if (!(x25 >= -halfWidth)) {
                    x25 += halfWidth;
                    goto LA9;
                }
                x25 = x;
            LA9:;
                if (!(x26 < x)) {
                    if (!(halfDepth >= x26)) {
                        x26 -= halfDepth;
                        goto LB7;
                    }
                } else if (!(x26 >= -halfDepth)) {
                    x26 += halfDepth;
                    goto LB7;
                }
                x26 = x;
            }
        LB7:;
            if (!(x27 < x)) {
                soundDistance = __builtin_sqrtf(x25 * x25 + x * x + x26 * x26);
                x10 = 0.2f;
                v4 = updateFlags & 3;
                v5 = 0;
                if (v4 == 0) goto L101;
            } else {
                f32 x28 = 0.75f;
                s32 v7 = bits(bbc[19]) & 0x3C0000;
                s32 v8 = (u32)v7 >> 0x11 & 1;
                if ((s32)((u32)v7 >> 0x12) != 0) x28 = data_006A36A8[((u32)v7 >> 0x12)] * x28;
                soundDistance = __builtin_sqrtf(x25 * x25 + x27 * x28 * (x27 * x28) + x26 * x26);
                x10 = 0.2f;
                v4 = updateFlags & 3;
                v5 = (v8 != 0);
                if (v4 == 0) goto L101;
            }
        }
        nw::snd::Sound3DEngine::calculateVolumeAndPriority(manager, sound3DListener, param, soundDistance, &bbc[2], (s32*)&bbc[3]);
        if ((updateFlags & 1) == 0) {
            v4 = updateFlags & 2;
            v5 = (0 != 0);
            if (v4 == 0) goto L101;
        } else {
            if (v != 0) {
                ambientParam->mVolume = bbc[2];
            } else {
                f32 x33 = bbc[2];
                f32 volume = ambientParam->mVolume;
                if (x33 - volume > 0.2f) {
                    x34 = volume + x10;
                } else {
                    if (x33 - volume >= -0.2f) {
                        ambientParam->mVolume = x33;
                        goto LEA;
                    }
                    x34 = volume - x10;
                }
                ambientParam->mVolume = x34;
            }
        LEA:;
            s32 v11 = bits(ambientParam->mVolume);
            if (v11 < 0x3C23D70A) goto LEE;
            v4 = updateFlags & 2;
            v5 = ((u32)v11 >= 0x3C23D70A);
            if (v4 == 0) goto L101;
        }
        ambientParam->mPriority = bits(bbc[3]);
    L101:;
        s32 v12 = (v5 != 0);
        if ((updateFlags & 0xC) == 0) {
            v13 = updateFlags & 32;
            v14 = (v12 != 0);
            if (v13 == 0) goto L17F;
        } else {
            if (!mIsScreenBased) {
                bbc[0] = flt((s32)&bbc[3]);
                nw::snd::Sound3DEngine::calculatePan(manager, sound3DListener, param, &mPanParam, &bbc[4], (f32*)bits(bbc[0]));
                x39 = 0.4f;
                if ((updateFlags & 4) == 0) {
                    s32 v17 = (0 != 0);
                    if ((updateFlags & 8) != 0) goto L15E;
                    v13 = updateFlags & 32;
                    v14 = (v17 != 0);
                    if (v13 == 0) goto L17F;
                    goto L175;
                }
            } else {
                f32 x40 = bbc[11];
                f32 x41 = halfWidth * 1.5f;
                if (!(x40 >= x)) {
                    if (!(-halfWidth < x40)) {
                        if (!(x40 > -x41)) {
                            bbc[4] = -manager->mPanRange;
                            bbc[3] = x;
                            x39 = 0.4f;
                            if ((updateFlags & 4) != 0) goto L149;
                            s32 v18 = (0 != 0);
                            if ((updateFlags & 8) != 0) goto L15E;
                            v13 = updateFlags & 32;
                            v14 = (v18 != 0);
                            if (v13 == 0) goto L17F;
                            goto L175;
                        }
                        s32 panRange = bits(manager->mPanRange);
                        if (panRange <= 0x3F19999A) {
                            bbc[4] = -flt(panRange);
                            bbc[3] = x;
                            x39 = 0.4f;
                            if ((updateFlags & 4) != 0) goto L149;
                            s32 v19 = (((u32)panRange >= 0x3F19999A) != 0);
                            if ((updateFlags & 8) != 0) goto L15E;
                            v13 = updateFlags & 32;
                            v14 = (v19 != 0);
                            if (v13 == 0) goto L17F;
                            goto L175;
                        }
                        bbc[4] = (flt(panRange) - 0.6f) * (x40 + halfWidth) / (x41 - halfWidth) - 0.6f;
                        bbc[3] = x;
                        x39 = 0.4f;
                        if ((updateFlags & 4) != 0) goto L149;
                        s32 v20 = (((u32)panRange >= 0x3F19999A) != 0);
                        if ((updateFlags & 8) != 0) goto L15E;
                        v13 = updateFlags & 32;
                        v14 = (v20 != 0);
                        if (v13 == 0) goto L17F;
                        goto L175;
                    }
                } else if (!(x40 < halfWidth)) {
                    s32 panRange2 = bits(manager->mPanRange);
                    if (!(x41 > x40)) {
                        bbc[4] = flt(panRange2);
                        bbc[3] = x;
                        x39 = 0.4f;
                        if ((updateFlags & 4) != 0) goto L149;
                        s32 v22 = (0 != 0);
                        if ((updateFlags & 8) != 0) goto L15E;
                        v13 = updateFlags & 32;
                        v14 = (v22 != 0);
                        if (v13 == 0) goto L17F;
                        goto L175;
                    }
                    if (panRange2 <= 0x3F19999A) {
                        bbc[4] = flt(panRange2);
                        bbc[3] = x;
                        x39 = 0.4f;
                        if ((updateFlags & 4) != 0) goto L149;
                        s32 v23 = (((u32)panRange2 >= 0x3F19999A) != 0);
                        if ((updateFlags & 8) != 0) goto L15E;
                        v13 = updateFlags & 32;
                        v14 = (v23 != 0);
                        if (v13 == 0) goto L17F;
                        goto L175;
                    }
                    bbc[4] = (flt(panRange2) - 0.6f) * (x40 - halfWidth) / (x41 - halfWidth) + 0.6f;
                    bbc[3] = x;
                    x39 = 0.4f;
                    if ((updateFlags & 4) != 0) goto L149;
                    s32 v24 = (((u32)panRange2 >= 0x3F19999A) != 0);
                    if ((updateFlags & 8) != 0) goto L15E;
                    v13 = updateFlags & 32;
                    v14 = (v24 != 0);
                    if (v13 == 0) goto L17F;
                    goto L175;
                }
                bbc[4] = x40 * 0.6f / halfWidth;
                bbc[3] = x;
                x39 = 0.4f;
                if ((updateFlags & 4) == 0) {
                    s32 v21 = (0 != 0);
                    if ((updateFlags & 8) != 0) goto L15E;
                    v13 = updateFlags & 32;
                    v14 = (v21 != 0);
                    if (v13 == 0) goto L17F;
                    goto L175;
                }
            }
        L149:;
            v25 = v;
            if (v25 != 0) {
                ambientParam->mPan = bbc[4];
                if ((updateFlags & 8) == 0) {
                    v13 = updateFlags & 32;
                    v14 = (((u32)v25 >= 0) != 0);
                    if (v13 == 0) goto L17F;
                    goto L175;
                }
            } else {
                f32 x42 = bbc[4];
                f32 pan = ambientParam->mPan;
                s32 v26 = bits(x42 - pan);
                s32 v27 = 0x3ECCCCCD;
                if (v26 > v27) {
                    x43 = pan + x39;
                } else {
                    v26 = bits(x42 - pan);
                    v27 = (s32)(s32)0xBECCCCCD;
                    if ((u32)v26 <= (u32)v27) {
                        ambientParam->mPan = x42;
                        s32 v29 = ((u32)v26 >= (u32)v27);
                        if ((updateFlags & 8) != 0) goto L15E;
                        v13 = updateFlags & 32;
                        v14 = (v29 != 0);
                        if (v13 == 0) goto L17F;
                        goto L175;
                    }
                    x43 = pan - x39;
                }
                ambientParam->mPan = x43;
                s32 v28 = ((u32)v26 >= (u32)v27);
                if ((updateFlags & 8) == 0) {
                    v13 = updateFlags & 32;
                    v14 = (v28 != 0);
                    if (v13 == 0) goto L17F;
                    goto L175;
                }
            }
        L15E:;
            s32 v30 = v;
            s32 v31 = 0;
            f32 x44 = bbc[3] * x39;
            bbc[3] = x44;
            if (v30 == v31) {
                f32 surroundPan = ambientParam->mSurroundPan;
                v30 = bits(x44 - surroundPan);
                v31 = 0x3DCCCCCD;
                if (v30 > v31) {
                    x45 = surroundPan + 0.1f;
                } else {
                    v30 = bits(x44 - surroundPan);
                    v31 = (s32)(s32)0xBDCCCCCD;
                    if ((u32)v30 <= (u32)v31) goto L163;
                    x45 = surroundPan - 0.1f;
                }
                ambientParam->mSurroundPan = x45;
                v13 = updateFlags & 32;
                v14 = ((u32)v30 >= (u32)v31);
                if (v13 == 0) goto L17F;
                goto L175;
            }
        L163:;
            ambientParam->mSurroundPan = x44;
            v13 = updateFlags & 32;
            v14 = ((u32)v30 >= (u32)v31);
            if (v13 == 0) goto L17F;
        }
    L175:;
        nw::snd::Sound3DEngine::calculatePitch(manager, sound3DListener, param, (sead::Vector3f*)&bbc[11], distance, (f32*)bbc);
        ambientParam->mPitch = bbc[0];
    L17F:;
        if ((bits(bbc[10]) & ~v2) == 0) return;
        f32 baseFxSend = mBaseFxSend;
        if (!mIsScreenBased) {
            x = 10.0f;
            x50 = 20.0f;
        } else {
            x50 = 5.0f;
        }
        if (!(soundDistance <= x)) baseFxSend = soundDistance >= x50 ? baseFxSend + x10 : (soundDistance - x) * x10 / (x50 - x) + baseFxSend;
        if (baseFxSend > 1.0f) baseFxSend = 1.0f;
        if (v == 0) {
            f32 fxSend = ambientParam->mFxSend;
            f32 x51 = baseFxSend - fxSend;
            if (x51 > 0.05f) {
                baseFxSend = fxSend + 0.05f;
            } else if (x51 < -0.05f) {
                baseFxSend = fxSend - 0.05f;
            }
        }
        ambientParam->mFxSend = baseFxSend;
        return;
    }
LEE:;
    ambientParam->mVolume = x;
}

// Where a ray meets a plane: 1 if it does, 0 if not, 3 if it lies in the plane.
s32 intersectRayPlane(Ray* ray, Plane* plane, f32* t)
{
    return intersectRayPlaneImpl(ray, plane, t);
}
