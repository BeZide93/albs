#include "Actor/Object/ObjTurtleWall.hpp"
#include "Types.hpp"

void ObjTurtleWall::executeErase()
{

}

// Rises from the water for 0, dives for 1; true once that is done.
bool ObjTurtleWall::onFlowEvent(s32 kind)
{
    s32 isDone;
    if (kind == 0) {
        if ((u8)mStateMachine.mState != cState_GoUpWater) {
            mStateMachine.change(cState_GoUpWater);
            mIsFlowEventDone = false;
            return false;
        }
        if (!mIsFlowEventDone) return false;
        isDone = 1;
    } else {
        if (kind != 1) return false;
        if ((u8)mStateMachine.mState != cState_GoDownWater) {
            mStateMachine.change(cState_GoDownWater);
            mIsFlowEventDone = false;
            return false;
        }
        if (!mIsFlowEventDone) return false;
        mStateMachine.change(cState_ParentChase);
        isDone = 1;
    }
    return isDone;
}
