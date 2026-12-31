#include "Actor/Object/MojBarrierOnHit.hpp"

#include "Actor/Object/MojBarrier.hpp"
#include "Actor/Object/MojBarrierPhase.hpp"

void MojBarrier::executeOnHit()
{
    if (mPhase == cMojBarrierPhase_Event) {
        if (mBreakTimer == 0x5A) {
            mPhase = cMojBarrierPhase_Break;
            mStateMachine.change(cState_OnBreak);
        }
        mBreakTimer++;
    }
}
