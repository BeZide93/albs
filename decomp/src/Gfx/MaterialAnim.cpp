#include "Gfx/MaterialAnim.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/AnimDataMaterials.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Field/MapAnim.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/H3dAnimPrimitive.hpp"
#include "Gfx/H3dAnimTarget.hpp"
#include "Gfx/H3dCurve.hpp"
#include "Gfx/H3dCurveCacheHermite.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LightTables.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// As applyMaterialAnim, but the curves start from the keys that they found last time.
void applyMaterialAnimCached(H3dAnimation* animation, H3dMaterialStates* materials, AnimBinding* binding, TextureBinding* textures, f32 frame, f32 defaultValue, H3dAnimFrame* cachedFrame)
{
    s32 value[5];
    f32 r;
    f32 g;
    sead::Vector2f* targetVector;
    f32 x;
    f32* texCoord;
    s32 etc1Flags;
    f32 colorComponent;
    sead::Vector2f* currentVector;
    F2 q1;
    F2 q2;
    F2 q3;
    F2 q4;
    for (s32 i = 0; (u32)animation->mElementNum > (u32)i; i++) {
        u16 material = binding->mIndices[i];
        if (material - 0xFF00 != 0xFF) {
            s32 v = material * 0x11;
            H3dMaterialState* state = (H3dMaterialState*)((u8*)materials->mStates + v * 20);
            H3dAnimElement* element = animation->mElements[i];
            H3dAnimPrimitive primitive = element->mPrimitive;
            if (primitive == cH3dAnimPrimitive_Float) {
                AnimKeyCache* caches = cachedFrame->mCaches;
                frame = cachedFrame->mFrame;
                u32 flags = element->mFlags;
                if ((s32)(flags & 0x100) == 0) {
                    if ((s32)(flags & 1) != 0) {
                        defaultValue = flt((s32)element->mCurves[0]);
                    } else {
                        q1 = element->mCurves[0]->evaluateCached(caches, frame);
                        frame = q1.v[0];
                        defaultValue = frame;
                    }
                }
                H3dAnimTarget target = element->mTarget;
                if (target == cH3dAnimTarget_TexCoordRotation0) {
                    state->mTexCoordRotation0 = defaultValue;
                } else {
                    if (target == cH3dAnimTarget_TexCoordRotation1) {
                        texCoord = &state->mTextureMatrices.mRows[1].z;
                    } else {
                        if (target != cH3dAnimTarget_TexCoordRotation2) goto LD7;
                        texCoord = &state->mTextureMatrices.mRows[3].x;
                    }
                    texCoord[40] = defaultValue;
                }
            } else if (primitive == cH3dAnimPrimitive_Vector2) {
                switch (element->mTarget - 0x13) {
                case 0:
                    currentVector = &state->mTexCoordScale0;
                    break;
                case 2:
                    currentVector = &state->mTexCoordTranslation0;
                    break;
                case 3:
                    currentVector = &state->mTexCoordScale1;
                    break;
                case 5:
                    currentVector = &state->mTexCoordTranslation1;
                    break;
                case 6:
                    currentVector = &state->mTexCoordScale2;
                    break;
                case 8:
                    currentVector = &state->mTexCoordTranslation2;
                    break;
                case 1: case 4: case 7: default:
                    currentVector = NULL;
                    break;
                }
                copy<2>(((sead::Color4f*)value), currentVector);
                AnimKeyCache* caches2 = cachedFrame->mCaches;
                f32 frame2 = cachedFrame->mFrame;
                for (s32 j = 0; j < 2; j++) {
                    u32 flags2 = element->mFlags;
                    if ((s32)(flags2 & lsl(0x100, j)) == 0) {
                        s32 v4 = (s32)((u8*)element + j * 4);
                        if ((s32)(flags2 & lsl(1, j)) != 0) {
                            frame = field<f32>(v4, 0xC);
                        } else {
                            q2 = ((H3dCurve*)field<s32>(v4, 0xC))->evaluateCached(caches2, frame2);
                            frame = q2.v[0];
                            defaultValue = q2.v[1];
                        }
                        field<f32>(((sead::Color4f*)value), j * 4) = frame;
                    }
                }
                switch (element->mTarget - 0x13) {
                case 0:
                    r = ((sead::Color4f*)value)->r;
                    g = ((sead::Color4f*)value)->g;
                    targetVector = &state->mTexCoordScale0;
                    break;
                case 2:
                    r = ((sead::Color4f*)value)->r;
                    g = ((sead::Color4f*)value)->g;
                    targetVector = &state->mTexCoordTranslation0;
                    break;
                case 3:
                    r = ((sead::Color4f*)value)->r;
                    g = ((sead::Color4f*)value)->g;
                    targetVector = &state->mTexCoordScale1;
                    break;
                case 5:
                    r = ((sead::Color4f*)value)->r;
                    g = ((sead::Color4f*)value)->g;
                    targetVector = &state->mTexCoordTranslation1;
                    break;
                case 6:
                    r = ((sead::Color4f*)value)->r;
                    g = ((sead::Color4f*)value)->g;
                    targetVector = &state->mTexCoordScale2;
                    break;
                case 8:
                    r = ((sead::Color4f*)value)->r;
                    g = ((sead::Color4f*)value)->g;
                    targetVector = &state->mTexCoordTranslation2;
                    break;
                case 1: case 4: case 7: default:
                    goto LD7;
                }
                targetVector->x = r;
                targetVector->y = g;
            } else if (primitive == cH3dAnimPrimitive_Color) {
                AnimKeyCache* caches3 = cachedFrame->mCaches;
                f32 frame3 = cachedFrame->mFrame;
                for (s32 k = 0; k < 4; k++) {
                    u32 flags3 = element->mFlags;
                    if ((s32)(flags3 & lsl(0x100, k)) == 0) {
                        s32 v7 = (s32)((u8*)element + k * 4);
                        if ((s32)(flags3 & lsl(1, k)) != 0) {
                            colorComponent = field<f32>(v7, 0xC);
                        } else {
                            q3 = ((H3dCurve*)field<s32>(v7, 0xC))->evaluateCached(caches3, frame3);
                            colorComponent = q3.v[0];
                        }
                        field<f32>(((sead::Color4f*)value), k * 4) = colorComponent;
                    }
                }
                setMaterialColor(state, ((sead::Color4f*)value), ~(element->mFlags & 0xF00) << 8, element->mTarget);
            } else if (primitive == cH3dAnimPrimitive_Texture) {
                AnimKeyCache* caches4 = cachedFrame->mCaches;
                defaultValue = cachedFrame->mFrame;
                u32 flags4 = element->mFlags;
                if ((s32)(flags4 & 0x100) == 0) {
                    if ((s32)(flags4 & 1) != 0) {
                        frame = flt((s32)element->mCurves[0]);
                    } else {
                        q4 = element->mCurves[0]->evaluateCached(caches4, defaultValue);
                        frame = q4.v[0];
                        defaultValue = q4.v[1];
                    }
                }
                frame = flt(toInt(frame));
                H3dAnimTarget target2 = element->mTarget;
                H3dTexture* texture = textures->mTextures[bits(frame)];
                if (target2 == cH3dAnimTarget_Texture0) {
                    u32* unit0Commands = texture->mUnit0Commands;
                    u8 format0 = texture->mFormat;
                    state->mTexture0CommandNum = texture->mUnit0CommandNum;
                    state->mTexture0Commands = unit0Commands;
                    u8 etc1Textures = state->mEtc1Textures;
                    s32 v15 = format0 != 0xC ? 0 : 1;
                    etc1Flags = v15 != 0 ? etc1Textures | 1 : etc1Textures & ~1;
                } else if (target2 == cH3dAnimTarget_Texture1) {
                    u32* unit1Commands = texture->mUnit1Commands;
                    u8 format1 = texture->mFormat;
                    state->mTexture1CommandNum = texture->mUnit1CommandNum;
                    state->mTexture1Commands = unit1Commands;
                    u8 etc1Textures2 = state->mEtc1Textures;
                    s32 v18 = format1 != 0xC ? 0 : 1;
                    etc1Flags = v18 != 0 ? etc1Textures2 | 2 : etc1Textures2 & ~2;
                } else {
                    if (target2 != cH3dAnimTarget_Texture2) goto LD7;
                    u32* unit2Commands = texture->mUnit2Commands;
                    u8 format2 = texture->mFormat;
                    state->mTexture2CommandNum = texture->mUnit2CommandNum;
                    state->mTexture2Commands = unit2Commands;
                    u8 etc1Textures3 = state->mEtc1Textures;
                    s32 v20 = format2 != 0xC ? 0 : 1;
                    etc1Flags = v20 != 0 ? etc1Textures3 | 4 : etc1Textures3 & ~4;
                }
                state->mEtc1Textures = etc1Flags;
            }
        }
    LD7:;
    }
}

void MapAnim::apply(ActorModel* model)
{
    f32 x1;
    mAnim->bind(model->mModelData);
    AnimData* anim = mAnim;
    applyMaterialAnim(anim->mAnimation, model->mMaterialStates, &anim->mBinding, &anim->mTextures, mFrame, x1);
}
