#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class ActorBase;

// Filter for ActorTable::findNextIf: an actor of one kind that is close enough to a position.
// 0x18 bytes, as far as is known
class NearActorFinder
{
public:
    virtual bool isNear(ActorBase* actor); // 003AAA34 v00

    s32 mActorId; // 4
    sead::Vector3f mPosition; // 8
    f32 mRadius; // 14
};
