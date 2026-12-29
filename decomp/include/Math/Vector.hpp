// Vectors, and values that move toward a target step by step.
#pragma once

#include "Types.hpp"

namespace sead {

struct Vector2f {
    f32 x, y;
};

struct Vector3f {
    f32 x, y, z;

    void setAdd(const Vector3f& a, const Vector3f& b);
    void setSub(const Vector3f& a, const Vector3f& b);
    void setMul(const Vector3f& a, f32 scale);
    void setDiv(const Vector3f& a, f32 divisor);
    // a * scale + b
    void setMulAdd(f32 scale, const Vector3f& a, const Vector3f& b);
    // Makes it one long; returns how long it was.
    f32 normalize();

    static const Vector3f zero;
    static Vector3f ex;
    static Vector3f ey;
    static Vector3f ez;
    static Vector3f ones;
};

struct Quatf {
    f32 x, y, z, w;
};

struct Matrix34f {
    f32 m[3][4];
};

} // namespace sead

// Moves a value toward a target by no more than step; true once it is there.
bool chase(f32* value, f32 target, f32 step);
// The same for a whole number, INT_MIN as the step being "at once".
bool chase(s32* value, s32 target, s32 step);
// By a part of what is left, but no less than min and no more than max.
bool chaseRate(f32* value, f32 target, f32 rate, f32 min, f32 max);
bool chaseRate(s32* value, s32 target, s32 min, s32 max, f32 rate);
void approach(s32* value, s32 target, f32 rate);
// So that it is there after some frames.
void approachIn(s32* value, s32 target, s32 frames);
// Falls: gravity comes off the speed, which goes no lower than -0.2 if it is limited.
void applyGravity(f32* speed, bool limited, f32 gravity);
// The angle of a direction on the ground; a full turn is 1 << 32.
s32 angleOf(const sead::Vector3f& direction);
