#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// Moves the camera farther away as long as its flags allow it, in all rooms or only in its own.
// 0x410 bytes
class TagCameraAddDistance : public Actor
{
public:
    TagCameraAddDistance(ActorParam* param) : Actor(param) {}
    SEAD_RTTI_OVERRIDE(TagCameraAddDistance, Actor);
    ~TagCameraAddDistance(); // 0038F540
    virtual void calc(); // 0038F450 v1C
    virtual bool isInRange(); // 0038F538 v34
    void apply(); // 0038F454

    bool mIsOwnRoomOnly; // 40C
    u8 unk40D[0x3];
};
