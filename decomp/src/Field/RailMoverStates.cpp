#include "Field/RailMoverStates.hpp"

#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/MapPartsMoveBase.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void RailMover::enterRound()
{
    s32 handle[2];
    s32 moveFrames;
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
    mFrames = moveFrames;
    if (moveFrames == 0) {
        mInvFrames = 0.0f;
    } else {
        mInvFrames = 1.0f / (f32)(u32)moveFrames;
    }
    mTimer = 0;
    EventPlayerHost* eventOwner = mEventOwner;
    if (eventOwner) {
        ((EventPlayer*)((u8*)eventOwner + 0x4))->setVariation(mStateMachine.mState);
        EventPlayerHost* eventOwner2 = mEventOwner;
        const char* eventName = mEventName;
        if (field<s32>(eventOwner2, 0x24) == 0) {
            mEventHandle.mEvent = NULL;
            mEventHandle.mId = 0;
            return;
        }
        xlink::EventELink* event = mEventHandle.mEvent;
        if (event && event->mId == mEventHandle.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), (xlink::UserInstanceELink*)field<s32>(eventOwner2, 0x24), eventName);
        mEventHandle = (*(xlink::HandleELink*)handle);
    }
}

void RailMover::executeRestRound()
{
    if (mParam->isFlagOn(0)) mStateMachine.change(1);
}

void RailMover::enterReverse()
{
    s32 handle[2];
    s32 moveFrames;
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
    mFrames = moveFrames;
    if (moveFrames == 0) {
        mInvFrames = 0.0f;
    } else {
        mInvFrames = 1.0f / (f32)(u32)moveFrames;
    }
    mTimer = 0;
    EventPlayerHost* eventOwner = mEventOwner;
    if (eventOwner) {
        ((EventPlayer*)((u8*)eventOwner + 0x4))->setVariation(mStateMachine.mState);
        EventPlayerHost* eventOwner2 = mEventOwner;
        const char* eventName = mEventName;
        if (field<s32>(eventOwner2, 0x24) == 0) {
            mEventHandle.mEvent = NULL;
            mEventHandle.mId = 0;
            return;
        }
        xlink::EventELink* event = mEventHandle.mEvent;
        if (event && event->mId == mEventHandle.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), (xlink::UserInstanceELink*)field<s32>(eventOwner2, 0x24), eventName);
        mEventHandle = (*(xlink::HandleELink*)handle);
    }
}

void RailMover::executeRestReverse()
{
    if (!mParam->isFlagOn(0)) mStateMachine.change(2);
}

// On the way forward; at the point it waits for the flag that sends it on or the one that sends it back.
void RailMover::executeTriggerRound()
{
    f32 rate;
    s32 moveFrames;
    void* prevPoint;
    s32 goesForward;
    s32 goesBack;
    s32 isReverse;
    RailPoint** segment;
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
    u8 mode = mMode;
    ActorParam* param = mParam;
    s32 v = mode;
    s32 v2 = 5;
    if (v != v2) {
        v = mode;
        v2 = 0xD;
    }
    if (v == v2) {
        goesForward = sMapMgr->isFlagOn(param->mFlagNums[1] + mPoint->mIndex, param->mFlagKinds[1]);
    } else {
        bool isForwardFlagOn = param->isFlagOn(0);
        s8 prevFlags = mPrevFlags[0];
        mPrevFlags[0] = isForwardFlagOn;
        goesForward = prevFlags != isForwardFlagOn ? 1 : 0;
    }
    u8 mode2 = mMode;
    if (mode2 == 5 || mode2 == 0xD) {
        goesBack = 0;
    } else {
        bool isBackFlagOn = mParam->isFlagOn(1);
        s8 prevFlags2 = mPrevFlags[1];
        mPrevFlags[1] = isBackFlagOn;
        goesBack = prevFlags2 != isBackFlagOn ? 1 : 0;
    }
    if (mMode == 0x14) {
        segment = &mSegmentStart;
        *segment = NULL;
        segment[1] = NULL;
        isReverse = 0;
        mRate = rate;
    } else {
        isReverse = 0;
        f32 point = flt((s32)mPoint);
        f32 nextPoint = flt((s32)mNextPoint);
        segment = &mSegmentStart;
        mRate = rate;
        (f32&)*segment = point;
        (f32&)segment[1] = nextPoint;
    }
    field<u8>(segment, 0xC) = isReverse;
    mIsTriggerMoving = true;
    s32 timer2 = mTimer;
    if ((u32)mFrames > (u32)timer2) {
        mTimer = timer2 + 1;
    } else {
        u8 mode3 = mMode;
        mIsTriggerMoving = false;
        if (mode3 != 0x14) {
            RailPoint* nextPoint2 = mNextPoint;
            if (!nextPoint2->mIsLast) {
                if (goesForward != 0) {
                    mPoint = nextPoint2;
                    void* followingPoint = nextPoint2->mNextPoints.mPtrNum != 0 ? *nextPoint2->mNextPoints.mPtrs : NULL;
                    mNextPoint = (RailPoint*)followingPoint;
                    if (!followingPoint) mStateMachine.change(4);
                    if (mMode == 0x14) {
                        moveFrames = mMoveFrames;
                    } else {
                        RailPoint* point2 = mPoint;
                        if (!point2) {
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
                                moveFrames = state == 2 || state == 8 ? point2->mArgs[2] : point2->mArgs[1];
                            } else {
                                moveFrames = speedKind == 5 ? point2->mArgs[0] : field<s32>(point2, speedKind * 4 + 0x40);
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
                    s32 index = mWaterLevel + 1;
                    if (index < 0) {
                        index = 0;
                    } else if (index > 2) {
                        index = 2;
                    }
                    mWaterLevel = index;
                    return;
                }
                if (goesBack == 0) return;
                mPoint = nextPoint2;
                if (nextPoint2->mPrevPoints.mPtrNum != 0) goto LDC;
            } else {
                if (goesBack == 0) return;
                mPoint = nextPoint2;
                if (nextPoint2->mPrevPoints.mPtrNum != 0) goto LDC;
            }
            prevPoint = NULL;
            goto L88;
        LDC:;
            prevPoint = *nextPoint2->mPrevPoints.mPtrs;
        L88:;
            mNextPoint = (RailPoint*)prevPoint;
            mStateMachine.change(8);
            return;
        }
        if (goesForward == 0) {
            if (goesBack != 0) {
                mRotation.setAdd(mRotation, mRotationStep);
                RailPoint* lastPoint = mLastPoint;
                mRotationStep = lastPoint->mRotation;
                mRotationStep.setMul(mRotationStep, -1.0f);
                mRate = 0.0f;
                mStateMachine.change(8);
            }
        } else {
            mRotation.setAdd(mRotation, mRotationStep);
            RailPoint* lastPoint2 = mLastPoint;
            mRotationStep = lastPoint2->mRotation;
            mRate = 0.0f;
            mStateMachine.change(7);
        }
    }
}

void RailMover::enterRestRound()
{
    s32 handle[2];
    Rail* rail = mFirstPoint->mRail;
    RailPoint** p = rail->mPoints.ptrs();
    RailPoint* firstPoint = p && rail->mPoints.mPtrNum != 0 ? *p : NULL;
    mPoint = firstPoint;
    void* nextPoint = firstPoint->mNextPoints.mPtrNum != 0 ? *firstPoint->mNextPoints.mPtrs : NULL;
    mNextPoint = (RailPoint*)nextPoint;
    mSegmentStart = firstPoint;
    mSegmentEnd = (RailPoint*)nextPoint;
    mRate = 0.0f;
    mIsReverse = false;
    EventPlayerHost* eventOwner = mEventOwner;
    if (eventOwner) {
        ((EventPlayer*)((u8*)eventOwner + 0x4))->setVariation(mStateMachine.mState);
        EventPlayerHost* eventOwner2 = mEventOwner;
        const char* eventName = mEventName;
        if (field<s32>(eventOwner2, 0x24) == 0) {
            mEventHandle.mEvent = NULL;
            mEventHandle.mId = 0;
            return;
        }
        xlink::EventELink* event = mEventHandle.mEvent;
        if (event && event->mId == mEventHandle.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), (xlink::UserInstanceELink*)field<s32>(eventOwner2, 0x24), eventName);
        mEventHandle = (*(xlink::HandleELink*)handle);
    }
}

// On the way back; at the point it waits for the flag that sends it on or the one that sends it back.
void RailMover::executeTriggerReverse()
{
    f32 rate;
    void* followingPoint;
    s32 moveFrames;
    s32 goesForward;
    s32 goesBack;
    s32 isReverse;
    RailPoint** segment;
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
    u8 mode = mMode;
    ActorParam* param = mParam;
    s32 v = mode;
    s32 v2 = 5;
    if (v != v2) {
        v = mode;
        v2 = 0xD;
    }
    if (v == v2) {
        goesForward = sMapMgr->isFlagOn(param->mFlagNums[1] + mPoint->mIndex, param->mFlagKinds[1]);
    } else {
        bool isForwardFlagOn = param->isFlagOn(0);
        s8 prevFlags = mPrevFlags[0];
        mPrevFlags[0] = isForwardFlagOn;
        goesForward = prevFlags != isForwardFlagOn ? 1 : 0;
    }
    u8 mode2 = mMode;
    if (mode2 == 5 || mode2 == 0xD) {
        goesBack = 0;
    } else {
        bool isBackFlagOn = mParam->isFlagOn(1);
        s8 prevFlags2 = mPrevFlags[1];
        mPrevFlags[1] = isBackFlagOn;
        goesBack = prevFlags2 != isBackFlagOn ? 1 : 0;
    }
    if (mMode == 0x14) {
        segment = &mSegmentStart;
        *segment = NULL;
        segment[1] = NULL;
        isReverse = 0;
        mRate = rate;
    } else {
        isReverse = 0;
        f32 point = flt((s32)mPoint);
        f32 nextPoint = flt((s32)mNextPoint);
        segment = &mSegmentStart;
        mRate = rate;
        (f32&)*segment = point;
        (f32&)segment[1] = nextPoint;
    }
    field<u8>(segment, 0xC) = isReverse;
    mIsTriggerMoving = true;
    s32 timer2 = mTimer;
    if ((u32)mFrames > (u32)timer2) {
        mTimer = timer2 + 1;
    } else {
        u8 mode3 = mMode;
        mIsTriggerMoving = false;
        if (mode3 != 0x14) {
            RailPoint* nextPoint2 = mNextPoint;
            if (!nextPoint2->mIsFirst) {
                if (goesForward == 0) {
                    if (goesBack == 0) return;
                    mPoint = nextPoint2;
                    mNextPoint = nextPoint2->mPrevPoints.mPtrNum != 0 ? (RailPoint*)*nextPoint2->mPrevPoints.mPtrs : NULL;
                    if (!nextPoint2) {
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
                            moveFrames = state == 2 || state == 8 ? nextPoint2->mArgs[2] : nextPoint2->mArgs[1];
                        } else {
                            moveFrames = speedKind == 5 ? nextPoint2->mArgs[0] : field<s32>(nextPoint2, speedKind * 4 + 0x40);
                        }
                        if (moveFrames <= 0) moveFrames = 1;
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
                    s32 waterLevel = mWaterLevel - 1;
                    if (waterLevel < 0) {
                        waterLevel = 0;
                    } else if (waterLevel > 2) {
                        waterLevel = 2;
                    }
                    mWaterLevel = waterLevel;
                    return;
                }
                mPoint = nextPoint2;
                if (nextPoint2->mNextPoints.mPtrNum != 0) goto L94;
            } else {
                if (goesForward == 0) return;
                mPoint = nextPoint2;
                if (nextPoint2->mNextPoints.mPtrNum != 0) goto L94;
            }
            followingPoint = NULL;
            goto L88;
        L94:;
            followingPoint = *nextPoint2->mNextPoints.mPtrs;
        L88:;
            mNextPoint = (RailPoint*)followingPoint;
            mStateMachine.change(7);
            return;
        }
        if (goesForward == 0) {
            if (goesBack != 0) {
                mRotation.setAdd(mRotation, mRotationStep);
                RailPoint* lastPoint = mLastPoint;
                mRotationStep = lastPoint->mRotation;
                mRotationStep.setMul(mRotationStep, -1.0f);
                mRate = 0.0f;
                mStateMachine.change(8);
            }
        } else {
            mRotation.setAdd(mRotation, mRotationStep);
            RailPoint* lastPoint2 = mLastPoint;
            mRotationStep = lastPoint2->mRotation;
            mRate = 0.0f;
            mStateMachine.change(7);
        }
    }
}

void RailMover::enterRestReverse()
{
    s32 handle[2];
    RailPoint* lastPoint;
    Rail* rail = mFirstPoint->mRail;
    RailPoint** p = rail->mPoints.ptrs();
    if (p) {
        s32 ptrNum = rail->mPoints.mPtrNum;
        if ((u32)ptrNum > (u32)(ptrNum - 1)) {
            lastPoint = p[ptrNum - 1];
            goto LD;
        }
    }
    lastPoint = NULL;
LD:;
    mPoint = lastPoint;
    void* nextPoint = lastPoint->mPrevPoints.mPtrNum != 0 ? *lastPoint->mPrevPoints.mPtrs : NULL;
    mNextPoint = (RailPoint*)nextPoint;
    mSegmentStart = lastPoint;
    mSegmentEnd = (RailPoint*)nextPoint;
    mRate = 0.0f;
    mIsReverse = true;
    EventPlayerHost* eventOwner = mEventOwner;
    if (eventOwner) {
        ((EventPlayer*)((u8*)eventOwner + 0x4))->setVariation(mStateMachine.mState);
        EventPlayerHost* eventOwner2 = mEventOwner;
        const char* eventName = mEventName;
        if (field<s32>(eventOwner2, 0x24) == 0) {
            mEventHandle.mEvent = NULL;
            mEventHandle.mId = 0;
            return;
        }
        xlink::EventELink* event = mEventHandle.mEvent;
        if (event && event->mId == mEventHandle.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), (xlink::UserInstanceELink*)field<s32>(eventOwner2, 0x24), eventName);
        mEventHandle = (*(xlink::HandleELink*)handle);
    }
}

void RailMover::enterTriggerRound()
{
    s32 handle[2];
    s32 moveFrames;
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
    mFrames = moveFrames;
    if (moveFrames == 0) {
        mInvFrames = 0.0f;
    } else {
        mInvFrames = 1.0f / (f32)(u32)moveFrames;
    }
    mTimer = 0;
    s32 waterLevel = mWaterLevel + 1;
    if (waterLevel < 0) {
        waterLevel = 0;
    } else if (waterLevel > 2) {
        waterLevel = 2;
    }
    mWaterLevel = waterLevel;
    EventPlayerHost* eventOwner = mEventOwner;
    if (eventOwner) {
        ((EventPlayer*)((u8*)eventOwner + 0x4))->setVariation(mStateMachine.mState);
        EventPlayerHost* eventOwner2 = mEventOwner;
        const char* eventName = mEventName;
        if (field<s32>(eventOwner2, 0x24) == 0) {
            mEventHandle.mEvent = NULL;
            mEventHandle.mId = 0;
            return;
        }
        xlink::EventELink* event = mEventHandle.mEvent;
        if (event && event->mId == mEventHandle.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), (xlink::UserInstanceELink*)field<s32>(eventOwner2, 0x24), eventName);
        mEventHandle = (*(xlink::HandleELink*)handle);
    }
}

void RailMover::enterTriggerReverse()
{
    s32 handle[2];
    s32 moveFrames;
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
    mFrames = moveFrames;
    if (moveFrames == 0) {
        mInvFrames = 0.0f;
    } else {
        mInvFrames = 1.0f / (f32)(u32)moveFrames;
    }
    mTimer = 0;
    s32 waterLevel = mWaterLevel - 1;
    if (waterLevel < 0) {
        waterLevel = 0;
    } else if (waterLevel > 2) {
        waterLevel = 2;
    }
    mWaterLevel = waterLevel;
    EventPlayerHost* eventOwner = mEventOwner;
    if (eventOwner) {
        ((EventPlayer*)((u8*)eventOwner + 0x4))->setVariation(mStateMachine.mState);
        EventPlayerHost* eventOwner2 = mEventOwner;
        const char* eventName = mEventName;
        if (field<s32>(eventOwner2, 0x24) == 0) {
            mEventHandle.mEvent = NULL;
            mEventHandle.mId = 0;
            return;
        }
        xlink::EventELink* event = mEventHandle.mEvent;
        if (event && event->mId == mEventHandle.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), (xlink::UserInstanceELink*)field<s32>(eventOwner2, 0x24), eventName);
        mEventHandle = (*(xlink::HandleELink*)handle);
    }
}
