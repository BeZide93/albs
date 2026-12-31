#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Object/MojPushPull.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Types.hpp"

void MojPushPull::executeSlope()
{
    mReleasesPlayer = true;
    if (isAtTarget()) mStateMachine.change(cState_Wait);
}

void MojPushPull::executeAppear()
{
    sead::Vector3f side;
    f32 x;
    sead::Vector3f* position;
    f32 x5;
    f32 y;
    f32 z;
    s32 direction = findAppearDirection(3.0f);
    if (direction != -1) {
        if (direction == 4) {
            mPrevPosition = mStartPosition;
            position = &mPosition;
            x5 = mStartPosition.x;
            y = mStartPosition.y;
            z = mStartPosition.z;
        } else {
            makeVector(&side, direction << 0x1E, 1.0f);
            side.y = 0.0f;
            side.setAdd(side, mStartPosition);
            mPrevPosition = side;
            position = &mPosition;
            x5 = side.x;
            y = side.y;
            z = side.z;
        }
        position->x = x5;
        position->y = y;
        position->z = z;
        mTargetPosition = mPosition;
        mPrevTargetPosition = mPosition;
        mContactOptions |= 1;
        mStateMachine.change(cState_Wait);
    }
}

void MojPushPull::executeRevert()
{
    s32 isTooFar;
    if (isHeldByPlayer() && isPlayerHeightWrong()) {
        isTooFar = 1;
    } else {
        isTooFar = 0;
    }
    mReleasesPlayer = isTooFar;
    if (isAtTarget()) mStateMachine.change(cState_Wait);
}

void MojPushPull::executeValley()
{
    mMovesFreely = true;
    mReleasesPlayer = true;
    s32 actorId = getActorId();
    if (actorId != cActorId_MojPushPullLowralStatue || isWithoutGround(&mPosition) || !(mPosition.y > 0.0f)) {
        if ((s32)mStateMachine.mTimer > 0x76) {
            if ((u16)mArgs[1] != 1) {
                mStateMachine.change(cState_Appear);
                return;
            }
            mIsDead = true;
        }
    } else {
        mStateMachine.change(cState_Wait);
    }
}
