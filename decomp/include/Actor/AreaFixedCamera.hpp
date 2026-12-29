#pragma once

#include "Actor/Actor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class AreaFixedCamera;
class CollisionShape;
struct S_AreaFixedCamera_420;
struct S_AreaFixedCamera_424;

// 0x4 bytes, as far as is known
struct S_AreaFixedCamera_420
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_AreaFixedCamera_424
{
    s32 unk0; // 0
};

// While the player is inside, the camera stands at a fixed place, or at a fixed distance from one of the actors it is linked to.
// 0x428 bytes
class AreaFixedCamera : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(AreaFixedCamera, Actor);
    AreaFixedCamera(ActorParam* param); // 0029EEB8
    ~AreaFixedCamera(); // 0029F0D0
    virtual void calc(); // 0029EEA4 v1C
    virtual bool isInRange(); // 0029EEA0 v34
    bool getCamera(sead::Vector3f* outPosition, bool* outIsOnActor, sead::Vector3f* outActorPosition, sead::Vector3f* playerPosition, s32 wallAngle); // 00541C38

    bool mHasCalculated; // 40C
    u8 unk40D[0x3];
    CollisionShape* mShape; // 410
    sead::Vector3f mCameraPosition; // 414
    s32 mActorNum; // 420
    s32* mActorPlacementIds; // 424
};
