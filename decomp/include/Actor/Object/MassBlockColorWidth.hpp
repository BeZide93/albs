#pragma once

#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/MassBlockColorWidthState.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;
class CollisionShape;
class MassBlockColorWidth;
class MassBlockColorWidthUnit;
struct S_003AC504;
struct S_C_006E8BA4_62C;
struct S_C_006E8BA4_63C;
struct S_C_006E8BA4_63C_8;

// 0x41 bytes, as far as is known
struct S_003AC504
{
    u8 unk0[0x40];
    u8 unk40; // 40
};

// 0x4 bytes, as far as is known
struct S_C_006E8BA4_62C
{
    u8 unk0[0x4];
};

// 0x45 bytes, as far as is known
struct S_C_006E8BA4_63C_8
{
    u8 unk0[0x44];
    u8 unk44; // 44
};

// 0x20 bytes, as far as is known
struct S_C_006E8BA4_63C
{
    s32 unk0; // 0
    s32 unk4; // 4
    S_C_006E8BA4_63C_8* unk8; // 8
    sead::SafeString* unkC; // C
    sead::SafeString* unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
};

// Colored blocks that slide sideways into a wall and out again when their flag changes.
// 0x644 bytes, as far as is known
class MassBlockColorWidth : public MassBase
{
public:
    MassBlockColorWidth(ActorParam* param) : MassBase(param) {}
    SEAD_RTTI_OVERRIDE(MassBlockColorWidth, MassBase);
    ~MassBlockColorWidth(); // 003ACBB8
    virtual void postCalc(s32 result); // 003AC4E4 v20
    void updateUnits(); // 003AC504
    void createUnits(); // 003AC86C
    void setAlpha(f32 alpha); // 003ACAB4

    f32 mHalfHeight; // 61C
    f32 mOffset; // 620
    f32 mMoveSpeed; // 624
    f32 mAlphaRate; // 628
    s32 mMoveFrames; // 62C
    s32 mMaterial; // 630
    MassBlockColorWidthState mState; // 634
    u8 unk635[0x3];
    sead::Buffer<MassBlockColorWidthUnit> mUnits; // 638
    bool mIsInverted; // 640
    u8 unk641[0x3];
};

// 0x20 bytes, as far as is known
class MassBlockColorWidthUnit
{
public:
    MassBlockColorWidthUnit(); // 003ACBA4

    ActorModel* mModel; // 0
    CollisionShape* mShape; // 4
    CollisionBody* mCollisionBody; // 8
    sead::Vector3f mPosition; // C
    f32 mSin; // 18
    f32 mCos; // 1C
};

inline MassBlockColorWidth::~MassBlockColorWidth()
{

}
