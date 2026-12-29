#include "Actor/Enemy/EnemyPametWalk.hpp"

#include "Actor/Enemy/EnemyPamet.hpp"
#include "Collision/CollisionShape.hpp"
#include "Types.hpp"

void EnemyPamet::enterWalk()
{
    mWalkStep = 0;
    playAnim(0, -1, 0);
    mEnemyFlags |= 128;
    setShapeAttribute(mBodyShape, 5, 0, 1);
    setShapeAttribute(mBody2Shape, 5, 0, 1);
}

void setShapeAttribute(CollisionShape* shape, s32 material, s32 code, s32 a3)
{
    if (!shape) return;
    shape->mAttribute = 0x7E0 & material << 5 | code & 0x1F;
    if (a3 != 0) shape->mFlags &= ~0x1F00;
}

f32 getMaxFallSpeed()
{
    return 0.2f;
}
