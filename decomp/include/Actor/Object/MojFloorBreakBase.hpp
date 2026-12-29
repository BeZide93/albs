#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojFloorBreakDelegate.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class MojFloorBreakBase;
struct S_00333F40_2C;

// 0x2 bytes, as far as is known
struct S_00333F40_2C
{
    u8 unk0[0x1];
    s8 unk1; // 1
};

// A floor that a hammer, a bomb or the player who hits it from below breaks for good.
// 0x438 bytes
class MojFloorBreakBase : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(MojFloorBreakBase, Actor);
    MojFloorBreakBase(ActorParam* param, bool hasBrokenBody); // 00334104
    ~MojFloorBreakBase(); // 00334444
    virtual void calc(); // 003340AC v1C
    virtual void postCalc(s32 result); // 00333E6C v20
    bool onHit(ContactInfo* contact); // 00333F40
    void breakFloor(); // 00334024
    void requestBreak(); // 00334010

    ActorModel* mModel; // 40C
    CollisionBody* mFloorBody; // 410
    CollisionBody* mBrokenBody; // 414
    CollisionShape* mFloorShape; // 418
    CollisionShape* mHitShape; // 41C
    CollisionShape* mBrokenShape; // 420
    bool mIsBroken; // 424
    bool mHasBrokenBody; // 425
    u8 unk426[0x2];
    MojFloorBreakDelegate mHitDelegate; // 428
};

inline MojFloorBreakBase::~MojFloorBreakBase()
{

}
