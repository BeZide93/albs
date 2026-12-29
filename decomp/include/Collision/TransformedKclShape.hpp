#pragma once

#include "Collision/CollisionTriangle.hpp"
#include "Collision/KclShape.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class SphereSweepQuery;
class SweepQuery;
class TransformedKclShape;
namespace sead { class BoundBox3f; }

// 0x18 bytes, as far as is known
class sead::BoundBox3f
{
public:
    void merge(sead::Vector3f* point); // 0068B200
    void set(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1); // 0068B2DC
    void setAround(sead::Vector3f* center, f32 sizeX, f32 sizeY, f32 sizeZ); // 0068B294

    sead::Vector3f mMin; // 0
    sead::Vector3f mMax; // C
};

// The triangles of a KCL file, for things that turn or grow: what is checked against them is turned back first.
// 0x550 bytes, as far as is known
class TransformedKclShape : public KclShape
{
public:
    SEAD_RTTI_OVERRIDE(TransformedKclShape, KclShape);
    virtual void updateBounds(); // 0043422C v10
    virtual bool checkSphere(sead::BoundBox3f* correction, SphereSweepQuery* query); // 00433D60 v14
    virtual bool checkLine(sead::BoundBox3f* correction, SweepQuery* query); // 00434558 v18
    void toLocalPosition(sead::Vector3f* out, sead::Vector3f* position); // 004342CC
    void toLocalLength(f32* out, f32 length); // 00434418

    CollisionModel mModel; // 4A4
};
