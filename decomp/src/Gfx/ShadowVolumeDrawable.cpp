#include "Gfx/ShadowVolumeDrawable.hpp"

#include "Collision/TransformedKclShape.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/RenderEnvironment.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/ShadowMgr.hpp"
#include "Gfx/ShadowModelBounds.hpp"
#include "Gfx/ShadowVolume.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Library/OffsetListConstruct.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Resource/H3dHeader.hpp"
#include "Types.hpp"

// A volume that was in view is looked at again only after 300 frames.
bool ShadowVolume::updateIsInView()
{
    sead::Vector3f axisZ;
    sead::Vector3f axisY;
    sead::Vector3f max;
    sead::Vector3f axisX;
    sead::Vector3f halfSize;
    sead::Vector3f center;
    sead::Vector3f min;
    f32 z;
    f32 x;
    f32 y;
    f32 m;
    bool v = true;
    if (!mIsVisible) {
        mIsInView = false;
        mIsBoundsChanged = v;
        return false;
    }
    if (!mHasBounds) {
        mIsInView = v;
    } else {
        if (mIsInView) {
            s32 v2 = mInViewFrames - 1 << 16;
            mInViewFrames = (u32)v2 >> 16;
            if ((s32)((u32)v2 >> 16) != 0) {
                v = true;
                return v;
            }
        }
        if (mIsScaleChanged) {
            mIsScaleChanged = false;
            mIsBoundsChanged = v;
            makeMatrix(&mWorldMatrix, &mRotation, &mPosition);
            f32 x5 = mScale.x;
            y = mScale.y;
            z = mScale.z;
            f32 x6 = mWorldMatrix.m[1][0] * x5;
            f32 x7 = mWorldMatrix.m[2][0] * x5;
            f32 x8 = mWorldMatrix.m[0][1] * y;
            f32 x9 = mWorldMatrix.m[1][1] * y;
            f32 x10 = mWorldMatrix.m[2][1] * y;
            f32 x11 = mWorldMatrix.m[0][2] * z;
            f32 x12 = mWorldMatrix.m[1][2] * z;
            f32 x13 = mWorldMatrix.m[2][2] * z;
            mWorldMatrix.m[0][0] *= x5;
            mWorldMatrix.m[1][0] = x6;
            mWorldMatrix.m[2][0] = x7;
            mWorldMatrix.m[0][1] = x8;
            mWorldMatrix.m[1][1] = x9;
            mWorldMatrix.m[2][1] = x10;
            mWorldMatrix.m[0][2] = x11;
            mWorldMatrix.m[1][2] = x12;
            mWorldMatrix.m[2][2] = x13;
        }
        if (mIsBoundsChanged) {
            u8 kind = mKind;
            if (kind < 5) {
                m = mWorldMatrix.m[0][0];
                f32 m2 = mWorldMatrix.m[1][0];
                ShadowModelBounds* modelBounds = &sShadowMgr->mModelBounds[0];
                if (!(m > 0.0f)) m = -m;
                ShadowModelBounds* bounds = &modelBounds[kind];
                f32 m3 = mWorldMatrix.m[2][0];
                axisX.x = m;
                if (!(m2 > 0.0f)) m2 = -m2;
                axisX.y = m2;
                if (!(m3 > 0.0f)) m3 = -m3;
                axisX.z = m3;
                halfSize.setMul(axisX, bounds->mHalfSize.x);
                f32 m4 = mWorldMatrix.m[0][1];
                f32 m5 = mWorldMatrix.m[1][1];
                if (!(m4 > 0.0f)) m4 = -m4;
                f32 m6 = mWorldMatrix.m[2][1];
                axisY.x = m4;
                if (!(m5 > 0.0f)) m5 = -m5;
                axisY.y = m5;
                if (!(m6 > 0.0f)) m6 = -m6;
                axisY.z = m6;
                halfSize.setMulAdd(bounds->mHalfSize.y, axisY, halfSize);
                f32 m7 = mWorldMatrix.m[0][2];
                f32 m8 = mWorldMatrix.m[1][2];
                if (!(m7 > 0.0f)) m7 = -m7;
                f32 m9 = mWorldMatrix.m[2][2];
                axisZ.x = m7;
                if (!(m8 > 0.0f)) m8 = -m8;
                axisZ.y = m8;
                if (!(m9 > 0.0f)) m9 = -m9;
                axisZ.z = m9;
                halfSize.setMulAdd(bounds->mHalfSize.z, axisZ, halfSize);
                transformPoint(&center, &mWorldMatrix, &bounds->mCenter);
                min.setSub(center, halfSize);
                mBounds.mMin = min;
                max.setAdd(center, halfSize);
                mBounds.mMax = max;
                mIsBoundsChanged = false;
            }
        }
        v = isBoxInView(sWorldRenderer, &mBounds);
        mIsInView = v;
        if (v) mInViewFrames = 0x12C;
    }
    return v;
}

bool ShadowVolumeDrawable::draw(s32 pass, CommandWriter* writer)
{
    u32* sizeAddress;
    u32** commandList;
    bool isDrawn = isDrawnIn(pass);
    if (isDrawn) {
        WorldRenderer* renderer = sWorldRenderer;
        RenderEnvironment* renderEnvironment = renderer->mRenderContext.mEnvironment;
        ModelData* model = mModel;
        ShaderBinaryHeader* shaderBinary = renderer->mRenderContext.mShaderBinary;
        H3dMaterial* materials = model->mModel->mMaterials;
        H3dShader* shader = materials->mParams->mShader;
        ShaderEntry* shaderEntries = *model->mShaderEntries;
        H3dMaterialState* states = model->mCurrentMaterialStates->mStates;
        ShaderBinaryHeader* binary = shader->mBinary;
        s16 geometryProgram = shader->mGeometryProgram;
        if (shaderBinary != binary || renderer->mRenderContext.mVertexProgram != shader->mVertexProgram || renderer->mRenderContext.mGeometryProgram != geometryProgram) {
            if (shaderBinary != binary) {
                commandList = &shader->mCommands;
            } else {
                s16 geometryProgram2 = renderer->mRenderContext.mGeometryProgram;
                s32 v3 = geometryProgram == -1 ? 1 : 0;
                s32 v4 = geometryProgram2 == -1 ? 1 : 0;
                commandList = v3 != v4 ? &shader->mResetCommands : &shader->mConstantCommands;
            }
            u32* commands = *commandList;
            s32 commandSize = (s32)commandList[1] << 2;
            if (commands) {
                u32* current = writer->mCurrent;
                u32* padded = padCommands(current, ((s32)((u8*)current + -(s32)writer->mBlockStart) & ~3) + 0x18);
                writer->mCurrent = padded;
                u32* commandEnd = writeCommandCall(padded, &sizeAddress, commands, commandSize);
                u32* blockSizeAddress = writer->mBlockSizeAddress;
                writer->mCurrent = commandEnd;
                if (blockSizeAddress) *blockSizeAddress = (u32)(s32)((u8*)commandEnd + -(s32)writer->mBlockStart) >> 3;
                u32* current2 = writer->mCurrent;
                s32 sizeAddress2 = (s32)sizeAddress;
                s32 v8 = writer->mFirstBlockSize;
                writer->mBlockStart = current2;
                writer->mBlockSizeAddress = (u32*)sizeAddress2;
                if (v8 == 0) writer->mFirstBlockSize = (s32)((u8*)current2 + -(s32)writer->mStart) & ~3;
            }
            s32 vertexProgram = (u16)shader->mVertexProgram;
            s32 geometryProgram3 = (u16)shader->mGeometryProgram;
            renderer->mRenderContext.mShaderBinary = shader->mBinary;
            renderer->mRenderContext.mVertexProgram = vertexProgram;
            renderer->mRenderContext.mGeometryProgram = geometryProgram3;
            u32* current3 = writer->mCurrent;
            sead::Matrix34f* viewMatrix = renderer->mRenderContext.mViewMatrix;
            *current3 = shaderEntries->mNormalMatrix.mStart | (s32)0x80000000;
            current3[1] = 0xF02C0;
            writeMatrixUniform(&current3[2], viewMatrix, 0xBF02C1);
            writer->mCurrent = &current3[16];
            current3[16] = shaderEntries->mGroundColor.mStart | (s32)0x80000000;
            current3[17] = (s32)(s32)0x804F02C0;
            (f32&)current3[18] = 1.0f;
            (f32&)current3[19] = 0.0f;
            (f32&)current3[20] = 0.0f;
            current3[21] = 0;
            writer->mCurrent = &current3[22];
            current3[22] = shaderEntries->mSkyColor.mStart | (s32)0x80000000;
            current3[23] = (s32)(s32)0x804F02C0;
            (f32&)current3[24] = 1.0f;
            (f32&)current3[25] = 0.0f;
            (f32&)current3[26] = 0.0f;
            current3[27] = 0;
            writer->mCurrent = &current3[28];
            current3[28] = shaderEntries->mSkyDirection.mStart | (s32)0x80000000;
            current3[29] = (s32)(s32)0x804F02C0;
            (f32&)current3[30] = 0.0f;
            (f32&)current3[31] = 0.0f;
            (f32&)current3[32] = 1.0f;
            current3[33] = 0;
            writer->mCurrent = &current3[34];
        }
        u32* current4 = writer->mCurrent;
        *current4 = 0;
        current4[1] = 0x100E0;
        writer->mCurrent = &current4[2];
        if ((states->mFlags & 0x100) == 0) {
            materials->applyPrepared(writer, states, renderEnvironment);
        } else {
            materials->prepareAndApply(writer, states, renderEnvironment);
        }
        ShadowMgr* owner = mOwner;
        s8 listKind = mListKind;
        if (owner->mIsInitialized) {
            sead::OffsetListHead* endList = &owner->mVolumeLists[safeIndex(listKind, 2)];
            s32 end = (s32)((u8*)endList + -endList->mOffset);
            sead::OffsetListHead* list = &owner->mVolumeLists[safeIndex(listKind, 2)];
            s32 offset = list->mOffset;
            ShadowVolume* volume = (ShadowVolume*)((u8*)list->mStartEnd.mNext + -offset);
            while ((u32)(s32)volume != (u32)end) {
                bool isInView = volume->updateIsInView();
                if (isInView) {
                    u8 kind = volume->mKind;
                    ModelData* volumeModel = owner->mModels[safeIndex(kind, 8)];
                    if (volumeModel) volume->draw(writer, shaderEntries, volumeModel);
                }
                volume = (ShadowVolume*)(field<s32>(volume, offset + 0x4) - offset);
            }
        }
        renderer->mRenderContext.mLastDrawable = NULL;
        renderer->mRenderContext.mHasMaterialChanges = false;
        renderer->mRenderContext.mFogIndex = -1;
        renderer->mRenderContext.mLightSetIndex = -1;
        renderer->mRenderContext.mMaterialId = 0;
        isDrawn = true;
    }
    return isDrawn;
}

bool isBoxInView(WorldRenderer* view, sead::BoundBox3f* box)
{
    f32 minZ = box->mMin.z;
    f32 minX = box->mMin.x;
    f32 y = box->mMin.y;
    f32 maxX = box->mMax.x;
    f32 maxY = box->mMax.y;
    f32 maxZ = box->mMax.z;
    s32 isInView = 0;
    if (!view->mFrustum.mHasBox || (!(view->mFrustum.mMin.x > maxX) && !(minX > view->mFrustum.mMax.x) && !(view->mFrustum.mMin.y > maxY) && !(y > view->mFrustum.mMax.y) && !(view->mFrustum.mMin.z > maxZ) && !(minZ > view->mFrustum.mMax.z))) {
        u8 planeNum = view->mFrustum.mPlaneNum;
        for (s32 i = 0; planeNum > i; i++) {
            Plane* plane = &view->mFrustum.mPlanes[i];
            f32 nearX = minX;
            f32 normalX = plane->mNormal.x;
            f32 normalY = plane->mNormal.y;
            f32 nearY = maxY;
            if (!(normalX >= 0.0f)) nearX = maxX;
            f32 normalZ = plane->mNormal.z;
            f32 nearZ = minZ;
            if (normalY >= 0.0f) nearY = y;
            f32 x7 = normalY * nearY;
            f32 distance = plane->mDistance;
            if (!(normalZ >= 0.0f)) nearZ = maxZ;
            if (x7 + normalZ * nearZ + (distance + normalX * nearX) > 0.0f) return isInView;
        }
        isInView = 1;
    }
    return isInView;
}

bool ShadowVolumeDrawable::isDrawnIn(s32 pass)
{
    s32 v;
    if ((u32)pass < 6 && mIsVisible) {
        s8 listKind = mListKind;
        sead::OffsetListHead* list = &mOwner->mVolumeLists[0];
        if ((u32)listKind < 2) list = &list[listKind];
        if (list->mCount != 0) {
            v = 1;
            return v;
        }
    }
    v = 0;
    return v;
}
