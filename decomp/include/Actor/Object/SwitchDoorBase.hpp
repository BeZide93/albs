#pragma once

#include "Actor/Object/DoorBase.hpp"
#include "Actor/Object/SwitchDoorBaseDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorParam;
class CollisionShape;

// Base of the doors and walls that a flag of the room opens.
// 0x4c0 bytes, as far as is known
class SwitchDoorBase : public DoorBase
{
public:
    SEAD_RTTI_OVERRIDE(SwitchDoorBase, DoorBase);
    SwitchDoorBase(ActorParam* param); // 002E0274
    ~SwitchDoorBase(); // 002E0430
    virtual s32 getAction(ActionInfo* info); // 00547B9C v4C
    virtual s32 startAction(ActionInfo* info); // 002E01F0 v50
    bool requestEvent(u16 frames); // 001E4044
    void updateAnims(); // 001E410C
    s32 func_002E01C4(); // 002E01C4
    void updateCollisionBody(); // 002E01FC
    void requestOpen(); // 002E0268
    void placePushShape(f32 offsetZ); // 002E021C

    f32 mHalfSizeY; // 498
    CollisionShape* mPushShape; // 49C
    SwitchDoorBaseDelegate mPushDelegate; // 4A0
    sead::Vector3f mPushVelocity; // 4B0
    bool mIsFollower; // 4BC
    bool mIsOpenRequested; // 4BD
    u8 unk4BE[0x2];
};

inline SwitchDoorBase::~SwitchDoorBase()
{

}
