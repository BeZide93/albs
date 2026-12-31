#pragma once

#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/MassBlockColorState.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;
class CollisionShape;
class MassBlockColorBase;
class MassBlockColorUnit;
struct S_C_006E372C_630;
struct S_C_006E372C_640;
struct S_C_006E372C_640_8;

// 0x4 bytes, as far as is known
struct S_C_006E372C_630
{
    u8 unk0[0x4];
};

// 0x18 bytes, as far as is known
struct S_C_006E372C_640
{
    S_C_006E372C_640* unk0; // 0
    s32 unk4; // 4
    S_C_006E372C_640_8* unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
};

// 0x18 bytes, as far as is known
class MassBlockColorUnit
{
public:
    MassBlockColorUnit(); // 0035A070

    ActorModel* mModel; // 0
    CollisionShape* mShape; // 4
    CollisionBody* mCollisionBody; // 8
    sead::Vector3f mPosition; // C
};

// 0x45 bytes, as far as is known
struct S_C_006E372C_640_8
{
    u8 unk0[0x44];
    u8 unk44; // 44
};

// Colored blocks that sink into the floor and rise again when their flag changes.
// 0x648 bytes, as far as is known
class MassBlockColorBase : public MassBase
{
public:
    MassBlockColorBase(ActorParam* param) : MassBase(param) {}
    SEAD_RTTI_OVERRIDE(MassBlockColorBase, MassBase);
    ~MassBlockColorBase(); // 0035A084
    virtual void postCalc(s32 result); // 00359958 v20
    void updateBlocks(); // 00359978
    void createUnits(); // 00359D98
    void setColorRate(f32 rate); // 00359F80

    f32 mHalfHeight; // 61C
    f32 mOffsetY; // 620
    f32 mPrevOffsetY; // 624
    f32 mMoveSpeed; // 628
    f32 mRatePerFrame; // 62C
    s32 mMoveFrames; // 630
    s32 mColorMaterial; // 634
    MassBlockColorState mState; // 638
    u8 unk639[0x3];
    sead::Buffer<MassBlockColorUnit> mUnits; // 63C
    bool mIsInverted; // 644
    bool mIsLiftingPlayer; // 645
    u8 unk646[0x2];
};

inline MassBlockColorBase::~MassBlockColorBase()
{

}
