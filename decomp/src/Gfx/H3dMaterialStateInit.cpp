#include "Gfx/H3dMaterialStateInit.hpp"

#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void initMaterialState(H3dModel* model, u16 material, H3dMaterialState* state)
{
    s32 materialOffset = material * 0xB;
    s32 params = field<s32>(model->mMaterials, materialOffset * 4);
    if (params != 0) {
        state->mFlags = field<u16>(params, 0x4) | state->mFlags;
        state->mEmissionColor = field<s32>(params, 0x58);
        state->mAmbientColor = field<s32>(params, 0x5C);
        state->mDiffuseColor = field<s32>(params, 0x60);
        state->mSpecular0Color = field<s32>(params, 0x64);
        state->mSpecular1Color = field<s32>(params, 0x68);
        s32 color = 0;
        do {
            s32 target = (s32)((u8*)state + color * 4);
            s32 constantColor = field<s32>(params, color * 4 + 0x6C);
            color++;
            field<s32>(target, 0x24) = constantColor;
        } while (color < 6);
        state->mBlendColor = field<s32>(params, 0x84);
        field<u8>(state, 0x3) = field<u8>(params, 0xA4) >> 4;
        f32 scaleU0 = field<f32>(params, 0x10);
        f32 scaleV0 = field<f32>(params, 0x14);
        f32 rotation0 = field<f32>(params, 0x18);
        f32 translationU0 = field<f32>(params, 0x1C);
        f32 translationV0 = field<f32>(params, 0x20);
        field<f32>(state, 0xE8) = field<f32>(params, 0xC);
        state->mTexCoordScale0.x = scaleU0;
        state->mTexCoordScale0.y = scaleV0;
        state->mTexCoordRotation0 = rotation0;
        state->mTexCoordTranslation0.x = translationU0;
        state->mTexCoordTranslation0.y = translationV0;
        f32 scaleU1 = field<f32>(params, 0x28);
        f32 scaleV1 = field<f32>(params, 0x2C);
        f32 rotation1 = field<f32>(params, 0x30);
        f32 translationU1 = field<f32>(params, 0x34);
        f32 translationV1 = field<f32>(params, 0x38);
        field<f32>(state, 0x100) = field<f32>(params, 0x24);
        state->mTexCoordScale1.x = scaleU1;
        state->mTexCoordScale1.y = scaleV1;
        state->mTexCoordRotation1 = rotation1;
        state->mTexCoordTranslation1.x = translationU1;
        state->mTexCoordTranslation1.y = translationV1;
        f32 scaleU2 = field<f32>(params, 0x40);
        f32 scaleV2 = field<f32>(params, 0x44);
        f32 rotation2 = field<f32>(params, 0x48);
        f32 translationU2 = field<f32>(params, 0x4C);
        f32 translationV2 = field<f32>(params, 0x50);
        field<f32>(state, 0x118) = field<f32>(params, 0x3C);
        state->mTexCoordScale2.x = scaleU2;
        state->mTexCoordScale2.y = scaleV2;
        state->mTexCoordRotation2 = rotation2;
        state->mTexCoordTranslation2.x = translationU2;
        state->mTexCoordTranslation2.y = translationV2;
        state->mConstantAssignment = field<s32>(params, 0xC0);
        state->mLightSetIndex = field<u16>(params, 0x54);
        state->mFogIndex = field<u16>(params, 0x56);
    }
    s32 materialData = (s32)((u8*)model->mMaterials + materialOffset * 4);
    state->mBorderColors[0] = field<s32>(field<s32>(materialData, 0x18), 0xC);
    state->mBorderColors[1] = field<s32>(field<s32>(materialData, 0x18), 0x1C);
    state->mBorderColors[2] = field<s32>(field<s32>(materialData, 0x18), 0x2C);
    s32 materialData2 = (s32)((u8*)model->mMaterials + materialOffset * 4);
    s32 texture0 = field<s32>(materialData2, 0x4);
    if (texture0 != 0) {
        u8 format0 = field<u8>(texture0, 0x18);
        copy<2>(&state->mTexture0Commands, (void*)texture0);
        u8 etc1Textures = state->mEtc1Textures;
        s32 isEtc1Texture0 = format0 == 0xC ? 1 : 0;
        state->mEtc1Textures = isEtc1Texture0 != 0 ? etc1Textures | 1 : etc1Textures & ~1;
    }
    s32 texture1 = field<s32>(materialData2, 0x8);
    if (texture1 != 0) {
        s32 commandNum1 = field<s32>(texture1, 0xC);
        s32 isEtc1Texture1 = field<u8>(texture1, 0x18) == 0xC ? 1 : 0;
        state->mTexture1Commands = (u32*)field<s32>(texture1, 0x8);
        state->mTexture1CommandNum = commandNum1;
        u8 etc1Textures2 = state->mEtc1Textures;
        state->mEtc1Textures = isEtc1Texture1 != 0 ? etc1Textures2 | 2 : etc1Textures2 & ~2;
    }
    s32 texture2 = field<s32>(materialData2, 0xC);
    if (texture2 != 0) {
        s32 commands2 = field<s32>(texture2, 0x10);
        s32 isEtc1Texture2 = field<u8>(texture2, 0x18) == 0xC ? 1 : 0;
        state->mTexture2CommandNum = field<s32>(texture2, 0x14);
        state->mTexture2Commands = (u32*)commands2;
        u8 etc1Textures3 = state->mEtc1Textures;
        state->mEtc1Textures = isEtc1Texture2 != 0 ? etc1Textures3 | 4 : etc1Textures3 & ~4;
    }
}
