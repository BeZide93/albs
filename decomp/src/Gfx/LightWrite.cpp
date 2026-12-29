#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightCommandsSlot.hpp"
#include "Gfx/LightFixedPoint.hpp"
#include "Gfx/LightType.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/MosaicCaptureFrames.hpp"
#include "Gfx/RenderEnvironment.hpp"
#include "Gfx/RenderLightSet.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void Light::writeSettings(RenderEnvironment* environment, s32 lightSet, s32 light)
{
    s32 scaleValue;
    u8* source;
    s32 setOffset = (u16)lightSet * 0xF + ((u16)lightSet << 6);
    u8* fragmentLight = &environment->mLightSets->mLight.mAmbientColor[setOffset * 8];
    if (!mIsEnabled) {
        fragmentLight[light + 356] = 0;
    } else {
        fragmentLight[light + 356] = 1;
        if (mType == cLightType_Spot) {
            fragmentLight[light + 364] = 1;
            environment->mLightSets->mAngleSamplers[setOffset * 2 + light] = mAngleSampler;
            fragmentLight[412] = mAngleLutSettings & 0xF;
            fragmentLight[414] = mAngleLutSettings >> 4;
            fragmentLight[413] = field<u8>(mAngleSampler, 0x0) & 1;
        } else {
            fragmentLight[light + 364] = 0;
            environment->mLightSets->mAngleSamplers[setOffset * 2 + light] = NULL;
        }
        s32 lightOffset = light * 0xB;
        if ((mFlags & 2) == 0) {
            fragmentLight[light + 372] = 0;
            environment->mLightSets->mDistanceSamplers[setOffset * 2 + light] = NULL;
            source = &fragmentLight[lightOffset * 4];
            if ((mFlags & 1) == 0) goto L66_1;
        } else {
            fragmentLight[light + 372] = 1;
            f32 attenuationStart = mAttenuationStart;
            u8* source2 = &fragmentLight[lightOffset * 4 + 4];
            f32 scale = 1.0f / (mAttenuationEnd - attenuationStart);
            s32 scaleExponent = bits(scale) & 0x7FFFFFFF;
            if (scaleExponent != 0) {
                scaleExponent = (s32)((u32)(bits(scale) << 1) >> 0x18) - 64;
                if (scaleExponent < 0) {
                    scaleValue = (u32)bits(scale) >> 0x1F << 0x13;
                    goto L35;
                }
            }
            scaleValue = (u32)(bits(scale) << 9) >> 0x14 | scaleExponent << 0xC | (u32)bits(scale) >> 0x1F << 0x13;
        L35:;
            s32 biasBits = bits(-(attenuationStart * scale));
            field<s32>(source2, 0x20) = scaleValue;
            if ((biasBits & 0x7FFFFFFF) == 0) {
                field<s32>(source2, 0x1C) = (u32)(biasBits << 9) >> 0x14 | (biasBits & 0x7FFFFFFF) << 0xC | (u32)biasBits >> 0x1F << 0x13;
                environment->mLightSets->mDistanceSamplers[setOffset * 2 + light] = mDistanceSampler;
                source = &fragmentLight[lightOffset * 4];
                if ((mFlags & 1) == 0) goto L66_1;
            } else {
                s32 biasExponent = (s32)((u32)(biasBits << 1) >> 0x18) - 64;
                if (biasExponent < 0) {
                    field<s32>(source2, 0x1C) = (u32)biasBits >> 0x1F << 0x13;
                    environment->mLightSets->mDistanceSamplers[setOffset * 2 + light] = mDistanceSampler;
                    source = &fragmentLight[lightOffset * 4];
                    if ((mFlags & 1) == 0) goto L66_1;
                } else {
                    field<s32>(source2, 0x1C) = (u32)(biasBits << 9) >> 0x14 | biasExponent << 0xC | (u32)biasBits >> 0x1F << 0x13;
                    environment->mLightSets->mDistanceSamplers[setOffset * 2 + light] = mDistanceSampler;
                    source = &fragmentLight[lightOffset * 4];
                    if ((mFlags & 1) == 0) goto L66_1;
                }
            }
        }
        source[5] = 1;
        goto L67;
    L66_1:;
        source[5] = 0;
    L67:;
        field<s32>(environment->mLightSets, setOffset * 8 + light * 16 + 0x1B4) = mAmbientColor;
        field<s32>(environment->mLightSets, setOffset * 8 + light * 16 + 0x1B8) = mDiffuseColor;
        field<s32>(environment->mLightSets, setOffset * 8 + light * 16 + 0x1BC) = mSpecular0Color;
        field<s32>(environment->mLightSets, setOffset * 8 + light * 16 + 0x1C0) = mSpecular1Color;
    }
}

void Light::writePositions(RenderEnvironment* environment, s32 lightSet, s32 light, sead::Matrix34f* view, sead::Matrix34f* secondView)
{
    sead::Vector3f viewPosition;
    sead::Vector3f secondViewPosition;
    LightCommands* lightCommands = environment->mLightCommands;
    nn::gr::FragmentLight* fragmentLight = &environment->mLightSets[(u16)lightSet].mLight;
    RecordedLight* recordedLight = &lightCommands->mLights[(u16)lightSet * 8 + light];
    if (!mIsEnabled) {
        recordedLight->mIsEnabled = false;
    } else {
        recordedLight->mIsEnabled = true;
        s32 recordedOffset = ((u32)(lightSet << 16) >> 8) + (light << 5);
        s32 sourceOffset = light * 0xB;
        if (mType == cLightType_Spot) {
            lightCommands->mLights[(u16)lightSet * 8 + light].mIsSpot = true;
            f32 spotX = mDirection.x;
            f32 spotY = mDirection.y;
            f32 spotY2 = mDirection.y;
            f32 spotZ = mDirection.z;
            f32 viewSpotX = view->m[0][0] * spotX + view->m[0][1] * spotY + view->m[0][2] * spotZ;
            f32 viewSpotY = view->m[1][0] * spotX + view->m[1][1] * spotY + view->m[1][2] * spotZ;
            f32 viewSpotZ = view->m[2][0] * spotX + view->m[2][1] * spotY + view->m[2][2] * spotZ;
            s32 recordedSpot = (s32)((u8*)lightCommands->mLights + recordedOffset);
            f32 secondSpotX = secondView->m[0][0] * spotX + secondView->m[0][1] * spotY2 + secondView->m[0][2] * spotZ;
            f32 secondSpotY = secondView->m[1][0] * spotX + secondView->m[1][1] * spotY2 + secondView->m[1][2] * spotZ;
            f32 secondSpotZ = secondView->m[2][0] * spotX + secondView->m[2][1] * spotY2 + secondView->m[2][2] * spotZ;
            s32 spotValueX = toFixed13(-viewSpotX);
            field<s32>(recordedSpot, 0xC) = spotValueX | toFixed13(-viewSpotY) << 16;
            s32 secondSpotValueX = toFixed13(-secondSpotX);
            field<s32>(recordedSpot, 0x10) = secondSpotValueX | toFixed13(-secondSpotY) << 16;
            field<s32>(recordedSpot, 0x14) = toFixed13(-viewSpotZ);
            field<s32>(recordedSpot, 0x18) = toFixed13(-secondSpotZ);
            s32 source = (s32)((u8*)fragmentLight + sourceOffset * 4 + 0x4);
            s32 sourceSpotX = toFixed13(-viewSpotX);
            field<s32>(source, 0x24) = sourceSpotX | toFixed13(-viewSpotY) << 16;
            field<s32>(source, 0x28) = toFixed13(-viewSpotZ);
        } else {
            lightCommands->mLights[(u16)lightSet * 8 + light].mIsSpot = false;
        }
        if (mType == cLightType_Directional) {
            f32 directionX = mDirection.x;
            f32 directionY = mDirection.y;
            f32 directionZ = mDirection.z;
            f32 directionX2 = mDirection.x;
            f32 viewZ = view->m[2][0] * directionX + view->m[2][1] * directionY + view->m[2][2] * directionZ;
            f32 viewY = view->m[1][0] * directionX + view->m[1][1] * directionY + view->m[1][2] * directionZ;
            f32 directionY2 = mDirection.y;
            f32 viewX = view->m[0][0] * directionX + view->m[0][1] * directionY + view->m[0][2] * directionZ;
            s32 recordedDirection = (s32)((u8*)lightCommands->mLights + recordedOffset);
            f32 secondViewY = -(secondView->m[1][0] * directionX2 + secondView->m[1][1] * directionY2 + secondView->m[1][2] * directionZ);
            f32 secondViewX = -(secondView->m[0][0] * directionX2 + secondView->m[0][1] * directionY2 + secondView->m[0][2] * directionZ);
            f32 secondViewZ = -(secondView->m[2][0] * directionX2 + secondView->m[2][1] * directionY2 + secondView->m[2][2] * directionZ);
            s32 viewValueX = toFloat16(-viewX);
            field<s32>(recordedDirection, 0x0) = viewValueX | toFloat16(-viewY) << 16;
            s32 secondViewValueX = toFloat16(secondViewX);
            field<s32>(recordedDirection, 0x4) = secondViewValueX | toFloat16(secondViewY) << 16;
            field<u16>(recordedDirection, 0x8) = toFloat16(-viewZ);
            field<u16>(recordedDirection, 0xA) = toFloat16(secondViewZ);
            s32 source2 = (s32)((u8*)fragmentLight + sourceOffset * 4 + 0x4);
            s32 sourceValueX = toFloat16(-viewX);
            field<s32>(source2, 0x10) = sourceValueX | toFloat16(-viewY) << 16;
            field<s32>(source2, 0x14) = toFloat16(-viewZ);
            field<u8>(source2, 0x18) = 1;
            return;
        }
        nn::math::VEC3Transform(&viewPosition, view, &mPosition);
        nn::math::VEC3Transform(&secondViewPosition, secondView, &mPosition);
        f32 positionY = viewPosition.y;
        f32 positionZ = viewPosition.z;
        s32 recordedPosition = (s32)((u8*)lightCommands->mLights + recordedOffset);
        f32 secondPositionX = secondViewPosition.x;
        f32 secondPositionY = secondViewPosition.y;
        f32 secondPositionZ = secondViewPosition.z;
        s32 positionValueX = toFloat16(viewPosition.x);
        field<s32>(recordedPosition, 0x0) = positionValueX | toFloat16(positionY) << 16;
        s32 secondPositionValueX = toFloat16(secondPositionX);
        field<s32>(recordedPosition, 0x4) = secondPositionValueX | toFloat16(secondPositionY) << 16;
        field<u16>(recordedPosition, 0x8) = toFloat16(positionZ);
        field<u16>(recordedPosition, 0xA) = toFloat16(secondPositionZ);
        s32 source3 = (s32)((u8*)fragmentLight + sourceOffset * 4 + 0x4);
        s32 sourcePositionX = toFloat16(viewPosition.x);
        field<s32>(source3, 0x10) = sourcePositionX | toFloat16(viewPosition.y) << 16;
        field<s32>(source3, 0x14) = toFloat16(viewPosition.z);
        field<u8>(source3, 0x18) = 0;
    }
}
