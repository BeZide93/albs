#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

class ClipTriangle;
class WallPolygon;

// The polygons that a search for walls finds: 256 of each kind, shared by all searches.
// 0x34 bytes, as far as is known
class WallTracerWork
{
public:
    sead::PtrArray<WallPolygon> mPolygons; // 0
    WallPolygon* mFreePolygons; // C
    void* mPolygonWork; // 10
    sead::PtrArray<WallPolygon> mBodyPolygons; // 14
    WallPolygon* mFreeBodyPolygons; // 20
    void* mBodyPolygonWork; // 24
    s32 mClipTriangleNum; // 28
    s32 mClipTriangleMax; // 2C
    ClipTriangle* mClipTriangles; // 30
};
