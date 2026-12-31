#pragma once

#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/MassYukaPeraState.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class Animator;
class CollisionBody;
class CollisionShape;
class MassYukaPera;
class MassYukaPeraUnit;

// One of the falling tiles.
// 0x28 bytes, as far as is known
class MassYukaPeraUnit
{
public:
    MassYukaPeraUnit(); // 0030200C

    ActorModel* mModel; // 0
    CollisionShape* mShape; // 4
    CollisionBody* mBody; // 8
    sead::Vector3f mPosition; // C
    s32 mAngle; // 18
    s32 mTimer; // 1C
    u16 mFlagNum; // 20
    MassYukaPeraState mState; // 22
    u8 mFlagKind; // 23
    u8 mIndex; // 24
    u8 unk25[0x3];
};

// Floor tiles that fall one after the other when their flag is on.
// 0x634 bytes, as far as is known
class MassYukaPera : public MassBase
{
public:
    MassYukaPera();
    SEAD_RTTI_OVERRIDE(MassYukaPera, MassBase);
    ~MassYukaPera(); // 0030211C
    virtual void init(); // 00301CB0 v14
    virtual void calc(); // 00302024 v1C
    virtual sead::SafeString getMaterialAnimName(); // 00549E80 v6C
    void createAnimators(); // 00301A48
    void fallUnit(MassYukaPeraUnit* unit); // 00301B90
    void createUnits(); // 00301CC8

    sead::Buffer<MassYukaPeraUnit> mUnits; // 61C
    Animator* mAnimators[4]; // 624
};

inline MassYukaPera::~MassYukaPera()
{

}
