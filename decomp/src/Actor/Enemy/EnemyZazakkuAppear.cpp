#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/EnemyZazakku.hpp"
#include "Types.hpp"

void EnemyZazakku::executeAppear()
{
    bool v5;
    s32 anim = getAnim();
    f32 x = 0.0f;
    if (anim != 0xA) {
        if (!mIsFocused) {
            mEnemyFlags |= (s32)0x80000084;
            bool v9 = canSee(Actor::getPlayerPosition(), x);
            if (!v9) {
                Actor* targetNpc = getTargetNpc();
                if (!targetNpc || !canSee(&targetNpc->mPosition, x)) {
                    mStateMachine.change(cState_Wait);
                    return;
                }
                mStateMachine.change(cState_ChaseNpc);
                return;
            }
            mStateMachine.change(cState_ChasePlayer);
        }
        return;
    }
    bool v = isOnGround();
    if (!v) {
        u32 timer = mStateMachine.mTimer;
        if ((s32)timer <= 0x3C) {
            u32 time = mStateTimer.mTime;
            u32 duration = mStateTimer.mDuration;
            if (time < duration) mStateTimer.mTime = (s32)time + 1;
            if ((s32)duration != 0) {
                u32 time2 = mStateTimer.mTime;
                if ((s32)time2 != 0) x = duration <= time2 ? 1.0f : (f32)(u32)time2 * mStateTimer.mRate;
            }
            f32 x2 = mAppearPosition.x;
            mPosition.x = x2 + (mStartPosition.x - x2) * x;
            f32 y = mAppearPosition.y;
            mPosition.y = y + (mStartPosition.y - y) * x;
            f32 z = mAppearPosition.z;
            mPosition.z = z + (mStartPosition.z - z) * x;
            if ((s32)timer >= 0x14) {
                mModel->mAlpha = 1.0f;
                goto L6A;
            }
            s32 v2 = 0x14 - timer;
            if (v2 <= 1) v2 = 1;
            ActorModel* model = mModel;
            f32 alpha = model->mAlpha;
            model->mAlpha = alpha + (1.0f - alpha) * (1.0f / (f32)v2);
            goto L6A;
        }
    }
    setAnimSpeed(1.0f);
    mModel->mAlpha = 1.0f;
    v5 = isAnimEnd();
    if (v5) playAnim(1, -1, 0);
L6A:;
    mKeepsCameraFocus = true;
}
