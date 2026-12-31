#pragma once

#include "Types.hpp"

class CollisionShape;
class WallTracer;

// Passes the simple shapes near the wall on to a WallTracer.
// 0x10 bytes, as far as is known
class WallTracerShapeDelegate
{
public:
    WallTracerShapeDelegate() {}
    WallTracerShapeDelegate(WallTracer* owner, void (WallTracer::*function)(CollisionShape*, s32*)) : mOwner(owner) { (void (WallTracer::*&)(CollisionShape*, s32*))mFunction = function; }
    virtual void invoke(CollisionShape* shape, s32* ownerId); // 0068BDDC v00

    WallTracer* mOwner; // 4
    s32 mFunction[2]; // 8
};
