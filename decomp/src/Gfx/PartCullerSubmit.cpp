#include "Gfx/PartCullerSubmit.hpp"

#include "Actor/ActorModel.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Layout/AnimResourceGroups.hpp"
#include "Layout/StaffCreditTextEmpty.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void PartCuller::findVisibleRuns(s32 index)
{
    s32 localCuller[32];
    s32 num = mNum;
    PartCullingEntry* entries = mEntries;
    PartCullingEntry* entry = (u32)num > (u32)index ? &entries[index] : entries;
    if (entry->mIsUsed) {
        PartCullingEntry* entry2 = (u32)num <= (u32)index ? entries : &entries[index];
        if (entry2->mModel) {
            ModelBounds* bounds = &((u32)num <= (u32)index ? entries : &entries[index])->mBounds;
            if ((u32)num > (u32)index) entries = &entries[index];
            __aeabi_vec_ctor_nocookie_nodtor((void*)((s32)localCuller + 0x18), (void*)&func_00421450, 16, 6);
            field<u8>(localCuller, 0x78) = 0;
            field<u8>(localCuller, 0x79) = 0;
            PartCullingEntry* entries2 = mEntries;
            if ((u32)mNum > (u32)index) entries2 = &entries2[index];
            H3dModel* model = entries2->mModel->mModelData->mModel;
            for (s32 i = 0; (u32)model->mMeshNum > (u32)i; i++) {
                model->mMeshes[i].findVisibleRuns(&entries->mVisibleRuns.mParts[i], &bounds->mParts[i], (PartCuller*)localCuller);
            }
        }
    }
}

void PartCuller::submit(ActorModel* model, s32 index)
{
    f32 m;
    PartCullingEntry* entries = mEntries;
    if ((u32)mNum > (u32)index) entries = &entries[index];
    entries->mModel = model;
    entries->mIsUsed = true;
    if (!model->mUsesBoneMatrix) {
        m = model->mViewMatrix.m[0][1];
        f32 m2 = model->mViewMatrix.m[0][2];
        f32 m3 = model->mViewMatrix.m[0][3];
        f32 m4 = model->mViewMatrix.m[1][0];
        f32 m5 = model->mViewMatrix.m[1][1];
        f32 m6 = model->mViewMatrix.m[1][2];
        f32 m7 = model->mViewMatrix.m[1][3];
        entries->mMatrix.m[0][0] = model->mViewMatrix.m[0][0];
        entries->mMatrix.m[0][1] = m;
        entries->mMatrix.m[0][2] = m2;
        entries->mMatrix.m[0][3] = m3;
        entries->mMatrix.m[1][0] = m4;
        entries->mMatrix.m[1][1] = m5;
        entries->mMatrix.m[1][2] = m6;
        entries->mMatrix.m[1][3] = m7;
        f32 m8 = model->mViewMatrix.m[2][1];
        f32 m9 = model->mViewMatrix.m[2][2];
        f32 m10 = model->mViewMatrix.m[2][3];
        entries->mMatrix.m[2][0] = model->mViewMatrix.m[2][0];
        entries->mMatrix.m[2][1] = m8;
        entries->mMatrix.m[2][2] = m9;
        entries->mMatrix.m[2][3] = m10;
        return;
    }
    sead::Matrix34f* matrices = model->mSkeletonState->mMatrices;
    f32 m11 = matrices->m[0][1];
    f32 m12 = matrices->m[0][2];
    f32 m13 = matrices->m[0][3];
    f32 m14 = matrices->m[1][0];
    f32 m15 = matrices->m[1][1];
    f32 m16 = matrices->m[1][2];
    f32 m17 = matrices->m[1][3];
    entries->mMatrix.m[0][0] = matrices->m[0][0];
    entries->mMatrix.m[0][1] = m11;
    entries->mMatrix.m[0][2] = m12;
    entries->mMatrix.m[0][3] = m13;
    entries->mMatrix.m[1][0] = m14;
    entries->mMatrix.m[1][1] = m15;
    entries->mMatrix.m[1][2] = m16;
    entries->mMatrix.m[1][3] = m17;
    f32 m18 = matrices->m[2][1];
    f32 m19 = matrices->m[2][2];
    f32 m20 = matrices->m[2][3];
    entries->mMatrix.m[2][0] = matrices->m[2][0];
    entries->mMatrix.m[2][1] = m18;
    entries->mMatrix.m[2][2] = m19;
    entries->mMatrix.m[2][3] = m20;
}

PartCullingEntry::PartCullingEntry()
{
    mVisibleRuns.mParts = NULL;
    mVisibleRuns.mPartNum = 0;
    mBounds.mParts = NULL;
    mBounds.mPartNum = 0;
    mPartNum = 0;
    mPartNumMax = 0;
    mIsPartHidden = NULL;
    mModel = NULL;
    mIsUsed = false;
    mIsReleased = false;
}

PartCullingEntry::~PartCullingEntry()
{

}
