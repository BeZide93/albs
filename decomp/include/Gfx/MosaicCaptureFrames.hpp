#pragma once

#include "Gfx/LightType.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class H3dLutSampler;
class Light;
class RenderEnvironment;
struct S_002FEB78_8;
struct S_00549C10;
struct S_00549C1C_;

// 0x8 bytes, as far as is known
struct S_00549C10
{
    u8 unk0[0x8];
};

// 0x4 bytes, as far as is known
struct S_00549C1C_
{
    f32 unk0; // 0
};

// A copy of a light of the model file that can be changed.
// 0x70 bytes, as far as is known
class Light
{
public:
    Light(); // 002FF488
    void apply(s32 lightSetIndex, RenderEnvironment* environment, s32 lightIndex, sead::Vector3f* position, sead::Matrix34f* leftView, sead::Matrix34f* rightView, bool isEnabled); // 002FEB78
    void writePosition(RenderEnvironment* environment, s32 lightSetIndex, s32 lightIndex, sead::Matrix34f* view); // 00567734
    void lerp(Light* target, bool copiesAttenuation, f32 rate); // 002FEC08
    void fadeOut(Light* target, bool copiesAttenuation, f32 rate); // 002FF068
    bool getAttenuationStart(f32* out); // 00549C1C
    void writeSettings(RenderEnvironment* environment, s32 lightSet, s32 light); // 00567904
    void writePositions(RenderEnvironment* environment, s32 lightSet, s32 light, sead::Matrix34f* view, sead::Matrix34f* secondView); // 00567AFC

    s32 unk0; // 0
    u8 unk4[0x4];
    S_002FEB78_8* unk8; // 8
    u8 unkC[0x10];
    sead::Vector3f mPosition; // 1C
    LightType mType; // 28
    bool mIsEnabled; // 29
    u8 mFlags; // 2A
    u8 mAngleLutSettings; // 2B
    u8 unk2C[0x4];
    u32 mAmbientColor; // 30
    u32 mDiffuseColor; // 34
    u32 mSpecular0Color; // 38
    u32 mSpecular1Color; // 3C
    sead::Vector3f mDirection; // 40
    H3dLutSampler* mDistanceSampler; // 4C
    H3dLutSampler* mAngleSampler; // 50
    f32 mAttenuationStart; // 54
    f32 mAttenuationEnd; // 58
    const char* mDistanceLutName; // 5C
    const char* mDistanceSamplerName; // 60
    const char* mAngleLutName; // 64
    const char* mAngleSamplerName; // 68
    Light* mSource; // 6C
};
