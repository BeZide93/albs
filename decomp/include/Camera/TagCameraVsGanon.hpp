#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// The camera of the final battle: the player's camera takes this place into account.
// 0x410 bytes
class TagCameraVsGanon : public Actor
{
public:
    TagCameraVsGanon(ActorParam* param) : Actor(param), mKeepsWallView(false) {}
    SEAD_RTTI_OVERRIDE(TagCameraVsGanon, Actor);
    ~TagCameraVsGanon(); // 003232C8
    virtual void calc(); // 003232A8 v1C

    s16 mIndex; // 40C
    bool mKeepsWallView; // 40E
    u8 unk40F[0x1];
};
