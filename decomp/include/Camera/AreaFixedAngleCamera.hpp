#pragma once

#include "Actor/Actor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class CollisionShape;

// 0x41c bytes
class AreaFixedAngleCamera : public Actor
{
public:
    AreaFixedAngleCamera(ActorParam* param) : Actor(param), unk40C(0), mAngleX(0) {}
    SEAD_RTTI_OVERRIDE(AreaFixedAngleCamera, Actor);
    ~AreaFixedAngleCamera(); // 0037DB9C
    virtual void calc(); // 0037DB88 v1C
    virtual bool isInRange(); // 0037DB84 v34
    bool getCamera(s32* outAngleX, f32* outDistance, sead::Vector3f* playerPosition, s32 wallAngle); // 00559C64

    u8 unk40C; // 40C
    u8 unk40D[0x3];
    CollisionShape* mShape; // 410
    s32 mAngleX; // 414
    f32 mDistance; // 418
};
