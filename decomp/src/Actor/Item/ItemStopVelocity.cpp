#include "Actor/Item/ItemStopVelocity.hpp"

#include "Math/Vector.hpp"
#include "System/StaticInitializersMessageProject.hpp"

// The velocity of an item that lies still: just enough downward to keep touching the ground.
sead::Vector3f* getItemStopVelocity()
{
    return &sItemStopVelocity;
}
