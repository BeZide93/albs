#include "Actor/Object/ObjTurtleBullied.hpp"
#include "Types.hpp"

void ObjTurtleBullied::executeErase()
{

}

// 0 comes up out of the water, 1 dives and swims to the mother, 2 jumps into the lake.
bool ObjTurtleBullied::onFlowEvent(s32 kind)
{
    s32 v;
    if (kind == 0) {
        if ((u8)mStateMachine.mState != cState_GoUpWater) {
            mStateMachine.change(cState_GoUpWater);
            mIsFlowEventDone = false;
            return false;
        }
        if (!mIsFlowEventDone) return false;
        v = 1;
    } else {
        if (kind != 1) {
            if (kind != 2) return false;
            s8 state = mStateMachine.mState;
            if (state != 2 && state != 4) {
                mStateMachine.change(cState_JumpReturnLake);
                mIsFlowEventDone = false;
                return false;
            }
            if (!mIsFlowEventDone) return false;
            mStateMachine.change(cState_EventWait);
            return true;
        }
        if ((u8)mStateMachine.mState != cState_GoDownWater) {
            mStateMachine.change(cState_GoDownWater);
            mIsFlowEventDone = false;
            return false;
        }
        if (!mIsFlowEventDone) return false;
        mStateMachine.change(cState_ParentChase);
        v = 1;
    }
    return v;
}
