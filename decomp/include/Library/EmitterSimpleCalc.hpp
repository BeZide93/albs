#pragma once

#include "Library/Effect/EmitterAnimKey.hpp"
#include "Library/Effect/ParticleRenderer.hpp"
#include "Library/EffectParticleType.hpp"
#include "Library/EmitterCalc.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_003F0010_;
struct S_003F0010__0;
struct S_003F13CC_134;
struct S_003F4680;
struct S_005647D4;
namespace nw { namespace eft { class EmitterAnimCurve; } }
namespace nw { namespace eft { class EmitterInstance; } }
namespace nw { namespace eft { class EmitterSimpleCalc; } }
namespace nw { namespace eft { class Particle; } }
namespace nw { namespace eft { class ParticleCommands; } }
namespace nw { namespace eft { class TextureAnim; } }

// What the vertex shader gets to know about one particle, as commands that set its registers; each vector is in the order w, z, y, x.
// 0xb0 bytes, as far as is known
class nw::eft::ParticleCommands
{
public:
    s32 mFirstRegister; // 0
    s32 mIndexHeader; // 4
    f32 mAlpha; // 8
    s32 mDataHeader; // C
    f32 mColorB; // 10
    f32 mColorG; // 14
    f32 mColorR; // 18
    f32 mSubTextureRotation; // 1C
    f32 mTextureRotation; // 20
    f32 mScaleY; // 24
    f32 mScaleX; // 28
    f32 mTextureScaleY; // 2C
    f32 mTextureScaleX; // 30
    f32 mTextureOffsetY; // 34
    f32 mTextureOffsetX; // 38
    f32 mSubTextureScaleY; // 3C
    f32 mSubTextureScaleX; // 40
    f32 mSubTextureOffsetY; // 44
    f32 mSubTextureOffsetX; // 48
    f32 mPositionW; // 4C
    f32 mPositionZ; // 50
    f32 mPositionY; // 54
    f32 mPositionX; // 58
    s32 mDirectionW; // 5C
    f32 mDirectionZ; // 60
    f32 mDirectionY; // 64
    f32 mDirectionX; // 68
    f32 mRotationW; // 6C
    f32 mRotationZ; // 70
    f32 mRotationY; // 74
    f32 mRotationX; // 78
    f32 mMatrix[12]; // 7C
    s32 unkAC; // AC
};

// 0x2c bytes, as far as is known
struct S_003F0010_
{
    S_003F0010__0* unk0; // 0
    u8 unk4[0x1c];
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
};

// How a texture of the particles steps through its patterns, scrolls, grows and turns.
// 0x78 bytes, as far as is known
class nw::eft::TextureAnim
{
public:
    u8 unk0[0x1];
    bool mStartsRandomly; // 1
    bool mStopsAtEnd; // 2
    u8 mColumnNum; // 3
    u8 unk4[0x1];
    u8 mRandomPatternNum; // 5
    u8 unk6[0x2];
    s16 mFrameInterval; // 8
    s16 mPatternNum; // A
    u8 mPatterns[32]; // C
    u8 unk2C[0x4];
    sead::Vector2f mPatternSize; // 30
    u8 unk38[0x4];
    sead::Vector2f mScrollVelocity; // 3C
    sead::Vector2f mScroll; // 44
    sead::Vector2f mRandomScroll; // 4C
    sead::Vector2f mScaleVelocity; // 54
    sead::Vector2f mScale; // 5C
    sead::Vector2f mRandomScale; // 64
    f32 mRotationVelocity; // 6C
    f32 mRotation; // 70
    f32 mRandomRotation; // 74
};

// Moves one value of an emitter over time; mTarget counts the values from mEmissionRate on, and mInterpolation 1 eases in and out.
// 0x1c bytes, as far as is known
class nw::eft::EmitterAnimCurve
{
public:
    f32 getValue(f32 frame); // 003F42A4

    s32 mKeyNum; // 0
    s32 mInterpolation; // 4
    s32 mTarget; // 8
    s32 mIsLoop; // C
    u8 unk10[0x4];
    nw::eft::EmitterAnimKey mKeys[1]; // 14
};

// 0x2c bytes, as far as is known
struct S_005647D4
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_003F0010__0
{
    u8 unk0[0x4];
};

// 0x30 bytes, as far as is known
struct S_003F13CC_134
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_003F4680
{
    u8 unk0[0x4];
};

// For emitters whose particles have no children and no stripes.
// 0x24 bytes, as far as is known
class nw::eft::EmitterSimpleCalc : public nw::eft::EmitterCalc
{
public:
    virtual void calcEmitter(nw::eft::EmitterInstance* emitter); // 003F77B4 v08
    virtual EffectParticleType getParticleType(); // 005648CC v0C
    virtual u32* calcParticles(u32* commands, nw::eft::EmitterInstance* emitter, s32 isStopped); // 003F43DC v10
    virtual void calcParticlesUndrawn(nw::eft::EmitterInstance* emitter); // 003F4680 v18
    void applyAnims(nw::eft::EmitterInstance* emitter); // 003F4750
    static void updateParticle(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle); // 003ED794
    static void updateAndDrawParticle(nw::eft::Particle* particle); // 003EF924
    static void drawParticle(nw::eft::Particle* particle); // 003F13CC

    nw::eft::ParticleRenderer mRenderer; // 4
};

namespace nw { namespace eft { void calcTexturePattern(f32* u, f32* v, nw::eft::Particle* particle, nw::eft::TextureAnim* anim); } } // 003F41F8

extern s32 sColorUpdateFlags[2];
extern s32 sIsDrawingChildren;
extern void* sEmitFunctions[15];
extern s32 sVelocityUpdateFunctions[8];
extern s32 sRotationColorUpdateFunctions[7];
extern s32 sTextureUpdateFunctions[4];
