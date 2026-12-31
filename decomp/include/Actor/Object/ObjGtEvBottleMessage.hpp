#pragma once

#include "Actor/InteractActorTypes.hpp"
#include "Collision/CollisionBody.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorModel;
class ActorParam;
class CollisionShape;
class Shadow;

// The message in a bottle, which the player picks up.
// 0x4cc bytes
class ObjGtEvBottleMessage : public InteractActor
{
public:
    SEAD_RTTI_OVERRIDE(ObjGtEvBottleMessage, InteractActor);
    ObjGtEvBottleMessage(ActorParam* param); // 0038923C
    ~ObjGtEvBottleMessage(); // 003893A0
    virtual void calc(); // 003891FC v1C
    virtual s32 getAction(ActionInfo* info); // 0055B02C v4C
    virtual s32 startAction(ActionInfo* info); // 003891E0 v50

    ActorModel* mModel; // 478
    Shadow* mShadow; // 47C
    CollisionShape* mShape; // 480
    CollisionBody mBody; // 484
};
