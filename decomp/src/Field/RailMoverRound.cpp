#include "Field/RailMoverRound.hpp"

#include "Actor/ActorParamSpawn.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/MapPartsMoveBase.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Moves toward the last point of the rail, then does what the mode says: rests, turns, starts over or waits for its flag.
void RailMover::executeRound()
{
    u16 turnFrames;
    f32 rate;
    Rail* rail;
    RailPoint** p2;
    s32 moveFrames;
    s32 frames = mFrames;
    if (frames != 0) {
        s32 timer = mTimer;
        if (timer != 0) {
            rate = (u32)frames <= (u32)timer ? 1.0f : (f32)(u32)timer * mInvFrames;
            goto L12;
        }
    }
    rate = 0.0f;
L12:;
    copy<2>(&mSegmentStart, &mPoint);
    mRate = rate;
    mIsReverse = false;
    u8 mode = mMode;
    if ((mode == 3 || mode == 0xB) && !mParam->isFlagOn(0)) {
        RailPoint* nextPoint = mNextPoint;
        if (!nextPoint->mIsFirst) {
            mPoint = nextPoint;
            mNextPoint = nextPoint->mPrevPoints.mPtrNum != 0 ? (RailPoint*)*nextPoint->mPrevPoints.mPtrs : NULL;
            mStateMachine.change(2);
            f32 reverseRate = 1.0f - rate;
            mTimer = toUInt((f32)(u32)mFrames * reverseRate);
            copy<2>(&mSegmentStart, &mPoint);
            mRate = reverseRate;
            mIsReverse = true;
            return;
        }
        mStateMachine.change(5);
    } else {
        s32 timer2 = mTimer;
        if ((u32)mFrames > (u32)timer2) {
            mTimer = timer2 + 1;
        } else {
            RailPoint* nextPoint2 = mNextPoint;
            if (!nextPoint2->mIsLast) {
                mPoint = nextPoint2;
                void* followingPoint = nextPoint2->mNextPoints.mPtrNum != 0 ? *nextPoint2->mNextPoints.mPtrs : NULL;
                mNextPoint = (RailPoint*)followingPoint;
                if (!followingPoint) mStateMachine.change(4);
                if (mMode == 0x14) {
                    moveFrames = mMoveFrames;
                } else {
                    RailPoint* point = mPoint;
                    if (!point) {
                        moveFrames = mMoveFrames;
                        if (moveFrames == 0) {
                            moveFrames = 1;
                            mMoveFrames = 1;
                        }
                    } else {
                        u8 speedKind = mSpeedKind;
                        if (speedKind == 0) {
                            moveFrames = mMoveFrames;
                        } else if (speedKind == 6) {
                            s8 state = mStateMachine.mState;
                            moveFrames = state == 2 || state == 8 ? point->mArgs[2] : point->mArgs[1];
                        } else {
                            moveFrames = speedKind == 5 ? point->mArgs[0] : field<s32>(point, speedKind * 4 + 0x40);
                        }
                        if (moveFrames <= 0) moveFrames = 1;
                    }
                }
                s32 newFrames = moveFrames;
                mFrames = moveFrames;
                if (newFrames == 0) {
                    mInvFrames = 0.0f;
                } else {
                    mInvFrames = 1.0f / (f32)(u32)moveFrames;
                }
                mTimer = 0;
                if (newFrames != 0) mTimer = 1;
                return;
            }
            u8 mode2 = mMode;
            mPoint = nextPoint2;
            switch (mode2) {
            case 0: case 8:
                mStateMachine.change(4);
                return;
            case 1: case 9:
                turnFrames = mTurnFrames;
                mNextPoint = nextPoint2->mPrevPoints.mPtrNum != 0 ? (RailPoint*)*nextPoint2->mPrevPoints.mPtrs : NULL;
                if (turnFrames == 0) {
                    mStateMachine.change(2);
                    return;
                }
                mStateMachine.change(3);
                return;
            case 2: case 10:
                rail = nextPoint2->mRail;
                p2 = rail->mPoints.ptrs();
                mNextPoint = p2 && rail->mPoints.mPtrNum != 0 ? *p2 : NULL;
                mStateMachine.change(1);
                return;
            case 3: case 11:
                mStateMachine.change(6);
                return;
            case 4: case 5: case 6: case 7: default:
                break;
            }
        }
    }
}
