#pragma once

#include "Library/Color4fConstructor.hpp"
#include "Library/Effect/TextureImage.hpp"
#include "Library/EffectParticleType.hpp"
#include "Library/EmitterSimpleCalc.hpp"
#include "Library/LinearTextureFormat.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_003EE6B0_130;
namespace nw { namespace eft { class AlphaAnim; } }
namespace nw { namespace eft { class EmitterData; } }
namespace nw { namespace eft { class EmitterInstance; } }
namespace nw { namespace eft { class Particle; } }
namespace nw { namespace eft { class ParticleStripe; } }
namespace nw { namespace eft { class ScaleAnim; } }

// How an emitter looks and behaves, from the effect file.
// 0x73c bytes, as far as is known
class nw::eft::EmitterData
{
public:
    s32 mType; // 0
    u32 mFlags; // 4
    s32 mRandomSeed; // 8
    u8 unkC[0x28];
    s32 mDrawCallbackIndex; // 34
    s32 mNameOffset; // 38
    const char* mName; // 3C
    nw::eft::TextureImage mTextures[2]; // 40
    s32 mAnims; // 138
    s32 mAnimsOffset; // 13C
    s32 mAnimNum; // 140
    u8 unk144[0x8];
    s32 mPrimitiveIndex; // 14C
    u8 unk150[0x8];
    s32 mMaterialCommandsOffset; // 158
    u8 unk15C[0x1f];
    bool mIsGravityInWorld; // 17B
    u8 unk17C[0x1];
    bool mStopsEmittingInFade; // 17D
    u8 mSphereTableIndex; // 17E
    bool mHasRandomSweepStart; // 17F
    bool mDrawsParent; // 180
    bool mEmitsByDistance; // 181
    bool mHasVolumeLatitude; // 182
    bool mResetsMatrixAfterEmission; // 183
    bool mIsRotationDirectionRandom[3]; // 184
    u8 unk187[0x1];
    s32 mUpdateFlags; // 188
    u8 unk18C[0x4];
    s32 mFollowType; // 190
    u8 unk194[0x74];
    sead::Vector3f mScale; // 208
    sead::Vector3f mRotation; // 214
    sead::Vector3f mPosition; // 220
    sead::Vector3f mRandomRotation; // 22C
    sead::Vector3f mRandomPosition; // 238
    u8 unk244[0xc];
    s32 mVolumeType; // 250
    sead::Vector3f mVolumeSize; // 254
    s32 mSweepStart; // 260
    s32 mSweepAngle; // 264
    f32 mVolumeAngleRandom; // 268
    f32 mCaliber; // 26C
    f32 mVolumeLatitude; // 270
    sead::Vector3f mVolumeLatitudeDirection; // 274
    f32 mLineCenter; // 280
    sead::Vector3f mVolumeScale; // 284
    sead::Vector3f mColor; // 290
    u8 unk29C[0x4];
    sead::Vector3f mSubColor; // 2A0
    u8 unk2AC[0x4];
    f32 mAlpha; // 2B0
    f32 mEmissionDistance; // 2B4
    f32 mMaxMoveDistance; // 2B8
    f32 mMinMoveDistance; // 2BC
    f32 mIgnoredMoveDistance; // 2C0
    f32 mEmissionRate; // 2C4
    s32 mEmissionStartFrame; // 2C8
    s32 mEmissionEndFrame; // 2CC
    s32 mInterval; // 2D0
    s32 mRandomInterval; // 2D4
    f32 mOutwardSpeed; // 2D8
    f32 mDirectionSpeed; // 2DC
    f32 mRandomSpeedRatio; // 2E0
    sead::Vector3f mDirection; // 2E4
    f32 mSpreadAngle; // 2F0
    sead::Vector3f mRandomVelocity; // 2F4
    f32 mVelocityResistance; // 300
    sead::Vector3f mGravity; // 304
    f32 mHorizontalSpeed; // 310
    f32 mRandomPositionRange; // 314
    f32 mInheritedVelocityRatio; // 318
    s32 mParticleLife; // 31C
    s32 mRandomParticleLife; // 320
    s32 mMeshType; // 324
    s32 mBillboardType; // 328
    sead::Vector2f mRotationCenter; // 32C
    u8 unk334[0x4];
    nw::eft::TextureAnim mTextureAnims[2]; // 338
    s32 mColorTypes[2]; // 428
    sead::Color4f mColors[6]; // 430
    s32 mColorStartPercents[2]; // 490
    s32 mColorPeakPercents[2]; // 498
    s32 mColorEndPercents[2]; // 4A0
    s32 mColorRepeatNums[2]; // 4A8
    s32 mIsColorStartRandom[2]; // 4B0
    f32 mColorScale; // 4B8
    f32 mPeakAlpha; // 4BC
    f32 mAlphaStartChange; // 4C0
    f32 mAlphaEndChange; // 4C4
    s32 mAlphaStartPercent; // 4C8
    s32 mAlphaEndPercent; // 4CC
    u8 unk4D0[0x8];
    s32 mScaleStartPercent; // 4D8
    s32 mScaleEndPercent; // 4DC
    f32 mRandomScaleRatio; // 4E0
    sead::Vector2f mParticleScale; // 4E4
    sead::Vector2f mPeakScale; // 4EC
    sead::Vector2f mScaleStartChange; // 4F4
    sead::Vector2f mScaleEndChange; // 4FC
    f32 mSpeedScaleY; // 504
    sead::Vector3f mParticleRotation; // 508
    sead::Vector3f mRandomParticleRotation; // 514
    sead::Vector3f mAngularVelocity; // 520
    sead::Vector3f mRandomAngularVelocity; // 52C
    f32 mRotationResistance; // 538
    f32 mFadeSpeed; // 53C
    u8 unk540[0x4];
    s32 mShaderIndex; // 544
    u32 mChildFlags; // 548
    u16 mFieldFlags; // 54C
    u16 mFluctuationFlags; // 54E
    u16 mStripeFlags; // 550
    u8 unk552[0x4];
    u16 mFieldOffset; // 556
    u16 mFluctuationOffset; // 558
    u16 mStripeOffset; // 55A
    u8 unk55C[0x4];
    s32 mChildEmissionNum; // 560
    s32 mChildStartPercent; // 564
    s32 mChildLife; // 568
    s32 mChildInterval; // 56C
    u32 mChildParticleFlags; // 570
    f32 mChildVelocityInheritance; // 574
    f32 mChildOutwardSpeed; // 578
    sead::Vector3f mChildRandomVelocity; // 57C
    f32 mChildRandomOffset; // 588
    u8 unk58C[0x8];
    s32 mChildPrimitiveIndex; // 594
    u8 unk598[0x8];
    s32 mChildMeshType; // 5A0
    u8 unk5A4[0xc];
    nw::eft::TextureImage mChildTexture; // 5B0
    u8 unk62C[0x4];
    sead::Vector3f mChildColor; // 630
    sead::Vector3f mChildSubColor; // 63C
    u8 unk648[0x4];
    f32 mChildAlpha; // 64C
    f32 mChildEndAlpha; // 650
    f32 mChildStartAlpha; // 654
    f32 mChildScaleInheritance; // 658
    sead::Vector2f mChildScale; // 65C
    f32 mChildRandomScale; // 664
    s32 mChildRotationType; // 668
    sead::Vector3f mChildRotation; // 66C
    sead::Vector3f mChildRandomRotation; // 678
    sead::Vector3f mChildAngularVelocity; // 684
    sead::Vector3f mChildRandomAngularVelocity; // 690
    f32 mChildRotationDamping; // 69C
    bool mHasRandomChildRotationSignX; // 6A0
    bool mHasRandomChildRotationSignY; // 6A1
    bool mHasRandomChildRotationSignZ; // 6A2
    u8 unk6A3[0x1];
    sead::Vector2f mChildRotationCenter; // 6A4
    sead::Vector3f mChildGravity; // 6AC
    s32 mChildFadeOutStartFrame; // 6B8
    s32 mChildFadeInFrames; // 6BC
    s32 mChildScaleStartFrame; // 6C0
    sead::Vector2f mChildEndScale; // 6C4
    u16 mChildRandomPatternNum; // 6CC
    u8 mChildPatternColumns; // 6CE
    u8 unk6CF[0x1];
    sead::Vector2f mChildPatternSize; // 6D0
    u8 mChildPatterns[32]; // 6D8
    s16 mChildPatternInterval; // 6F8
    s16 mChildPatternNum; // 6FA
    bool mIsChildPatternClamped; // 6FC
    u8 unk6FD[0xb];
    f32 mChildAirResistance; // 708
    u8 unk70C[0x8];
    s32 mChildMaterialCommandsOffset; // 714
    u8 unk718[0x20];
    s32 mChildShaderIndex; // 738
};

// One particle, shared by all kinds; mData is NULL while it is free.
// 0x158 bytes, as far as is known
class nw::eft::Particle
{
public:
    void calcColor(sead::Color4f* color); // 003EEF88

    s32 mAge; // 0
    s32 mLife; // 4
    sead::Vector3f mPosition; // 8
    sead::Vector3f mDirection; // 14
    sead::Vector3f mVelocity; // 20
    sead::Vector3f mWorldPosition; // 2C
    sead::Vector3f mWorldDirection; // 38
    sead::Vector3f mRotation; // 44
    sead::Vector3f mAngularVelocity; // 50
    f32 mAlpha; // 5C
    nw::eft::AlphaAnim* mAlphaAnim; // 60
    sead::Vector2f mScale; // 64
    nw::eft::ScaleAnim* mScaleAnim; // 6C
    f32 mTextureRotation; // 70
    sead::Vector2f mTextureOffset; // 74
    sead::Vector2f mTextureScroll; // 7C
    sead::Vector2f mTextureScale; // 84
    f32 mSubTextureRotation; // 8C
    sead::Vector2f mSubTextureOffset; // 90
    sead::Vector2f mSubTextureScroll; // 98
    sead::Vector2f mSubTextureScale; // A0
    f32 mFade; // A8
    f32 mScaleFactor; // AC
    sead::Vector3f mColor; // B0
    u8 unkBC[0x4];
    sead::Vector3f mSubColor; // C0
    u8 unkCC[0x4];
    sead::Matrix34f mOwnMatrixRT; // D0
    sead::Matrix34f mOwnMatrixSRT; // 100
    sead::Matrix34f* mMatrixRT; // 130
    sead::Matrix34f* mMatrixSRT; // 134
    nw::eft::EmitterData* mData; // 138
    nw::eft::Particle* mPrev; // 13C
    nw::eft::Particle* mNext; // 140
    nw::eft::EmitterInstance* mEmitter; // 144
    nw::eft::ParticleStripe* mStripe; // 148
    EffectParticleType mType; // 14C
    u32 mRandom; // 150
    f32 mChildEmitCounter; // 154
};

// 0x2c bytes, as far as is known
struct S_003EE6B0_130
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    u8 unkC[0x4];
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    u8 unk1C[0x4];
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
};

namespace nw { namespace eft { void updateNoRotationNorColor(nw::eft::Particle* particle); } } // 003EE348
namespace nw { namespace eft { void updateColor(nw::eft::Particle* particle); } } // 003EE34C
namespace nw { namespace eft { void updateSubColor(nw::eft::Particle* particle); } } // 003EE35C
namespace nw { namespace eft { void updateRotation(nw::eft::Particle* particle); } } // 003EE36C
namespace nw { namespace eft { void updateTexturePattern(nw::eft::Particle* particle); } } // 003EE3A0
namespace nw { namespace eft { void updateNoTexture(nw::eft::Particle* particle); } } // 003EE450
namespace nw { namespace eft { void updateTextureScroll(nw::eft::Particle* particle); } } // 003EE454
namespace nw { namespace eft { void updateNoVelocity(nw::eft::Particle* particle); } } // 003EE4AC
namespace nw { namespace eft { void updateTexturePatternAndScroll(nw::eft::Particle* particle); } } // 003EE4B0
namespace nw { namespace eft { void updateBothColors(nw::eft::Particle* particle); } } // 003EE5A4
namespace nw { namespace eft { void updateRotationAndColor(nw::eft::Particle* particle); } } // 003EE5C4
namespace nw { namespace eft { void updateRotationAndSubColor(nw::eft::Particle* particle); } } // 003EE604
namespace nw { namespace eft { void updateResistance(nw::eft::Particle* particle); } } // 003EE644
namespace nw { namespace eft { void updateFollowedPosition(nw::eft::Particle* particle); } } // 003EE678
namespace nw { namespace eft { void updateGravityAndResistance(nw::eft::Particle* particle); } } // 003EE6B0
namespace nw { namespace eft { void updateGravityAndFollowedPosition(nw::eft::Particle* particle); } } // 003EE6E4
namespace nw { namespace eft { void updateResistanceAndFollowedPosition(nw::eft::Particle* particle); } } // 003EE728
namespace nw { namespace eft { void updateGravityResistanceAndFollowedPosition(nw::eft::Particle* particle); } } // 003EE790
namespace nw { namespace eft { nw::eft::Particle* emitBox(nw::eft::EmitterInstance* emitter); } } // 003EE804
namespace nw { namespace eft { nw::eft::Particle* emitLine(nw::eft::EmitterInstance* emitter); } } // 003EEC6C
bool convertLinearTexture(LinearTextureFormat format, u32 width, u32 height, void* source, void* destination); // 003EEF24
namespace nw { namespace eft { LinearTextureFormat getLinearTextureFormat(s32 format); } } // 003EEF68
