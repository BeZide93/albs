#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyOmugai.hpp"
#include "Actor/Object/ObjOmugaiShell.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemyOmugai::exitCarry(s32 next)
{
    mEnemyFlags = (mEnemyFlags | 128) & ~0x4000;
}

void EnemyOmugai::executeFlyHideEd()
{
    if (isAnimEnd()) mStateMachine.change(cState_FlyWait);
}

void EnemyOmugai::enterCarry()
{
    f32 x;
    mModelScale.x = 0.8f;
    mModelScale.y = 0.8f;
    mModelScale.z = 0.8f;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(4, 0, 0);
    setHasShell(false);
    Actor* shell = sActorMgr->mTable.findById(mShellId);
    if (shell) ((ObjOmugaiShell*)shell)->startFall();
    mEnemyFlags = mEnemyFlags & ~128 | 0x4000;
    playSE(sead::SafeString("SE_Omugai_SHELL_OUT"), NULL);
}

void EnemyOmugai::enterFlyUp()
{
    f32 x;
    mModelScale.x = 0.95f;
    mModelScale.y = 0.95f;
    mModelScale.z = 0.95f;
    setHasShell(true);
    setMoveKind(1);
    playAnim(0xB, 0, 0);
    Actor* shell = sActorMgr->mTable.findById(mShellId);
    if (shell) mAngle = shell->mAngle;
    playSE(sead::SafeString("SE_Omugai_SHELL_IN"), NULL);
}

void EnemyOmugai::enterReady()
{
    f32 x;
    mModelScale.x = 0.8f;
    mModelScale.y = 0.8f;
    mModelScale.z = 0.8f;
    playAnim(1, 0, 0);
    setMoveKind(0);
    mHasShell = true;
    setHasShell(false);
}
