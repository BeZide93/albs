#include "Actor/Enemy/EnemySoldierBombThrow.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/EnemyJointModel.hpp"
#include "Actor/Enemy/EnemySoldierBomb.hpp"
#include "Actor/Object/ObjBombBaseParts.hpp"
#include "Effect/Emitter.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/Vector.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Random.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void EnemySoldierBomb::executeThrow()
{
    s32 frame = mStateMachine.mTimer;
    if (frame == 14) {
        sead::Matrix34f handMatrix;
        nn::math::MTX34Copy(&handMatrix, &mModel->mSkeletonState->mMatrices[mHandJoint]);
        sead::Vector3f position;
        position.x = handMatrix.m[0][3];
        position.y = handMatrix.m[1][3] + 0.1f;
        position.z = handMatrix.m[2][3];
        sead::Vector3f toPlayer;
        toPlayer.setSub(*Actor::getPlayerPosition(), position);

        // beside the player, on the side that is nearer to its own angle
        s32 playerAngle = angleOf(toPlayer);
        s32 spread = (u32)getRandomAverage(getRandom(), 178956976.0f);
        s32 difference = playerAngle - mAngle;
        s32 throwAngle = mAngle - spread;
        if ((u32)absAngle(&difference) >= 0x2222222) {
            s32 left = playerAngle - (mAngle - spread);
            s32 right = playerAngle - (mAngle + spread);
            u32 leftDistance = absAngle(&left);
            if ((u32)absAngle(&right) <= leftDistance) throwAngle = mAngle + spread;
        }

        f32 distance = __builtin_sqrtf(toPlayer.x * toPlayer.x + toPlayer.z * toPlayer.z);
        distance += getRandomAverage(getRandom(), 0.7f) - 0.35f;
        if (mPosition.y - Actor::getPlayerPosition()->y > 1.0f) distance *= 0.9f;
        spawnBomb(&position, throwAngle, 3, mId, distance);
    }
    if (frame >= 14 && frame < 40) {
        mBomb->mModel->setVisible(false);
    } else if (frame >= 40) {
        mBombTimer.start(5);
        mBomb->mModel->setVisible(true);
        if (isAnimEnd()) mStateMachine.change(cState_Wait);
    }
}
