#include "Actor/Boss/EnemyMediumStates4.hpp"

#include "Actor/Boss/EnemyMedium.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyMediumStick.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Types.hpp"

void EnemyMedium::exitEventHide(s32 next)
{
    enableContact();
    s32 v3 = (u8)(u16)mArgs[1];
    s32 v4 = (u32)v3 < 4 && (u32)v3 >= 2 ? v3 - 2 : -1;
    s32 enemyFlags = mEnemyFlags;
    mEnemyFlags = (v4 >> 0x1F) + 1 == 0 ? enemyFlags | 7 : enemyFlags | 5;
}

void EnemyMedium::exitFireMagic(s32 next)
{

}

void EnemyMedium::exitStartWait(s32 next)
{
    mAttacksNext = false;
    mTargetTiltBackRate = 1.0f;
    mTargetHeadAngle = 0;
    mEnemyFlags |= 16;
}

void EnemyMedium::executeFlinchRevival()
{
    if (isAnimEnd()) {
        if (mLife > 0) {
            if (!mIsAngry) {
                EnemyMedium* main = getMain();
                if (!main || main->getLifeRate() <= 0.6f) {
                    mStateMachine.change(0x19);
                    return;
                }
            }
            mStateMachine.change(4);
            return;
        }
        mStateMachine.change(0x14);
    }
}

void EnemyMedium::enterAngryWait()
{
    disableContact();
    changeAnim(0xE, -1, 0);
    EnemyMediumStick* stick = mStick;
    if (!stick) return;
    stick->changeAnim(0xE, -1);
}

void EnemyMedium::enterEventHide()
{
    changeAnim(1, -1, 0);
    EnemyMediumStick* stick = mStick;
    if (stick) stick->changeAnim(1, -1);
    disableContact();
    mEnemyFlags &= ~7;
    mIsInWall = false;
    mTargetTiltBackRate = 1.0f;
}

void EnemyMedium::enterStartWait()
{
    enterWait();
    mAttackWaitTimer.mDuration = 0xB4;
    mAttackWaitTimer.mRate = 0.0055555557f;
    mAttackWaitTimer.mTime = 0;
    sSoundMgr->restartLocationBgm();
    sPlayerMgr->setFightStance(true);
    mParts.setTiltBackRate(1.2f);
    mTargetTiltBackRate = 1.2f;
    mEnemyFlags &= ~16;
}

void EnemyMedium::executeChantFireMagic()
{
    if (!isAnimEnd()) {
        applyGravity(&mVelocity.y, true, getGravity());
        return;
    }
    mStateMachine.change(0xD);
}

void EnemyMedium::executeEndEventEndWait()
{
    if (isAnimBlending() || !isAnimFrame(0.0f) || (u8)(u16)mArgs[1] == 0) return;
    setFlag(1, true);
}

void EnemyMedium::exitChantToWall(s32 next)
{
    enableContact();
}
