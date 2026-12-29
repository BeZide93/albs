#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class AreaChangeBase;
class AreaChangeDelegate;
class CollisionBody;
class CollisionShape;
struct S_001514C8;
struct S_C_006C7E28_40C;
struct S_C_006C7E28_410;

// 0x1c bytes, as far as is known
struct S_C_006C7E28_40C
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x1c bytes, as far as is known
struct S_C_006C7E28_410
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_001514C8
{
    s32* unk0; // 0
};

// A box that takes the player somewhere else when touched.
// 0x424 bytes
class AreaChangeBase : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(AreaChangeBase, Actor);
    AreaChangeBase(ActorParam* param); // 001515F8
    ~AreaChangeBase(); // 00151784
    virtual void calc(); // 00151558 v1C
    virtual bool isInRange(); // 001514FC v34
    virtual void onPlayerTouch(); // 001514C4 v4C
    bool isBlocked(); // 001514C8

    CollisionBody* mBody; // 40C
    CollisionBody* mWallBody; // 410
    CollisionShape* mShape; // 414
    u16 mAttribute; // 418
    u8 unk41A[0x2];
    AreaChangeDelegate* mChangeDelegate; // 41C
    bool mIsEnabled; // 420
    u8 unk421[0x3];
};

inline AreaChangeBase::~AreaChangeBase()
{

}
