#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Types.hpp"

void ColliderAttr::set(HitAttr* hitAttr)
{
    mDamage = hitAttr->mAttack;
    mAttackDirection.x = 0.0f;
    mAttackDirection.y = 0.0f;
    mAttackDirection.z = 0.0f;
    mHitKind = (HitKind)(u16)hitAttr->mWeapon;
    mElement = (u16)hitAttr->mDamageAttr;
    mDamageKind = (u16)hitAttr->mDamage;
    unk14 = 1.0f;
}
