#pragma once

#include "Library/Color4fConstructor.hpp"
#include "Library/EffectRotationColorUpdate.hpp"
#include "Library/EffectTextureUpdate.hpp"
#include "Library/EffectVelocityUpdate.hpp"
#include "Library/EmitterCommands.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace eft { class EmitterAnimCurve; } }
namespace nw { namespace eft { class EmitterCalc; } }
namespace nw { namespace eft { class EmitterController; } }
namespace nw { namespace eft { class EmitterData; } }
namespace nw { namespace eft { class EmitterInstance; } }
namespace nw { namespace eft { class EmitterSet; } }
namespace nw { namespace eft { class Particle; } }
namespace nw { namespace eft { class Primitive; } }
namespace nw { namespace eft { class ShaderProgram; } }

// One source of particles.
// 0x2b0 bytes, as far as is known
class nw::eft::EmitterInstance
{
public:
    nw::eft::EmitterInstance* init(nw::eft::EmitterData* data); // 001130F4
    void updateResInfo(); // 00113A34
    void selectVariant(); // 00113F2C
    void initMatrix(); // 0011410C

    s32 mFrame; // 0
    s32 mIntervalTimer; // 4
    s32 mAnimFlags; // 8
    s32 mParticleNum; // C
    s32 mChildNum; // 10
    s32 mGroupId; // 14
    nw::eft::EmitterSet* mEmitterSet; // 18
    nw::eft::EmitterController* mController; // 1C
    s32 mCreateId; // 20
    sead::Matrix34f mMatrixRT; // 24
    sead::Matrix34f mMatrixSRT; // 54
    u16 mVelocityRandomIndex; // 84
    u16 mPositionRandomIndex; // 86
    s32 mRandom; // 88
    s32 mInterval; // 8C
    f32 mFade; // 90
    sead::Vector3f mPrevPosition; // 94
    f32 mLeftDistance; // A0
    sead::Vector3f mRandomScale; // A4
    sead::Vector3f mRandomRotation; // B0
    sead::Vector3f mRandomPosition; // BC
    s32 mFollowType; // C8
    nw::eft::EmitterInstance* mNext; // CC
    nw::eft::EmitterInstance* mPrev; // D0
    nw::eft::EmitterCalc* mCalc; // D4
    nw::eft::EmitterData* mData; // D8
    nw::eft::Particle* mParticles; // DC
    nw::eft::Particle* mChildren; // E0
    nw::eft::Particle* mLastParticle; // E4
    nw::eft::Particle* mLastChild; // E8
    nw::eft::ShaderProgram* mShaderPrograms[2]; // EC
    nw::eft::Primitive* mPrimitives[2]; // F4
    s32 mAnims; // FC
    s32 mAnimNum; // 100
    nw::eft::EmitterAnimCurve* mAnimCurves[25]; // 104
    f32 mEmissionRate; // 168
    f32 mParticleLife; // 16C
    sead::Vector3f mScale; // 170
    sead::Vector3f mRotation; // 17C
    sead::Vector3f mPosition; // 188
    sead::Color4f mColor; // 194
    f32 mOutwardSpeed; // 1A4
    f32 mDirectionSpeed; // 1A8
    sead::Vector2f mParticleScale; // 1AC
    sead::Vector3f mSubColor; // 1B4
    sead::Vector3f mVolumeScale; // 1C0
    sead::Matrix34f mLocalMatrixRT; // 1CC
    sead::Matrix34f mLocalMatrixSRT; // 1FC
    f32 mEmissionRest; // 22C
    u8 unk230[0x4];
    s32 mUpdateFlags; // 234
    s32 mChildUpdateFlags; // 238
    nw::eft::EmitterCommands mCommands; // 23C
    s32 mDrawnParticleNum; // 29C
    s32 mDrawnChildNum; // 2A0
    s32 mStripeVertexNum; // 2A4
    EffectVelocityUpdate mVelocityUpdate; // 2A8
    EffectRotationColorUpdate mRotationColorUpdate; // 2A9
    EffectTextureUpdate mTextureUpdate; // 2AA
    bool mUpdatesDirection; // 2AB
    bool mHasAlphaAnim; // 2AC
    bool mHasScaleAnim; // 2AD
    u8 unk2AE[0x2];
};

namespace nw { namespace eft { void drawParticleWithRotation(nw::eft::Particle* particle); } } // 003F1638
namespace nw { namespace eft { void drawPrimitive(nw::eft::Particle* particle); } } // 003F165C
