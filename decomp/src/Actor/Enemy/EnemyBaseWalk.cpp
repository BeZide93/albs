#include "Actor/Enemy/EnemyBase.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Turns toward the target and walks once it lies ahead and is farther than one step.
void EnemyBase::walkTo(sead::Vector3f* target, s32 maxTurn, f32 speed, f32 turnRate)
{
    sead::Vector3f direction;
    f32 sin;
    s32 cos[2];
    f32 x;
    sinCos(&sin, (f32*)cos, mAngle);
    f32 sin2 = sin;
    f32 x5 = field<f32>(cos, 0x0);
    mForward.x = sin2;
    mForward.z = x5;
    mForward.y = 0.0f;
    mSide.x = x5;
    mSide.y = 0.0f;
    mSide.z = -sin2;
    direction.setSub(*target, mPosition);
    direction.y = 0.0f;
    f32 distance = direction.normalize();
    f32 facing = direction.x * mForward.x + direction.y * mForward.y + direction.z * mForward.z;
    chaseRate(&mAngle, angleOf(direction), 0, maxTurn, turnRate);
    if (speed < distance && facing > 0.0f) mVelocity.setMul(direction, speed);
}
