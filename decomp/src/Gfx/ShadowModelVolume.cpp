#include "Gfx/ShadowModelVolume.hpp"

#include "Actor/ActorModel.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/ShadowVolume.hpp"
#include "Layout/AnimResourceGroups.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void ShadowModelVolume::draw(CommandWriter* writer, ShaderEntry* shader, ModelData* model)
{
    ActorModel* model2 = mModel;
    if (model2 && model2->mIsVisible) {
        if (!model2->mUsesBoneMatrix) {
            u32* current = writer->mCurrent;
            *current = shader->mUniversal.mStart | (s32)0x80000000;
            current[1] = 0xF02C0;
            writeMatrixUniform(&current[2], &model2->mViewMatrix, 0xBF02C1);
            writer->mCurrent = &current[16];
        } else {
            u32* current2 = writer->mCurrent;
            if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard) != 0) {
                sIdentityMtx34.m[0][0] = 1.0f;
                sIdentityMtx34.m[0][1] = 0.0f;
                sIdentityMtx34.m[0][2] = 0.0f;
                sIdentityMtx34.m[0][3] = 0.0f;
                sIdentityMtx34.m[1][0] = 0.0f;
                sIdentityMtx34.m[1][1] = 1.0f;
                sIdentityMtx34.m[1][2] = 0.0f;
                sIdentityMtx34.m[1][3] = 0.0f;
                sIdentityMtx34.m[2][0] = 0.0f;
                sIdentityMtx34.m[2][1] = 0.0f;
                sIdentityMtx34.m[2][2] = 1.0f;
                sIdentityMtx34.m[2][3] = 0.0f;
            }
            *current2 = shader->mWorldMatrix.mStart | (s32)0x80000000;
            current2[1] = 0xF02C0;
            writeMatrixUniform(&current2[2], &sIdentityMtx34, 0xBF02C1);
            writer->mCurrent = &current2[16];
        }
        ActorModel* model3 = mModel;
        H3dModel* model4 = model3->mModelData->mModel;
        s32 meshNum = model4->mMeshNum;
        if (!model3->mUsesBoneMatrix) {
            for (s32 i = 0; meshNum > i; i++) {
                model4->mMeshes[i].draw(writer);
            }
        } else {
            for (s32 j = 0; meshNum > j; j++) {
                model4->mMeshes[j].drawSkinned(writer, mModel->mSkeletonState, &shader->mUniversal);
            }
        }
    }
}

void ShadowVolume::setModel(ActorModel* model)
{
    mModel = model;
    if (model) model->mFlags |= 1;
}

ShadowModelVolume::ShadowModelVolume(u8 kind)
    : ShadowVolume(kind)
{
    mModel = NULL;
}

ShadowModelVolume::~ShadowModelVolume()
{

}
