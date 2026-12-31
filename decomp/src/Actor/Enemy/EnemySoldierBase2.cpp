#include "Actor/Enemy/EnemySoldierBase2.hpp"

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemySoldierBase.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Types.hpp"

void createEnemySoldierAnims(EnemyBase* enemy, u16 num)
{
    enemy->createAnim(num);
    for (s32 i = 0; i < 0xD; i++) {
        enemy->addAnim(i, sEnemySoldierAnimNames[i]);
        enemy->bindAnim(i, enemy->mModel);
    }
}

void EnemySoldierBase::walkToward(sead::Vector3f* target, s32 maxTurn, f32 speed)
{
    s32 turnedAngle;
    s32 angle = mAngle;
    walkTo(target, maxTurn, speed, 0.1f);
    if (mJointCallback.mAngle != 0) {
        turnedAngle = mAngle - angle;
        s32 turnSpeed = absAngle(&turnedAngle);
        if (turnSpeed < 0xB60B60) turnSpeed = 0xB60B60;
        chaseRate(&mJointCallback.mAngle, 0, 0xB60B60, turnSpeed, 1.0f);
    }
}
