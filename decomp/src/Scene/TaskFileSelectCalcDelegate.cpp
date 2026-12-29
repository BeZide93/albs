#include "Scene/TaskFileSelectCalcDelegate.hpp"

#include "Event/Event.hpp"
#include "Raw.hpp"
#include "Scene/TaskFileSelect.hpp"
#include "Types.hpp"

void TaskFileSelectCalcDelegate::invoke(Event* event)
{
    TaskFileSelect* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return;
        }
        pcall<void>(owner, (void*)mFunction, (s32)event);
    }
}
