#include "Math/Spring.hpp"

#include "Types.hpp"

void Spring::update(f32 target, f32 rate, f32 damping)
{
    f32 value = mValue;
    f32 x = mVelocity + (target - value) * rate;
    mValue = value + x;
    mVelocity = x * damping;
}

void Spring::reset(f32 value)
{
    mValue = value;
    mVelocity = 0.0f;
}

Spring::Spring()
{
    mValue = 0.0f;
    mVelocity = 0.0f;
}
