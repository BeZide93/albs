#include "System/StateMachineEnemySoldier.hpp"

#include "Actor/Enemy/EnemyShooterStateBaseParts.hpp"
#include "Actor/Enemy/EnemySoldier.hpp"
#include "Raw.hpp"
#include "System/StateMachine.hpp"
#include "System/StateMachineEnemyKyameron.hpp"
#include "System/StateMachineEnemyRupeeLike.hpp"
#include "Types.hpp"

// An exit function also gets the state that follows.
void exitState(StateMachine<EnemySoldier>* machine, s32 next)
{
    s8 state = machine->mState;
    if (state == -1) return;
    StateMachine<EnemySoldier>::Exit* exit = machine->mExit;
    if (field<s32>(exit, state * 8) == 0) {
        s32 adjust = field<s32>(exit, state * 8 + 0x4);
        if ((adjust & 1) == 0 || adjust == 0) return;
    }
    (machine->mOwner->*exit[state])(next);
}

void enterState(StateMachine<EnemySoldier>* machine)
{
    s8 state = machine->mState;
    StateMachine<EnemySoldier>::Enter* enter = machine->mEnter;
    s32 function = field<s32>(enter, state * 8);
    s32 adjust = field<s32>(enter, state * 8 + 0x4);
    if (function == 0 && ((adjust & 1) == 0 || adjust == 0)) return;
    s32 object = (s32)((u8*)machine->mOwner + (adjust >> 1));
    if ((adjust & 1) != 0) {
        adjust = field<s32>(object, 0x0);
        function = field<s32>(function, adjust);
    }
    ((void (*)(s32, s32))function)(object, adjust);
}
