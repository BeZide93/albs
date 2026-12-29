#include "Event/FlowPlayerCalcDelegate.hpp"

#include "Event/Event.hpp"
#include "Event/FlowPlayer.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void FlowPlayerCalcDelegate::invoke(Event* event)
{
    FlowPlayer* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return;
        }
        pcall<void>(owner, (void*)mFunction, (s32)event);
    }
}
