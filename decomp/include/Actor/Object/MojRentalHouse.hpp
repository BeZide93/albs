#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;

// The house next to Link's: Ravio's shop once its flag is on.
// 0x414 bytes
class MojRentalHouse : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(MojRentalHouse, Actor);
    MojRentalHouse(ActorParam* param); // 0027E0C8
    ~MojRentalHouse(); // 0027E7E0

    ActorModel* mModel; // 40C
    CollisionBody* mCollisionBody; // 410
};
