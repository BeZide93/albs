#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/NpcStandardTypes.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Field/RailWalkResult.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Types.hpp"

// A point of the rail can make the character wait there or stop for good.
void NpcStandard::executeWalk()
{
    Rail* rail = mRail;
    if (rail) {
        if (mWaitsBeforeWalk) {
            u16 walkWaitTimer = mWalkWaitTimer;
            if (walkWaitTimer != 0) mWalkWaitTimer = walkWaitTimer - 1;
        }
        s32 pointIndex = (s8)mRailPoint;
        RailWalkResult result = walkRail(&mPosition, &mAngle, &mRailPoint, mSpeed, rail);
        RailWalkResult comparedResult = result;
        s32 reachedResult = 2;
        if (comparedResult != reachedResult) {
            comparedResult = result;
            reachedResult = 4;
        }
        if (comparedResult == reachedResult) {
            Rail* rail2 = mRail;
            RailPoint** p = rail2->mPoints.ptrs();
            if (p && (u32)rail2->mPoints.mPtrNum > (u32)pointIndex) {
                RailPoint* point = p[pointIndex];
                if (point) {
                    s32 waitTime = point->mArgs[2];
                    if (waitTime > 0) {
                        mWalkWaitTimer = 0;
                        mWaitDelay = waitTime;
                        goto L3B;
                    }
                    if (waitTime == -1) {
                        mSpeed = 0.0f;
                        mWalkWaitTimer = 0;
                        mMoveKind = cNpcMoveKind_Stand;
                        goto L3B;
                    }
                }
            }
        }
        if (mWalkWaitTimer != 0 && !isPlayerInFront()) {
            if (mWaitsBeforeWalk && !mRail->mIsClosed) {
                if (result == cRailWalkResult_AtEnd) goto L59;
                if (result == cRailWalkResult_NearEnd) {
                    chaseRate(&mSpeed, 0.01f, 0.1f, 0.001f, 3.40282347e38f);
                    return;
                }
            }
            accelerate();
            return;
        }
    L3B:;
        if (!chaseRate(&mSpeed, 0.0f, 0.1f, 0.001f, 3.40282347e38f)) return;
    L59:;
        changeState(mFirstState, 0);
    }
}
