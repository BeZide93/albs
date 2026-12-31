#include "Collision/WallTracerShapeDelegate.hpp"

#include "Collision/CollisionShape.hpp"
#include "Collision/WallTracerPolygons.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void WallTracerShapeDelegate::invoke(CollisionShape* shape, s32* ownerId)
{
    WallTracer* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return;
        }
        pcall<void>(owner, (void*)mFunction, (s32)shape, (s32)ownerId);
    }
}
