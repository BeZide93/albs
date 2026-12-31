#pragma once

#include "Types.hpp"

class KclShape;
class WallTracer;

// Passes the triangles near the wall on to a WallTracer.
// 0x10 bytes, as far as is known
class WallTracerPolygonDelegate
{
public:
    WallTracerPolygonDelegate() {}
    WallTracerPolygonDelegate(WallTracer* owner, void (WallTracer::*function)(KclShape*)) : mOwner(owner) { (void (WallTracer::*&)(KclShape*))mFunction = function; }
    virtual void invoke(KclShape* shape); // 0068B4AC v00

    WallTracer* mOwner; // 4
    s32 mFunction[2]; // 8
};
