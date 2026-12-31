#pragma once

#include "Actor/Actor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class CollisionShape;

// 0x420 bytes
class AreaCameraOffset : public Actor
{
public:
    AreaCameraOffset();
    SEAD_RTTI_OVERRIDE(AreaCameraOffset, Actor);
    ~AreaCameraOffset(); // 002E04C8
    virtual void calc(); // 002E0468 v1C
    virtual bool isInRange(); // 002E0464 v34
    bool getOffset(sead::Vector3f* outOffset, sead::Vector3f* position); // 00547D48

    bool mIsActive; // 40C
    u8 unk40D[0x3];
    CollisionShape* mShape; // 410
    sead::Vector3f mOffset; // 414
};
