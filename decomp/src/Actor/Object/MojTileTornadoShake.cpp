#include "Actor/Object/MojTileTornado.hpp"
#include "Types.hpp"

void MojTileTornado::executeShake()
{
    f32 x;
    mPosition.x = mTilePosition.x + (f32)(u32)((mShakeTimer.mTime & 2) >> 1) * 0.2f;
    updateScale();
    mVelocity.y += 0.04f;
    u32 time = mShakeTimer.mTime;
    if (time < mShakeTimer.mDuration) {
        mShakeTimer.mTime = (s32)time + 1;
        return;
    }
    mPosition.x = mTilePosition.x;
    mStateMachine.change(cState_Rise);
    uncover();
}
