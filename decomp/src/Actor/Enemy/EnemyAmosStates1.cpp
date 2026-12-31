#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/EnemyAmos.hpp"
#include "Actor/Enemy/EnemyAmosParts.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Types.hpp"

void EnemyAmos::executeChase()
{
    s32 actorId = getActorId();
    if (actorId == cActorId_EnemyFireGimos && isMaterialAnimEnd()) {
        s32 mesh = mModel->findMesh("Gimos2");
        mModel->setMeshVisible(false, mesh);
    }
    if (mModelVelocityY <= 0.0f) mGravity = 0.1f;
    f32 hopScaleRate = getHopScaleRate();
    f32 scale = 1.0f + (mModelY - mStartHeight) * hopScaleRate;
    mScale = scale;
    if (scale < 1.0f) mScale = 1.0f;
    if (!(mModelY <= mPosition.y) || !isOnGround() || (s32)mStateMachine.mTimer <= 0) {
        if ((u16)mArgs[1] != 2 && isPlayerOutOfRange(0.0f)) {
            if (!(mModelY <= mPosition.y) || !isOnGround()) {
                mStateMachine.change(cState_Fall);
                return;
            }
            mStateMachine.change(cState_Wait);
        }
    } else {
        mStateMachine.change(cState_Store);
    }
}

void EnemyAmos::executeFixed()
{
    if (!mIsHitByFire) return;
    mStateMachine.change(cState_Melt);
}

void EnemyAmos::executeStore()
{
    s32 actorId = getActorId();
    if (actorId == cActorId_EnemyFireGimos && isMaterialAnimEnd()) {
        s32 mesh = mModel->findMesh("Gimos2");
        mModel->setMeshVisible(false, mesh);
    }
    if (isAnimEnd()) {
        if ((u16)mArgs[1] == 2 || !isPlayerOutOfRange(0.0f)) {
            if ((s32)mStateMachine.mTimer > 0) mStateMachine.change(cState_Chase);
        } else {
            mStateMachine.change(cState_Wait);
        }
    }
}
