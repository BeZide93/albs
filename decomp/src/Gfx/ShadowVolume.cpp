#include "Gfx/ShaderEntry.hpp"

#include "Actor/Object/KokkoParts.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShadowModelBounds.hpp"
#include "Gfx/ShadowVolume.hpp"
#include "Layout/AnimResourceGroups.hpp"
#include "Library/OffsetListConstruct.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersMojBarrier.hpp"
#include "Types.hpp"

void ShadowVolume::draw(CommandWriter* writer, ShaderEntry* shader, ModelData* model)
{
    f32 x;
    if (mIsScaleChanged) {
        mIsScaleChanged = false;
        mIsBoundsChanged = true;
        makeMatrix(&mWorldMatrix, &mRotation, &mPosition);
        f32 x5 = mScale.x;
        f32 y = mScale.y;
        f32 x6 = mWorldMatrix.m[1][0] * x5;
        f32 x7 = mWorldMatrix.m[2][0] * x5;
        f32 z = mScale.z;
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
    u32* current = writer->mCurrent;
    *current = shader->mUniversal.mStart | (s32)0x80000000;
    current[1] = 0xF02C0;
    writeMatrixUniform(&current[2], &mWorldMatrix, 0xBF02C1);
    writer->mCurrent = &current[16];
    model->mModel->mMeshes->draw(writer);
}

ShadowVolume::ShadowVolume(u8 kind)
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    f32 x;
    mNode.mPrev = NULL;
    mNode.mNext = NULL;
    mKind = kind;
    mBounds.mMin.x = 3.40282347e38f;
    mBounds.mMin.y = 3.40282347e38f;
    mBounds.mMin.z = 3.40282347e38f;
    mBounds.mMax.x = -3.40282347e38f;
    mBounds.mMax.y = -3.40282347e38f;
    mBounds.mMax.z = -3.40282347e38f;
    nn::math::MTX34Copy(&mWorldMatrix, &sIdentityMatrix);
    f32 m = sIdentityMatrix33.m[0][1];
    f32 m2 = sIdentityMatrix33.m[0][2];
    f32 m3 = sIdentityMatrix33.m[1][0];
    f32 m4 = sIdentityMatrix33.m[1][1];
    f32 m5 = sIdentityMatrix33.m[1][2];
    f32 m6 = sIdentityMatrix33.m[2][0];
    f32 m7 = sIdentityMatrix33.m[2][1];
    mRotation.m[0][0] = sIdentityMatrix33.m[0][0];
    mRotation.m[0][1] = m;
    mRotation.m[0][2] = m2;
    mRotation.m[1][0] = m3;
    mRotation.m[1][1] = m4;
    mRotation.m[1][2] = m5;
    mRotation.m[2][0] = m6;
    mRotation.m[2][1] = m7;
    mRotation.m[2][2] = sIdentityMatrix33.m[2][2];
    mPosition = *&sead::Vector3f::zero;
    mScale = *&sead::Vector3f::ones;
    mIsScaleChanged = true;
    mIsVisible = true;
    mListKind = 0;
    mIsInView = true;
    mInViewFrames = sGlobalRandom->getU32(0x12C);
    mIsBoundsChanged = true;
    mHasBounds = kind < 5 ? 1 : 0;
    s8 listKind = mListKind;
    sead::OffsetListHead* list = &sShadowMgr->mVolumeLists[0];
    if ((u32)listKind < 2) list = &list[listKind];
    list->mStartEnd.insertFront((sead::ListNode*)((u8*)this + list->mOffset));
    list->mCount++;
    if (mHasBounds) {
        ShadowModelBounds* modelBounds = &sShadowMgr->mModelBounds[0];
        if (kind < 8) modelBounds = &modelBounds[kind];
        sead::BoundBox3f* box = modelBounds->mBox;
        mBounds.mMin = box->mMin;
        mBounds.mMax = box->mMax;
    }
}
