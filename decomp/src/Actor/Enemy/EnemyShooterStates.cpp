#include "Actor/Enemy/EnemyShooterStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Enemy/EnemyShooter.hpp"
#include "Actor/Enemy/ObjJavelin.hpp"
#include "Actor/Object/ObjArrow.hpp"
#include "Collision/Collider.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void EnemyShooter::executeShoot()
{
    sead::Vector3f position;
    f32 x;
    if (!isAnimFrame(16.0f)) {
        if (isAnimFrame(62.0f)) {
            mIsWeaponVisible = true;
            mWeaponScale = 0.0f;
            mWeaponScaleSpeed = mSpeeds->mWeaponScaleSpeed;
            return;
        }
        if (isAnimEnd()) mStateMachine.change(9);
    } else {
        sead::Matrix34f* handMatrix = getHandMatrix();
        position.x = handMatrix->m[0][3];
        position.y = handMatrix->m[1][3];
        position.z = handMatrix->m[2][3];
        position.y = mPosition.y + 0.8f;
        ObjArrow::shoot(&position, mAngle, 1, mId, 0.15f, (s16)mProjectileModel);
        mIsWeaponVisible = false;
    }
}

void EnemyShooter::executeThrow()
{
    sead::Vector3f position;
    f32 x;
    if (!isAnimFrame(20.0f)) {
        if (isAnimFrame(42.0f)) {
            mIsWeaponVisible = true;
            mWeaponScale = 0.0f;
            mWeaponScaleSpeed = mSpeeds->mWeaponScaleSpeed;
            Collider* weaponCollider = mWeaponCollider;
            if (weaponCollider) weaponCollider->mIsEnabled = true;
            return;
        }
        if (isAnimEnd()) mStateMachine.change(9);
    } else {
        sead::Matrix34f* handMatrix = getHandMatrix();
        position.x = handMatrix->m[0][3];
        position.y = handMatrix->m[1][3];
        position.z = handMatrix->m[2][3];
        ActorBase* javelin = ObjJavelin::create(&position, mAngle, mId, mProjectileModel);
        if (javelin) {
            sead::Matrix34f* matrix34f = getHandMatrix();
            ((ObjJavelin*)javelin)->throwAt(Actor::getPlayerPosition(), matrix34f);
            Collider* weaponCollider2 = mWeaponCollider;
            mIsWeaponVisible = false;
            if (weaponCollider2) weaponCollider2->mIsEnabled = false;
        }
    }
}
