#pragma once

#include "Library/Effect/StripeHistory.hpp"
#include "Library/EffectParticleType.hpp"
#include "Library/EmitterSimpleCalc.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_003EAA08_10;
struct S_003EAA08_18;
struct S_003EAA08_1C;
struct S_003EAA08_29C;
struct S_003EAA08_2A0;
struct S_003EAA08_D8;
struct S_003EAA08_DC;
struct S_003EAA08_E0;
struct S_003EAA08_E4;
struct S_003EAA08_E8;
struct S_003EAA08_E8_138;
struct S_003EAA08_E8_60;
struct S_003EAA08_E8_6C;
struct S_003EB564;
struct S_003EBB60;
struct S_003EBD0C;
struct S_003EC100;
struct S_003EF244_10;
struct S_003EF244_4;
struct S_003EF244_8;
struct S_003EF31C_0;
struct S_003F0A54_0;
struct S_003F2E98;
struct S_003F2E98_;
struct S_003F31AC;
struct S_003F31AC_30_144_18;
struct S_003F62DC;
struct S_003F62DC_0;
namespace nw { namespace eft { class EmitterComplexCalc; } }
namespace nw { namespace eft { class EmitterData; } }
namespace nw { namespace eft { class EmitterInstance; } }
namespace nw { namespace eft { class FieldCollisionData; } }
namespace nw { namespace eft { class FieldConvergenceData; } }
namespace nw { namespace eft { class FieldMagnetData; } }
namespace nw { namespace eft { class FieldPosAddData; } }
namespace nw { namespace eft { class FieldRandomData; } }
namespace nw { namespace eft { class FieldSpinData; } }
namespace nw { namespace eft { class Particle; } }
namespace nw { namespace eft { class ParticleBuffers; } }
namespace nw { namespace eft { class ParticleStripe; } }
namespace nw { namespace eft { class SinCosSample; } }
namespace nw { namespace eft { class StripeVertexCommands; } }
namespace nw { namespace eft { class System; } }

// 0x14 bytes, as far as is known
struct S_003EB564
{
    s32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
};

// 0x2c bytes, as far as is known
struct S_003EBB60
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    s32 unk10; // 10
    u8 unk14; // 14
    u8 unk15[0x3];
    S_003EB564 unk18; // 18
};

// 0x10 bytes, as far as is known
struct S_003EBD0C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    u8 unkC; // C
    u8 unkD[0x3];
};

// 0x20 bytes, as far as is known
struct S_003EC100
{
    u16 unk0; // 0
    u16 unk2; // 2
    f32 unk4; // 4
    f32 unk8; // 8
    S_003EB564 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_003EF31C_0
{
    u8 unk0[0x4];
};

// 0x10 bytes, as far as is known
struct S_003EAA08_1C
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x6d8 bytes, as far as is known
struct S_003EAA08_D8
{
    u8 unk0[0x180];
    u8 unk180; // 180
    u8 unk181[0x1ab];
    f32 unk32C; // 32C
    f32 unk330; // 330
    f32 unk334; // 334
    u8 unk338[0x30];
    f32 unk368; // 368
    f32 unk36C; // 36C
    u8 unk370[0x70];
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x160];
    s32 unk548; // 548
    u8 unk54C[0xf0];
    f32 unk63C; // 63C
    f32 unk640; // 640
    f32 unk644; // 644
    u8 unk648[0x5c];
    f32 unk6A4; // 6A4
    f32 unk6A8; // 6A8
    u8 unk6AC[0x24];
    f32 unk6D0; // 6D0
    f32 unk6D4; // 6D4
};

// 0x284 bytes, as far as is known
struct S_003EAA08_18
{
    s32 unk0; // 0
    u8 unk4[0x214];
    s32 unk218; // 218
    s32 unk21C; // 21C
    u8 unk220[0xc];
    f32 unk22C; // 22C
    f32 unk230; // 230
    f32 unk234; // 234
    f32 unk238; // 238
    u8 unk23C[0x47];
    u8 unk283; // 283
};

// 0x4 bytes, as far as is known
struct S_003F0A54_0
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_003F2E98
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    nw::eft::ParticleCommands* unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_003EF244_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003EF244_8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003EF244_4
{
    u8 unk0[0x4];
};

// 0x34 bytes, as far as is known
struct S_003F31AC
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x14];
    s32 unk24; // 24
    u8 unk28[0x4];
    nw::eft::Particle* unk2C; // 2C
    nw::eft::Particle* unk30; // 30
};

// 0x23c bytes, as far as is known
struct S_003F31AC_30_144_18
{
    u8 unk0[0x238];
    f32 unk238; // 238
};

// 0x4 bytes, as far as is known
struct S_003EAA08_29C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003EAA08_2A0
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_003EAA08_E8_60
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_003EAA08_E8_6C
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_003EAA08_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003F62DC
{
    S_003F62DC_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003F62DC_0
{
    u8 unk0[0x4];
};

// 0x5880 bytes, as far as is known
class nw::eft::ParticleStripe
{
public:
    nw::eft::Particle* mParticle; // 0
    s32 mFront; // 4
    s32 mRear; // 8
    nw::eft::StripeHistory mHistory[256]; // C
    s32 mHistoryNum; // 580C
    s32 mGroupId; // 5810
    nw::eft::EmitterData* mData; // 5814
    s32 mCounter; // 5818
    sead::Matrix34f mEmitterMatrixSRT; // 581C
    sead::Vector3f mDirection; // 584C
    sead::Vector3f mSmoothedPosition; // 5858
    sead::Vector3f mSecondSmoothedPosition; // 5864
    nw::eft::ParticleStripe* mPrev; // 5870
    nw::eft::ParticleStripe* mNext; // 5874
    s32 mFirstVertex; // 5878
    s32 mVertexNum; // 587C
};

// 0x134 bytes, as far as is known
struct S_003EAA08_E0
{
    u8 unk0[0x5c];
    f32 unk5C; // 5C
    u8 unk60[0xd0];
    s32 unk130; // 130
};

// 0x60 bytes, as far as is known
struct S_003EAA08_DC
{
    u8 unk0[0x5c];
    f32 unk5C; // 5C
};

// 0x90 bytes, as far as is known
class nw::eft::StripeVertexCommands
{
public:
    s32 mFirstRegister; // 0
    s32 mIndexHeader; // 4
    f32 mAlpha0; // 8
    s32 mDataHeader; // C
    f32 mPositionZ0; // 10
    f32 mPositionY0; // 14
    f32 mPositionX0; // 18
    s32 mDirectionW0; // 1C
    f32 mDirectionZ0; // 20
    f32 mDirectionY0; // 24
    f32 mDirectionX0; // 28
    f32 mWidth0; // 2C
    f32 mSideZ0; // 30
    f32 mSideY0; // 34
    f32 mSideX0; // 38
    f32 mSubTextureV0; // 3C
    f32 mSubTextureU0; // 40
    f32 mTextureV0; // 44
    f32 mTextureU0; // 48
    f32 mAlpha1; // 4C
    f32 mPositionZ1; // 50
    f32 mPositionY1; // 54
    f32 mPositionX1; // 58
    s32 mDirectionW1; // 5C
    f32 mDirectionZ1; // 60
    f32 mDirectionY1; // 64
    f32 mDirectionX1; // 68
    f32 mWidth1; // 6C
    f32 mSideZ1; // 70
    f32 mSideY1; // 74
    f32 mSideX1; // 78
    f32 mSubTextureV1; // 7C
    f32 mSubTextureU1; // 80
    f32 mTextureV1; // 84
    u8 unk88[0x8];
};

// 0x38 bytes, as far as is known
struct S_003EAA08_E4
{
    u8 unk0[0x2c];
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
};

// 0x8 bytes, as far as is known
struct S_003F2E98_
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x6d8 bytes, as far as is known
struct S_003EAA08_E8_138
{
    u8 unk0[0x548];
    s32 unk548; // 548
    u8 unk54C[0x14];
    s32 unk560; // 560
    u8 unk564[0x4];
    s32 unk568; // 568
    u8 unk56C[0x8];
    f32 unk574; // 574
    f32 unk578; // 578
    f32 unk57C; // 57C
    f32 unk580; // 580
    f32 unk584; // 584
    f32 unk588; // 588
    u8 unk58C[0xa4];
    s32 unk630; // 630
    s32 unk634; // 634
    s32 unk638; // 638
    s32 unk63C; // 63C
    s32 unk640; // 640
    s32 unk644; // 644
    u8 unk648[0x4];
    f32 unk64C; // 64C
    f32 unk650; // 650
    f32 unk654; // 654
    f32 unk658; // 658
    f32 unk65C; // 65C
    f32 unk660; // 660
    f32 unk664; // 664
    s32 unk668; // 668
    f32 unk66C; // 66C
    f32 unk670; // 670
    f32 unk674; // 674
    f32 unk678; // 678
    f32 unk67C; // 67C
    f32 unk680; // 680
    f32 unk684; // 684
    f32 unk688; // 688
    f32 unk68C; // 68C
    f32 unk690; // 690
    f32 unk694; // 694
    f32 unk698; // 698
    u8 unk69C[0x4];
    u8 unk6A0; // 6A0
    u8 unk6A1; // 6A1
    u8 unk6A2; // 6A2
    u8 unk6A3[0x15];
    s32 unk6B8; // 6B8
    s32 unk6BC; // 6BC
    s32 unk6C0; // 6C0
    f32 unk6C4; // 6C4
    f32 unk6C8; // 6C8
    u16 unk6CC; // 6CC
    u8 unk6CE; // 6CE
    u8 unk6CF[0x1];
    f32 unk6D0; // 6D0
    f32 unk6D4; // 6D4
};

// 0x154 bytes, as far as is known
struct S_003EAA08_E8
{
    s32 unk0; // 0
    s32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    u8 unk2C[0x18];
    sead::Vector3f unk44; // 44
    f32 unk50; // 50
    f32 unk54; // 54
    f32 unk58; // 58
    f32 unk5C; // 5C
    S_003EAA08_E8_60* unk60; // 60
    f32 unk64; // 64
    f32 unk68; // 68
    S_003EAA08_E8_6C* unk6C; // 6C
    f32 unk70; // 70
    f32 unk74; // 74
    f32 unk78; // 78
    f32 unk7C; // 7C
    f32 unk80; // 80
    f32 unk84; // 84
    f32 unk88; // 88
    u8 unk8C[0x1c];
    f32 unkA8; // A8
    f32 unkAC; // AC
    s32 unkB0; // B0
    s32 unkB4; // B4
    s32 unkB8; // B8
    f32 unkBC; // BC
    s32 unkC0; // C0
    s32 unkC4; // C4
    s32 unkC8; // C8
    f32 unkCC; // CC
    f32 unkD0; // D0
    f32 unkD4; // D4
    f32 unkD8; // D8
    f32 unkDC; // DC
    f32 unkE0; // E0
    f32 unkE4; // E4
    f32 unkE8; // E8
    f32 unkEC; // EC
    s32 unkF0; // F0
    s32 unkF4; // F4
    s32 unkF8; // F8
    s32 unkFC; // FC
    f32 unk100; // 100
    f32 unk104; // 104
    f32 unk108; // 108
    f32 unk10C; // 10C
    f32 unk110; // 110
    f32 unk114; // 114
    f32 unk118; // 118
    f32 unk11C; // 11C
    s32 unk120; // 120
    s32 unk124; // 124
    s32 unk128; // 128
    s32 unk12C; // 12C
    s32 unk130; // 130
    sead::Matrix34f* unk134; // 134
    S_003EAA08_D8* unk138; // 138
    S_003EAA08_E0* unk13C; // 13C
    S_003EAA08_E0* unk140; // 140
    nw::eft::EmitterInstance* unk144; // 144
    s32 unk148; // 148
    u8 unk14C[0x4];
    s32 unk150; // 150
};

// 0x24 bytes, as far as is known
class nw::eft::EmitterComplexCalc : public nw::eft::EmitterSimpleCalc
{
public:
    virtual void calcEmitter(nw::eft::EmitterInstance* emitter); // 003F5494 v08
    virtual EffectParticleType getParticleType(); // 005648DC v0C
    virtual u32* calcParticles(u32* commands, nw::eft::EmitterInstance* emitter, s32 isStopped); // 003F5498 v10
    virtual u32* calcChildParticles(u32* commands, nw::eft::EmitterInstance* emitter, s32 isStopped); // 003F5734 v14
    virtual void calcParticlesUndrawn(nw::eft::EmitterInstance* emitter); // 003F62DC v18
    virtual void calcChildParticlesUndrawn(nw::eft::EmitterInstance* emitter); // 003F6638 v1C

};

namespace nw { namespace eft { void normalizeOr(sead::Vector3f* out, sead::Vector3f* vector, sead::Vector3f* fallback); } } // 003E1980
namespace nw { namespace eft { nw::eft::Particle* removeParticle(nw::eft::Particle* particle); } } // 003EA528
namespace nw { namespace eft { nw::eft::Particle* emitRectangle(nw::eft::EmitterInstance* emitter); } } // 003EA664
namespace nw { namespace eft { void applyFluctuation(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle); } } // 003EAA08
namespace nw { namespace eft { nw::eft::Particle* emitFillCircle(nw::eft::EmitterInstance* emitter); } } // 003EAA88
namespace nw { namespace eft { nw::eft::Particle* emitFillSphere(nw::eft::EmitterInstance* emitter); } } // 003EAE54
namespace nw { namespace eft { void* applyFieldSpin(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle, nw::eft::FieldSpinData* data); } } // 003EB564
namespace nw { namespace eft { void* applyFieldMagnet(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle, nw::eft::FieldMagnetData* data); } } // 003EBB60
namespace nw { namespace eft { void* applyFieldPosAdd(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle, nw::eft::FieldPosAddData* data); } } // 003EBD0C
namespace nw { namespace eft { void* applyFieldRandom(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle, nw::eft::FieldRandomData* data); } } // 003EBDB4
namespace nw { namespace eft { nw::eft::Particle* emitLineSameDivide(nw::eft::EmitterInstance* emitter); } } // 003EBE38
namespace nw { namespace eft { void* applyFieldCollision(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle, nw::eft::FieldCollisionData* data); } } // 003EC100
namespace nw { namespace eft { void* applyFieldConvergence(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle, nw::eft::FieldConvergenceData* data); } } // 003ECC68
namespace nw { namespace eft { nw::eft::Particle* emitSphereSameDivide64(nw::eft::EmitterInstance* emitter); } } // 003ECD88
namespace nw { namespace eft { void calcChildParticle(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle); } } // 003ED284
namespace nw { namespace eft { void calcParticle(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle); } } // 003EDE3C
namespace nw { namespace eft { void drawParticle(); } } // 003EF2FC
namespace nw { namespace eft { void calcAndWriteChildParticle(nw::eft::Particle* particle); } } // 003EF31C
namespace nw { namespace eft { void calcAndWriteParticle(nw::eft::Particle* particle); } } // 003F0A54
namespace nw { namespace eft { void drawParticleWithDirection(nw::eft::Particle* particle); } } // 003F11B8
namespace nw { namespace eft { void drawParticleWithDirectionMatrix(nw::eft::Particle* particle); } } // 003F1204
namespace nw { namespace eft { void writeChildParticle(nw::eft::Particle* particle); } } // 003F1234
namespace nw { namespace eft { void writeParticle(nw::eft::Particle* particle); } } // 003F17EC
namespace nw { namespace eft { void drawParticleWithRotationMatrix(nw::eft::Particle* particle); } } // 003F1A5C
namespace nw { namespace eft { void drawParticleWithDirectionRotation(nw::eft::Particle* particle); } } // 003F1A80
namespace nw { namespace eft { void drawParticleWithDirectionRotationMatrix(nw::eft::Particle* particle); } } // 003F218C
namespace nw { namespace eft { void drawPrimitiveWithDirection(nw::eft::Particle* particle); } } // 003F21C4
namespace nw { namespace eft { void drawPrimitiveWithDirectionMatrix(nw::eft::Particle* particle); } } // 003F21F8
namespace nw { namespace eft { void drawPrimitiveWithRotation(nw::eft::Particle* particle); } } // 003F3158
namespace nw { namespace eft { void drawPrimitiveWithRotationMatrix(nw::eft::Particle* particle); } } // 003F317C
namespace nw { namespace eft { void updateStripeAndChildren(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle); } } // 003F4E98
namespace nw { namespace eft { void emitChildParticles(nw::eft::EmitterInstance* emitter, nw::eft::Particle* parent); } } // 003F58E8
namespace nw { namespace eft { void calcColorAnimAfterStep(nw::eft::Particle* particle, s32 colorIndex); } } // 003F6740
namespace nw { namespace eft { void drawParticleWithMatrix(nw::eft::Particle* particle); } } // 003F6A10
namespace nw { namespace eft { void addParticleToBatch(); } } // 003F6A20
namespace nw { namespace eft { void writeEmitterMatrix(nw::eft::Particle* particle); } } // 003F6A8C
namespace nw { namespace eft { void calcColorAnim(nw::eft::Particle* particle, s32 colorIndex); } } // 003F6B40
namespace nw { namespace eft { void writePrimitive(nw::eft::Particle* particle); } } // 003F6E1C

extern nw::eft::SinCosSample sEffectSinCosTable[256];
extern s32 sDrawParticleFunctions[16];
extern nw::eft::ParticleCommands* sCommands;
extern s32 sBatchNum;
extern s32 sDrawnParticleNum;
extern s32 sParticleRegisterNum;
extern s32 sVertexColorIndex;
extern sead::Vector2f sParticleScale;
extern nw::eft::ParticleBuffers* sParticleBuffers;
extern nw::eft::System* sEmitterCalcSystem;
extern f32* sWaveTable;
extern sead::Vector3f* sRandomVectors;
