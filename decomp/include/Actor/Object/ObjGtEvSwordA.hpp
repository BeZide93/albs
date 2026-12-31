#pragma once

#include "Actor/InteractActorTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorModel;
class ActorParam;
class Shadow;

// The blacksmith's sword that the player picks up to take it to the captain.
// 0x480 bytes
class ObjGtEvSwordA : public InteractActor
{
public:
    SEAD_RTTI_OVERRIDE(ObjGtEvSwordA, InteractActor);
    ObjGtEvSwordA(ActorParam* param); // 00248D40
    ~ObjGtEvSwordA(); // 00248E20
    virtual s32 getAction(ActionInfo* info); // 005367D4 v4C
    virtual s32 startAction(ActionInfo* info); // 00248CFC v50

    ActorModel* mModel; // 478
    Shadow* mShadow; // 47C
};
