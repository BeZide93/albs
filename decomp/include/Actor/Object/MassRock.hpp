#pragma once

#include "Actor/Object/MassBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorParam;
class MassBlock;
class MassRock;
class MassRockUnit;
struct S_004D4AC0_480;
struct S_004D4AC0_60C;
struct S_004D4AC0_628;
struct S_004D4AC0_630;
struct S_004D55FC_;
struct S_004D5810_28;
namespace sead { class BoundBox3f; }

// 0x4 bytes, as far as is known
struct S_004D4AC0_60C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_004D4AC0_630
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_004D4AC0_628
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_004D55FC_
{
    s32 unk0; // 0
};

// Placement of one block of a mass actor.
// 0x38 bytes, as far as is known
class MassBlock
{
public:
    bool isFlagOn(s32 index); // 00539A74
    bool isFlagOn(s32 num, s32 kind); // 00539A98
    void setFlag(s32 index, bool isOn); // 00539AA8

    u8 unk0[0x4];
    sead::Vector3f mPosition; // 4
    sead::Vector3f mScale; // 10
    s32 mAngleX; // 1C
    s32 mAngleY; // 20
    s32 mAngleZ; // 24
    u16 mArgs[4]; // 28
    u8 mFlagKinds[2]; // 30
    u16 mFlagNums[2]; // 32
    u8 unk36[0x2];
};

// 0x4 bytes, as far as is known
struct S_004D4AC0_480
{
    MassBlock* unk0; // 0
};

// 0x64 bytes, as far as is known
struct S_004D5810_28
{
    u8 unk0[0x4];
    sead::Vector3f unk4; // 4
    u8 unk10[0x44];
    u16 unk54; // 54
    u8 unk56[0x2];
    f32 unk58; // 58
    u8 unk5C[0x4];
    f32 unk60; // 60
};

// 0x634 bytes
class MassRock : public MassBase
{
public:
    MassRock(ActorParam* param) : MassBase(param), mShapeOffsetY(0.5f) {}
    SEAD_RTTI_OVERRIDE(MassRock, MassBase);
    ~MassRock(); // 004D6A6C
    virtual void calc(); // 004D5FD4 v1C
    virtual s32 getAction(ActionInfo* info); // 00585588 v4C
    virtual s32 startAction(ActionInfo* info); // 004D4764 v50
    bool hasRockIn(sead::BoundBox3f* box); // 004D468C
    void getStandPosition(sead::Vector3f* position, s32* angle, s32 index); // 0058571C
    void chooseRupeeRocks(); // 004D4AC0
    void createUnits(); // 004D4CDC
    void createHoleModels(); // 004D548C

    f32 mShapeOffsetY; // 61C
    sead::Buffer<MassRockUnit> mUnits; // 620
    sead::PtrArrayImpl mHoleModels; // 628
};

extern s32 cActorId_ObjKinSta;
extern s32 cActorId_MassRock;
extern s32 cActorId_MassRockL;
extern s32 cActorId_MassRockSDark;
extern s32 cActorId_MassRockLDark;
extern u8 data_006E8A20[];
extern u8 data_006F7B6C[];
