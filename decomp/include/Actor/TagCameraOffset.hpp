#pragma once

#include "Actor/Actor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// 0x41c bytes
class TagCameraOffset : public Actor
{
public:
    TagCameraOffset(ActorParam* param) : Actor(param), mIsActive(false) {}
    SEAD_RTTI_OVERRIDE(TagCameraOffset, Actor);
    ~TagCameraOffset(); // 002DF638
    virtual void calc(); // 002DF5E0 v1C
    virtual bool isInRange(); // 002DF5D8 v34
    s32 getRoom(); // 0054729C

    bool mIsActive; // 40C
    u8 unk40D[0x3];
    sead::Vector3f mOffset; // 410
};
