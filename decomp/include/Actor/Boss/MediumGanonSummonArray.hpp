#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Actor;
class ActorMgr;
class EnemyMediumGanonShake;
class EnemyParam;
class MediumGanonSummon;
class MediumGanonSummonArray;
class PadMgr;
class PlayerMgr;
class PulseColor;
struct S_001E8C64_E34;
struct S_001E8C64_E34_0;
struct S_002E74DC;
struct S_002E7F48;
struct S_002E8AA4_970;
struct S_002E8AA4_B0C;
struct S_002E8AA4_B7C;
struct S_002E9730_B0C;
struct S_002EE65C_B0C;
struct S_002EE65C_DB4;
struct S_002EE65C_DB4_14;
struct S_002F36B4_DC4;
struct S_002F36B4_DC4_0;
struct S_002F4594_;
struct S_002F46E8;
struct S_002F5090_;
struct S_002F5110_;
struct S_002F5110_C28;
struct S_002F5110_C40;
struct S_002F5304_;
struct S_002F5304_C40;
struct S_002F653C_B0C;
struct S_00359454_;
struct S_00359454_28;
struct S_0039D398;
struct S_0039D398_;
struct S_0039D434_4D4;
struct S_003A40E4;
struct S_003A40E4_20;
struct S_003A40E4_4;
struct S_003A42B0;
struct S_00548CB4_40C;
struct S_00548CB4_40C_24;
struct S_00548CC8;
struct S_00548CC8_;
struct S_0068B190;
struct S_0068B190__8;

// 0x34 bytes, as far as is known
struct S_001E8C64_E34_0
{
    u8 unk0[0x30];
    s32 unk30; // 30
};

// 0xc bytes, as far as is known
struct S_002E74DC
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_002E8AA4_B7C
{
    u8 unk0[0x4];
};

// 0x14 bytes, as far as is known
struct S_002E8AA4_970
{
    u8 unk0[0x13];
    u8 unk13; // 13
};

// 0x18 bytes, as far as is known
struct S_002EE65C_DB4
{
    u8 unk0[0x14];
    S_002EE65C_DB4_14* unk14; // 14
};

// 0x14 bytes, as far as is known
class MediumGanonSummonArray
{
public:
    MediumGanonSummon* add(s32 wallOffset, u16 kind); // 0068B190

    s32 mNum; // 0
    s32 mNumMax; // 4
    MediumGanonSummon** mPtrs; // 8
    MediumGanonSummon* mFree; // C
    MediumGanonSummon* unk10; // 10
};

// A soldier to call: how many walls from the one in front, and which kind.
// 0x34 bytes, as far as is known
class MediumGanonSummon
{
public:
    s32 mWallOffset; // 0
    u16 mKind; // 4
    u8 unk6[0x1a];
    s32 unk20; // 20
    u8 unk24[0x4];
    sead::BufferedSafeString unk28; // 28
};

// 0x1f0 bytes, as far as is known
struct S_002F36B4_DC4
{
    S_002F36B4_DC4_0* unk0; // 0
    u8 unk4[0x160];
    s32 unk164; // 164
    u8 unk168[0x84];
    s32* unk1EC; // 1EC
};

// 0x14 bytes, as far as is known
struct S_002F36B4_DC4_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0xc bytes, as far as is known
struct S_002F4594_
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x34 bytes, as far as is known
struct S_002F46E8
{
    u8 unk0[0x4];
    sead::Matrix34f unk4; // 4
};

// 0x10 bytes, as far as is known
struct S_002F5090_
{
    u8 unk0[0x8];
    s32 unk8; // 8
    f32 unkC; // C
};

// 0x34 bytes, as far as is known
struct S_002F5110_
{
    u8 unk0[0x4];
    sead::Matrix34f unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_002F5110_C28
{
    u8 unk0[0x4];
};

// 0x10 bytes, as far as is known
struct S_002F5304_
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
};

// 0xc bytes, as far as is known
struct S_00359454_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// Makes the model tremble for half a second after a hit.
// 0x34 bytes, as far as is known
class EnemyMediumGanonShake
{
public:
    void start(sead::Vector3f* direction); // 00359454
    void reset(); // 00359590
    void update(); // 003595D4

    sead::Vector3f mSpring; // 0
    sead::Vector3f mOffset; // C
    sead::Vector3f mVelocity; // 18
    s32 mAngle; // 24
    Timer mTimer; // 28
};

// 0x28 bytes, as far as is known
struct S_00548CB4_40C
{
    u8 unk0[0x24];
    S_00548CB4_40C_24* unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_00548CB4_40C_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0xc bytes, as far as is known
struct S_0039D398
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0039D398_
{
    s32 unk0; // 0
};

// 0x15c bytes, as far as is known
struct S_0039D434_4D4
{
    u8 unk0[0x158];
    f32 unk158; // 158
};

// 0x401c bytes, as far as is known
struct S_003A40E4
{
    u8 unk0[0x4];
    S_003A40E4_4* unk4; // 4
    u8 unk8[0x10];
    S_0013C688 unk18; // 18
    S_003A40E4_20* unk20; // 20
    s32 unk24; // 24
    u8 unk28[0x4];
    s32 unk2C; // 2C
    s32 unk30; // 30
    u8 unk34[0x8];
    f32 unk3C; // 3C
    f32 unk40; // 40
    u8 unk44[0x3fd8];
};

// 0x3ec bytes, as far as is known
struct S_003A40E4_4
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0xc];
    s32 unk3E8; // 3E8
};

// 0x34 bytes, as far as is known
struct S_003A42B0
{
    u8 unk0[0x20];
    s32 unk20; // 20
    s32 unk24; // 24
    f32 unk28; // 28
    u8 unk2C[0x4];
    s32 unk30; // 30
};

// 0xc bytes, as far as is known
struct S_00548CC8_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001E8C64_E34
{
    S_001E8C64_E34_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002E7F48
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002E9730_B0C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002E8AA4_B0C
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_002EE65C_DB4_14
{
    u8 unk0[0x8];
    f32 unk8; // 8
    u8 unkC[0x4];
    f32 unk10; // 10
    f32 unk14; // 14
    u8 unk18[0x4];
    u8 unk1C; // 1C
    u8 unk1D[0x3];
};

// 0x4 bytes, as far as is known
struct S_002EE65C_B0C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0068B190__8
{
    MediumGanonSummon* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002F5110_C40
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002F5304_C40
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002F653C_B0C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00359454_28
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003A40E4_20
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_0068B190
{
    MediumGanonSummon* unk0; // 0
    u16 unk4; // 4
    u8 unk6[0x2];
};

// 0xc bytes, as far as is known
struct S_00548CC8
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

void killMediumFires(); // 0024BCD0
void spawnMediumGanonTrident(sead::Vector3f* position, s32* parentId); // 0039D398
void setMediumGanonBgm1st(); // 004102B0
void setMediumGanonBgm2nd(); // 004EAA5C
PulseColor* getDefaultPulseColor(); // 004FAF94
bool isMediumGanonFireObj(void* arg, Actor* actor); // 0058F8F0

extern s32 cActorId_ObjFlatLightArrow;
extern s32 cActorId_NpcHilda;
extern s32 cActorId_ObjMediumGanonTrident;
extern s32 cActorId_ObjMediumGanonBall;
extern s32 cActorId_ObjMediumGanonBallChild;
extern s32 cActorId_ObjMediumGanonFireObj;
extern f32 sSinCosTable[1024];
extern ActorMgr* sActorMgr;
extern PulseColor sDefaultPulseColor;
extern s32 sMediumGanonMaxLookAngle;
extern s32 sMediumGanonLookTurnSpeed;
extern s32 sMediumGanonFrontAngle;
extern s32 sMediumGanonFloatPhaseSpeed;
extern s32 sMediumGanonWallWalkPhaseSpeed;
extern s32 sMediumGanonPlayerAngleSpeed;
extern s32 sMediumGanonWaitAngleRange;
extern s32 sMediumGanonLastPlayerAngleSpeed;
extern s32 sMediumGanonLastWaitAngleRange;
extern s32 sMediumGanonWallAttackRange;
extern s32 sMediumGanonArmTwist;
extern s32 sMediumGanonShakeTurnSpeed;
extern s32 sMediumGanonRushEffectAngle;
extern s32 sMediumGanonAppear2ndCameraAngle;
extern s32 sMediumGanonDie2ndCameraAngle;
extern s32 sMediumGanonFlatTextureWidth;
extern s32 sMediumGanonFlatTextureHeight;
extern PlayerMgr* sPlayerMgr;
extern PadMgr* sPadMgr;
extern sead::SafeString sEnemyMediumGanonAnimNames[43];
extern sead::SafeString sEnemyMediumGanonFlatAnimNames[12];
extern sead::SafeString sEnemyMediumGanonMaterialAnimNames[4];
extern sead::Vector3f sMediumGanonCameraFocusOffset;
extern sead::Vector3f sMediumGanonBallOffset;
extern sead::Vector3f sMediumGanonBodyStart;
extern sead::Vector3f sMediumGanonBodyEnd;
extern sead::Vector3f sMediumGanonExtraSphereOffset;
extern sead::Vector3f sMediumGanonShadowParams[21];
extern sead::Vector3f sMediumGanonDie1stCameraOffset;
extern sead::Vector3f sMediumGanonAppear2ndCameraOffset;
extern sead::Vector3f sMediumGanonDie2ndCameraOffset;
extern EnemyParam sEnemyMediumGanonParam;
