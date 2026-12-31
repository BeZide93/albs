#pragma once

#include "Actor/Actor.hpp"
#include "Collision/Collider.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorParam;
class CollisionShape;

// Actor that the player can do something with by pressing A: open, lift, read, talk to.
// 0x478 bytes, as far as is known
class InteractActor : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(InteractActor, Actor);
    InteractActor(ActorParam* param); // 00324A30
    ~InteractActor(); // 00324A9C
    virtual bool isInRange(); // 00324A1C v34
    virtual s32 getAction(ActionInfo* info); // 0054D778 v4C
    virtual s32 startAction(ActionInfo* info); // 0032495C v50
    s32 moveWithCollision(sead::Vector3f* offset, s32 codeMask, f32 radius); // 0014F84C
    s32 moveWithCollision(sead::Vector3f* position, sead::Vector3f* offset, s32 codeMask, f32 radius); // 0014F85C
    void registerInteractCollider(); // 00324964
    void removeInteractCollider(); // 003249B4
    void createInteractShape(s32 index); // 003249E0

    CollisionShape* mInteractShape; // 40C
    Collider mInteractCollider; // 410
    bool mIsInteractRegistered; // 474
    u8 unk475; // 475
    bool mIsTalkRequested; // 476
    u8 unk477; // 477
};

inline InteractActor::~InteractActor()
{

}
