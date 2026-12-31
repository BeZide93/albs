#include "Actor/Boss/EnemyMediumStates2.hpp"

#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyMedium.hpp"
#include "Actor/Boss/EnemyMediumAnim.hpp"
#include "Actor/Boss/EnemyMediumState.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyMediumStick.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/LMS_Color.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void EnemyMedium::executeEventHide()
{

}

void EnemyMedium::exitAngry(s32 next)
{
    enableContact();
    sCameraMgr->shake(2);
}

void EnemyMedium::exitDummy(s32 next)
{

}

void EnemyMedium::exitGuard(s32 next)
{
    setAnimSpeed(1.0f);
    mStick->mAnimator->mTracks->mSpeed = 1.0f;
}

void EnemyMedium::executeFireMagic()
{
    s32 b18[1];
    bool v3;
    s32 v = (u8)(u16)mArgs[1];
    s32 v2 = (u32)v < 4 && (u32)v >= 2 ? v - 2 : -1;
    s16 args = mArgs[1];
    if ((v2 >> 0x1F) + 1 != 0) {
        if ((u8)args != 0) goto L2C;
    } else if ((u8)args == 0) {
        if ((u8)args != 0) goto L2C;
    } else {
        if (mVanishedClone >= 0) {
            EnemyMedium* main = getMain();
            if (main && (u8)main->mStateMachine.mState != 0x16) main->mStateMachine.change(4);
            changeCloneStates(cEnemyMediumState_ChantToWall);
            mVanishedClone = -1;
            return;
        }
        if ((u8)args != 0) goto L2C;
    }
    v3 = tryEscape();
    if (v3) return;
L2C:;
    if (mFireTimer.mDuration <= mFireTimer.mTime) {
        field<s32>(b18, 0x0) = (s32)data_00697E28;
        s32 v5 = sActorMgr->mTable.countIf(b18);
        if (v5 == 0) mStateMachine.change(3);
    }
}

void EnemyMedium::enterAngry()
{
    playAnimAt(cEnemyMediumAnim_Angry, -1, 0.0f);
    sCameraMgr->shake(2);
    disableContact();
    mAngryAnimator->mTracks->mSpeed = 1.0f;
}

void EnemyMedium::enterDummy()
{
    changeAnim(1, -1, 0);
    EnemyMediumStick* stick = mStick;
    if (!stick) return;
    stick->changeAnim(1, -1);
}

void EnemyMedium::enterGuard()
{
    playAnimAt(cEnemyMediumAnim_Guard, -1, 0.0f);
    setAnimSpeed(1.0f);
    mStick->mAnimator->mTracks->mSpeed = 1.0f;
}

void EnemyMedium::executeStartWait()
{
    if ((u8)(u16)mArgs[1] != 0 && tryEscape()) return;
    executeWait();
}
