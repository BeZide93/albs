#pragma once

#include "Collision/SweepQuery.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class ContactQuery;

// What a moving sphere is checked with.
// 0x3c bytes, as far as is known
class SphereSweepQuery : public SweepQuery
{
public:
    SphereSweepQuery(ContactQuery* query) : SweepQuery(query), mRadius(0.0f), mOrigin(sead::Vector3f::zero) {}
    f32 mRadius; // 2C
    sead::Vector3f mOrigin; // 30
};
