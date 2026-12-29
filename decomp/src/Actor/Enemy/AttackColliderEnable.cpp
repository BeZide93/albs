#include "Actor/Enemy/AttackCollider.hpp"
#include "Collision/Collider.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void AttackCollider::enable(sead::Vector3f* position, sead::Vector3f* scale, s32 angleY, s32 angleX)
{
    Collider* collider = mCollider;
    if (!collider) return;
    collider->mIsEnabled = true;
    setTransform(position, scale, angleY, angleX);
}
