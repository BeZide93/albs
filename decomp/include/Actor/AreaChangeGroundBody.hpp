#pragma once

#include "Collision/CollisionBody.hpp"

class CollisionShapeSphere;
class SphereSweepQuery;
namespace sead { class BoundBox3f; }

// The ground before a door or on stairs: only what is above its top can stand on it.
// 0x48 bytes, as far as is known
class AreaChangeGroundBody : public CollisionBody
{
public:
    AreaChangeGroundBody() : CollisionBody() {}
    ~AreaChangeGroundBody(); // 004EDD00
    virtual bool checkSphere(sead::BoundBox3f* correction, SphereSweepQuery* query, CollisionShapeSphere* sphere); // 00533644 v08

};
