#include "Gfx/LightTables.hpp"

#include "Actor/EventPlayerFunctions.hpp"
#include "Gfx/H3dLutSampler.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/MosaicCaptureFrames.hpp"
#include "Gfx/NameTree.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/ThreadStart.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Finds the tables that a light fades by, with the distance and with the angle, by their names. Bit 0x20 of the result says that one is missing.
s32 bindLightLuts(Light* light, H3dResource* resource)
{
    H3dLutSampler* distanceSampler;
    H3dLutSampler* angleSampler;
    s32 result = 0;
    if (!light->mDistanceSampler) {
        const char* distanceLutName = light->mDistanceLutName;
        if (distanceLutName && light->mDistanceSamplerName) {
            H3dLut*** p = &resource->mContents->mLuts;
            s32 distanceLutIndex = ((NameTree*)&p[1])->find(distanceLutName, getStringLength(distanceLutName));
            if (distanceLutIndex == 0xFFFF) {
                result |= (s32)0x80000020;
            } else {
                const char* distanceSamplerName = light->mDistanceSamplerName;
                H3dLut* distanceLut = resource->mContents->mLuts[distanceLutIndex];
                if (distanceSamplerName) {
                    distanceSampler = distanceLut->mSamplers;
                    H3dLutSampler* distanceSamplerEnd = &distanceSampler[distanceLut->mSamplerNum];
                    while (distanceSampler != distanceSamplerEnd && func_0010FBAC(distanceSampler->mName, distanceSamplerName) != 0) {
                        distanceSampler = (H3dLutSampler*)((u8*)distanceSampler + 0x10);
                    }
                    if (&distanceLut->mSamplers[distanceLut->mSamplerNum] != distanceSampler) goto L2F;
                }
                distanceSampler = NULL;
            L2F:;
                light->mDistanceSampler = distanceSampler;
            }
        }
    }
    if (!light->mAngleSampler) {
        const char* angleLutName = light->mAngleLutName;
        if (angleLutName && light->mAngleSamplerName) {
            H3dLut*** p2 = &resource->mContents->mLuts;
            s32 angleLutIndex = ((NameTree*)&p2[1])->find(angleLutName, getStringLength(angleLutName));
            if (angleLutIndex == 0xFFFF) {
                result |= (s32)0x80000020;
            } else {
                const char* angleSamplerName = light->mAngleSamplerName;
                H3dLut* angleLut = resource->mContents->mLuts[angleLutIndex];
                if (angleSamplerName) {
                    angleSampler = angleLut->mSamplers;
                    H3dLutSampler* angleSamplerEnd = &angleSampler[angleLut->mSamplerNum];
                    while (angleSampler != angleSamplerEnd && func_0010FBAC(angleSampler->mName, angleSamplerName) != 0) {
                        angleSampler = (H3dLutSampler*)((u8*)angleSampler + 0x10);
                    }
                    if (&angleLut->mSamplers[angleLut->mSamplerNum] != angleSampler) goto L5A;
                }
                angleSampler = NULL;
            L5A:;
                light->mAngleSampler = angleSampler;
            }
        }
    }
    return result;
}

void setMaterialColor(H3dMaterialState* state, sead::Color4f* color, u32 componentMask, u16 target)
{
    u32* targetColor;
    switch ((u16)target) {
    case 1:
        targetColor = &state->mConstantColors[0];
        break;
    case 2:
        targetColor = &state->mConstantColors[1];
        break;
    case 3:
        targetColor = &state->mConstantColors[2];
        break;
    case 4:
        targetColor = &state->mConstantColors[3];
        break;
    case 5:
        targetColor = &state->mConstantColors[4];
        break;
    case 6:
        targetColor = &state->mConstantColors[5];
        break;
    case 7:
        targetColor = &state->mEmissionColor;
        break;
    case 8:
        targetColor = &state->mAmbientColor;
        break;
    case 9:
        targetColor = &state->mDiffuseColor;
        break;
    case 10:
        targetColor = &state->mSpecular0Color;
        break;
    case 11:
        targetColor = &state->mSpecular1Color;
        break;
    case 12:
        targetColor = &state->mBorderColors[0];
        break;
    case 14:
        targetColor = &state->mBorderColors[1];
        break;
    case 16:
        targetColor = &state->mBorderColors[2];
        break;
    case 18:
        targetColor = &state->mBlendColor;
        break;
    case 0: case 13: case 15: case 17: default:
        targetColor = NULL;
        break;
    }
    u32 newColor = *targetColor;
    if ((s32)(componentMask & 0x10000) != 0) {
        f32 r = color->r;
        if (r > 1.0f) {
            r = 1.0f;
        } else if (r < 0.0f) {
            r = 0.0f;
        }
        newColor = newColor & ~0xFF | (u8)toUInt(0.5f + r * 255.0f);
    }
    if ((s32)(componentMask & 0x20000) != 0) {
        f32 g = color->g;
        if (g > 1.0f) {
            g = 1.0f;
        } else if (g < 0.0f) {
            g = 0.0f;
        }
        newColor = newColor & ~0xFF00 | toUInt(0.5f + g * 255.0f) << 8 & 0xFF00;
    }
    if ((s32)(componentMask & 0x40000) != 0) {
        f32 b = color->b;
        if (b > 1.0f) {
            b = 1.0f;
        } else if (b < 0.0f) {
            b = 0.0f;
        }
        newColor = newColor & ~0xFF0000 | toUInt(0.5f + b * 255.0f) << 16 & 0xFF0000;
    }
    if ((s32)(componentMask & 0x80000) != 0) {
        f32 a = color->a;
        if (a > 1.0f) {
            a = 1.0f;
        } else if (a < 0.0f) {
            a = 0.0f;
        }
        newColor = newColor & 0xFFFFFF | toUInt(0.5f + a * 255.0f) << 0x18;
    }
    switch ((u16)target) {
    case 1:
        state->mConstantColors[0] = newColor;
        return;
    case 2:
        state->mConstantColors[1] = newColor;
        return;
    case 3:
        state->mConstantColors[2] = newColor;
        return;
    case 4:
        state->mConstantColors[3] = newColor;
        return;
    case 5:
        state->mConstantColors[4] = newColor;
        return;
    case 6:
        state->mConstantColors[5] = newColor;
        return;
    case 7:
        state->mEmissionColor = newColor;
        break;
    case 8:
        state->mAmbientColor = newColor;
        return;
    case 9:
        state->mDiffuseColor = newColor;
        return;
    case 10:
        state->mSpecular0Color = newColor;
        return;
    case 11:
        state->mSpecular1Color = newColor;
        return;
    case 12:
        goto LC7;
    case 14:
        state = (H3dMaterialState*)&state->mCommandNumMax;
        goto LC7;
    case 16:
        state = (H3dMaterialState*)&state->mConstantAssignment;
        goto LC7;
    case 18:
        state->mBlendColor = newColor;
        return;
    case 0: case 13: case 15: case 17: default:
        break;
    }
    return;
LC7:;
    state->mBorderColors[0] = newColor;
}
