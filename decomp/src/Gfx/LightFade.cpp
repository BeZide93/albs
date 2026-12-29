#include "Gfx/LightFade.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Camera/DirectCamera.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightType.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/ModelTexture.hpp"
#include "Gfx/MosaicCaptureFrames.hpp"
#include "Gfx/OffscreenMgrSetDepthBuffer.hpp"
#include "Gfx/RenderViewport.hpp"
#include "Gfx/StereoRenderCamera.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void Light::lerp(Light* target, bool copiesAttenuation, f32 rate)
{
    u8 v = field<u8>(this, 0x34);
    s32 v2 = toInt((f32)v + (f32)(field<u8>(target, 0x34) - v) * rate);
    if (v2 < 0) {
        v2 = 0;
    } else if (v2 > 0xFF) {
        v2 = 0xFF;
    }
    field<u8>(this, 0x34) = v2;
    u8 v3 = field<u8>(this, 0x35);
    s32 v4 = toInt((f32)v3 + (f32)(field<u8>(target, 0x35) - v3) * rate);
    if (v4 < 0) {
        v4 = 0;
    } else if (v4 > 0xFF) {
        v4 = 0xFF;
    }
    field<u8>(this, 0x35) = v4;
    u8 v5 = field<u8>(this, 0x36);
    s32 v6 = toInt((f32)v5 + (f32)(field<u8>(target, 0x36) - v5) * rate);
    if (v6 < 0) {
        v6 = 0;
    } else if (v6 > 0xFF) {
        v6 = 0xFF;
    }
    field<u8>(this, 0x36) = v6;
    u8 v7 = field<u8>(this, 0x30);
    s32 v8 = toInt((f32)v7 + (f32)(field<u8>(target, 0x30) - v7) * rate);
    if (v8 < 0) {
        v8 = 0;
    } else if (v8 > 0xFF) {
        v8 = 0xFF;
    }
    field<u8>(this, 0x30) = v8;
    u8 v9 = field<u8>(this, 0x31);
    s32 v10 = toInt((f32)v9 + (f32)(field<u8>(target, 0x31) - v9) * rate);
    if (v10 < 0) {
        v10 = 0;
    } else if (v10 > 0xFF) {
        v10 = 0xFF;
    }
    field<u8>(this, 0x31) = v10;
    u8 v11 = field<u8>(this, 0x32);
    s32 v12 = toInt((f32)v11 + (f32)(field<u8>(target, 0x32) - v11) * rate);
    if (v12 < 0) {
        v12 = 0;
    } else if (v12 > 0xFF) {
        v12 = 0xFF;
    }
    field<u8>(this, 0x32) = v12;
    u8 v13 = field<u8>(this, 0x38);
    s32 v14 = toInt((f32)v13 + (f32)(field<u8>(target, 0x38) - v13) * rate);
    if (v14 < 0) {
        v14 = 0;
    } else if (v14 > 0xFF) {
        v14 = 0xFF;
    }
    field<u8>(this, 0x38) = v14;
    u8 v15 = field<u8>(this, 0x39);
    s32 v16 = toInt((f32)v15 + (f32)(field<u8>(target, 0x39) - v15) * rate);
    if (v16 < 0) {
        v16 = 0;
    } else if (v16 > 0xFF) {
        v16 = 0xFF;
    }
    field<u8>(this, 0x39) = v16;
    u8 v17 = field<u8>(this, 0x3A);
    s32 v18 = toInt((f32)v17 + (f32)(field<u8>(target, 0x3A) - v17) * rate);
    if (v18 < 0) {
        v18 = 0;
    } else if (v18 > 0xFF) {
        v18 = 0xFF;
    }
    field<u8>(this, 0x3A) = v18;
    u8 v19 = field<u8>(this, 0x3C);
    s32 v20 = toInt((f32)v19 + (f32)(field<u8>(target, 0x3C) - v19) * rate);
    if (v20 < 0) {
        v20 = 0;
    } else if (v20 > 0xFF) {
        v20 = 0xFF;
    }
    field<u8>(this, 0x3C) = v20;
    u8 v21 = field<u8>(this, 0x3D);
    s32 v22 = toInt((f32)v21 + (f32)(field<u8>(target, 0x3D) - v21) * rate);
    if (v22 < 0) {
        v22 = 0;
    } else if (v22 > 0xFF) {
        v22 = 0xFF;
    }
    field<u8>(this, 0x3D) = v22;
    u8 v23 = field<u8>(this, 0x3E);
    s32 v24 = toInt((f32)v23 + (f32)(field<u8>(target, 0x3E) - v23) * rate);
    if (v24 < 0) {
        v24 = 0;
    } else if (v24 > 0xFF) {
        v24 = 0xFF;
    }
    LightType type = mType;
    field<u8>(this, 0x3E) = v24;
    if ((type == cLightType_Point || type == cLightType_Spot) && target->mType != cLightType_Directional) {
        if (!copiesAttenuation) {
            f32 attenuationStart = mAttenuationStart;
            mAttenuationStart = attenuationStart + (target->mAttenuationStart - attenuationStart) * rate;
            f32 attenuationEnd = mAttenuationEnd;
            mAttenuationEnd = attenuationEnd + (target->mAttenuationEnd - attenuationEnd) * rate;
        } else {
            mAttenuationStart = target->mAttenuationStart;
            mAttenuationEnd = target->mAttenuationEnd;
        }
        mDistanceSampler = target->mDistanceSampler;
    }
    if ((u8)type == 9 || (u8)type == 0xB) {
        f32 x = mDirection.x;
        mDirection.x = x + rate * (target->mDirection.x - x);
        f32 y = mDirection.y;
        mDirection.y = y + rate * (target->mDirection.y - y);
        f32 z = mDirection.z;
        f32 x2 = z + rate * (target->mDirection.z - z);
        mDirection.z = x2;
        f32 x3 = mDirection.x;
        f32 y2 = mDirection.y;
        f32 inverseLength = 1.0f / __builtin_sqrtf(x3 * x3 + y2 * y2 + x2 * x2);
        mDirection.x = x3 * inverseLength;
        mDirection.y = y2 * inverseLength;
        mDirection.z = x2 * inverseLength;
    }
}

void Light::fadeOut(Light* target, bool copiesAttenuation, f32 rate)
{
    u8 v = field<u8>(this, 0x34);
    s32 v2 = toInt((f32)v + (f32)-v * rate);
    if (v2 < 0) {
        v2 = 0;
    } else if (v2 > 0xFF) {
        v2 = 0xFF;
    }
    field<u8>(this, 0x34) = v2;
    u8 v3 = field<u8>(this, 0x35);
    s32 v4 = toInt((f32)v3 + (f32)-v3 * rate);
    if (v4 < 0) {
        v4 = 0;
    } else if (v4 > 0xFF) {
        v4 = 0xFF;
    }
    field<u8>(this, 0x35) = v4;
    u8 v5 = field<u8>(this, 0x36);
    s32 v6 = toInt((f32)v5 + (f32)-v5 * rate);
    if (v6 < 0) {
        v6 = 0;
    } else if (v6 > 0xFF) {
        v6 = 0xFF;
    }
    field<u8>(this, 0x36) = v6;
    u8 v7 = field<u8>(this, 0x30);
    s32 v8 = toInt((f32)v7 + (f32)-v7 * rate);
    if (v8 < 0) {
        v8 = 0;
    } else if (v8 > 0xFF) {
        v8 = 0xFF;
    }
    field<u8>(this, 0x30) = v8;
    u8 v9 = field<u8>(this, 0x31);
    s32 v10 = toInt((f32)v9 + (f32)-v9 * rate);
    if (v10 < 0) {
        v10 = 0;
    } else if (v10 > 0xFF) {
        v10 = 0xFF;
    }
    field<u8>(this, 0x31) = v10;
    u8 v11 = field<u8>(this, 0x32);
    s32 v12 = toInt((f32)v11 + (f32)-v11 * rate);
    if (v12 < 0) {
        v12 = 0;
    } else if (v12 > 0xFF) {
        v12 = 0xFF;
    }
    field<u8>(this, 0x32) = v12;
    u8 v13 = field<u8>(this, 0x38);
    s32 v14 = toInt((f32)v13 + (f32)-v13 * rate);
    if (v14 < 0) {
        v14 = 0;
    } else if (v14 > 0xFF) {
        v14 = 0xFF;
    }
    field<u8>(this, 0x38) = v14;
    u8 v15 = field<u8>(this, 0x39);
    s32 v16 = toInt((f32)v15 + (f32)-v15 * rate);
    if (v16 < 0) {
        v16 = 0;
    } else if (v16 > 0xFF) {
        v16 = 0xFF;
    }
    field<u8>(this, 0x39) = v16;
    u8 v17 = field<u8>(this, 0x3A);
    s32 v18 = toInt((f32)v17 + (f32)-v17 * rate);
    if (v18 < 0) {
        v18 = 0;
    } else if (v18 > 0xFF) {
        v18 = 0xFF;
    }
    field<u8>(this, 0x3A) = v18;
    u8 v19 = field<u8>(this, 0x3C);
    s32 v20 = toInt((f32)v19 + (f32)-v19 * rate);
    if (v20 < 0) {
        v20 = 0;
    } else if (v20 > 0xFF) {
        v20 = 0xFF;
    }
    field<u8>(this, 0x3C) = v20;
    u8 v21 = field<u8>(this, 0x3D);
    s32 v22 = toInt((f32)v21 + (f32)-v21 * rate);
    if (v22 < 0) {
        v22 = 0;
    } else if (v22 > 0xFF) {
        v22 = 0xFF;
    }
    field<u8>(this, 0x3D) = v22;
    u8 v23 = field<u8>(this, 0x3E);
    s32 v24 = toInt((f32)v23 + (f32)-v23 * rate);
    if (v24 < 0) {
        v24 = 0;
    } else if (v24 > 0xFF) {
        v24 = 0xFF;
    }
    LightType type = mType;
    field<u8>(this, 0x3E) = v24;
    if (type == cLightType_Point || type == cLightType_Spot) {
        if (!copiesAttenuation) {
            f32 attenuationStart = mAttenuationStart;
            mAttenuationStart = attenuationStart + (target->mAttenuationStart - attenuationStart) * rate;
            f32 attenuationEnd = mAttenuationEnd;
            mAttenuationEnd = attenuationEnd + (target->mAttenuationEnd - attenuationEnd) * rate;
        } else {
            mAttenuationStart = target->mAttenuationStart;
            mAttenuationEnd = target->mAttenuationEnd;
        }
        mDistanceSampler = target->mDistanceSampler;
    }
    if ((u8)type == 9 || (u8)type == 0xB) {
        f32 x = mDirection.x;
        mDirection.x = x + rate * (target->mDirection.x - x);
        f32 y = mDirection.y;
        mDirection.y = y + rate * (target->mDirection.y - y);
        f32 z = mDirection.z;
        f32 x2 = z + rate * (target->mDirection.z - z);
        mDirection.z = x2;
        f32 x3 = mDirection.x;
        f32 y2 = mDirection.y;
        f32 inverseLength = 1.0f / __builtin_sqrtf(x3 * x3 + y2 * y2 + x2 * x2);
        mDirection.x = x3 * inverseLength;
        mDirection.y = y2 * inverseLength;
        mDirection.z = x2 * inverseLength;
    }
}

Light::Light()
{
    __aeabi_memclr(this, 0x6C);
    mAmbientColor = -1;
    mDiffuseColor = -1;
    mSpecular0Color = -1;
    mSource = NULL;
    mSpecular1Color = -1;
    mIsEnabled = false;
}

void ModelTexture::clear(bool isByCpu)
{
    u32 flags = mFlags;
    if ((s32)(flags << 2) >= 0) {
        memcpy((void*)mRenderBuffer.mClearColor, (void*)mClearColor, 16);
        u32 flags2 = mFlags;
        if (!isByCpu) {
            if ((s32)(flags2 & 0x10000000) != 0) {
                if ((s32)(flags2 & 0x8000000) == 0) {
                    mRenderBuffer.clear(1, 0);
                    return;
                }
                mRenderBuffer.clear(3, 0);
                return;
            }
            if ((s32)(flags2 & 0x8000000) != 0) {
                mRenderBuffer.mClearDepth = 1.0f;
                mRenderBuffer.clear(2, 0);
            }
        } else {
            if ((s32)(flags2 & 0x10000000) == 0) {
                if ((s32)(flags2 << 4) >= 0) __aeabi_memset((void*)mRenderBuffer.mDepthAddress, mRenderBuffer.mDepthWidth * mRenderBuffer.mDepthHeight << 1, 0xFF);
                __aeabi_memclr((void*)mRenderBuffer.mColorAddress, mColorSize);
                return;
            }
            if ((s32)(flags2 << 4) >= 0) __aeabi_memset((void*)mRenderBuffer.mDepthAddress, mRenderBuffer.mDepthWidth * mRenderBuffer.mDepthHeight << 1, 0xFF);
        }
    }
}

void ModelTexture::requestDraw()
{
    sOffscreenMgr->add(this);
}

void ModelTexture::draw(CommandWriter* writer)
{
    u32* nextSizeAddress;
    u32* current = writer->mCurrent;
    memcpy(current, mBindCommands.mCommands, mBindCommands.mNum << 2);
    u32* p = &current[mBindCommands.mNum];
    writer->mCurrent = p;
    RenderViewport* viewport = mViewport;
    u32* commands = viewport->mCommands;
    s32 commandSize = viewport->mCommandNum << 2;
    if (commands) {
        u32* p2 = padCommands(p, ((s32)((u8*)p + -(s32)writer->mBlockStart) & ~3) + 0x18);
        writer->mCurrent = p2;
        u32* p3 = writeCommandCall(p2, &nextSizeAddress, commands, commandSize);
        u32* blockSizeAddress = writer->mBlockSizeAddress;
        writer->mCurrent = p3;
        if (blockSizeAddress) *blockSizeAddress = (u32)(s32)((u8*)p3 + -(s32)writer->mBlockStart) >> 3;
        u32* current2 = writer->mCurrent;
        s32 nextSizeAddress2 = (s32)nextSizeAddress;
        s32 firstBlockSize = writer->mFirstBlockSize;
        writer->mBlockStart = current2;
        writer->mBlockSizeAddress = (u32*)nextSizeAddress2;
        if (firstBlockSize == 0) writer->mFirstBlockSize = (s32)((u8*)current2 + -(s32)writer->mStart) & ~3;
    }
    writer->mCurrent = sWorldRenderer->writeCameraUniforms(writer->mCurrent, &mCamera.mMatrix, &mProjection);
    WorldRenderer* sWorldRenderer2 = sWorldRenderer;
    sWorldRenderer2->mRenderContext.mLastDrawable = NULL;
    sWorldRenderer2->mRenderContext.mShaderBinary = NULL;
    sWorldRenderer2->mRenderContext.mVertexProgram = -1;
    sWorldRenderer2->mRenderContext.mGeometryProgram = -1;
    StereoRenderCamera* camera = sWorldRenderer->getCamera();
    sWorldRenderer2->mRenderContext.mViewMatrix = &((s32)(camera->mFlags & 1) != 0 ? &camera->mDirectCamera : (sead::DirectCamera*)&camera->mLookAtCamera)->mMatrix;
    for (s32 i = 0; mModels.mPtrNum > i; i++) {
        func_004CFFA4((u32)mModels.mPtrNum > (u32)i ? (ActorModel*)mModels.mPtrs[i] : NULL, writer);
    }
}

void ModelTexture::clearModels()
{
    mModels.mPtrNum = 0;
    mMainModel = NULL;
}

void ModelTexture::addModel(ActorModel* model, bool isMain)
{
    if (isMain) mMainModel = model;
    s32 ptrNum = mModels.mPtrNum;
    for (s32 i = 0; ptrNum > i; i++) {
        void* p = (u32)ptrNum > (u32)i ? mModels.mPtrs[i] : NULL;
        if ((s32)p == (s32)model) return;
    }
    if (ptrNum < mModels.mPtrNumMax) {
        mModels.mPtrs[ptrNum] = model;
        mModels.mPtrNum++;
    }
    if (!isMain && !mMainModel) mMainModel = model;
}
