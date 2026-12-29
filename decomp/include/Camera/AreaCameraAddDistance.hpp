#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;
class CollisionShape;

// Moves the camera farther away while the player is in the area, more so toward one side of it if asked to.
// 0x410 bytes
class AreaCameraAddDistance : public Actor
{
public:
    AreaCameraAddDistance(ActorParam* param) : Actor(param) {}
    SEAD_RTTI_OVERRIDE(AreaCameraAddDistance, Actor);
    ~AreaCameraAddDistance(); // 00393840
    virtual void calc(); // 00393644 v1C
    virtual bool isInRange(); // 00393838 v34
    void apply(); // 00393648

    CollisionShape* mShape; // 40C
};
