#pragma once

#include "Actor/Actor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// Lights up what a TagCameraFocus shows.
// 0x41c bytes
class TagLightFocus : public Actor
{
public:
    TagLightFocus(ActorParam* param) : Actor(param), mIsOn(false) {}
    SEAD_RTTI_OVERRIDE(TagLightFocus, Actor);
    ~TagLightFocus(); // 0025D848
    virtual void calc(); // 0025D7DC v1C
    virtual bool isInRange(); // 0025D7D4 v34
    void setPlace(sead::Vector3f* position, s32 angle); // 0025D764

    sead::Vector3f mLightPosition; // 40C
    bool mIsOn; // 418
    u8 unk419[0x3];
};
