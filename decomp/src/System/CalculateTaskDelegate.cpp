#include "System/CalculateTaskDelegate.hpp"

#include "Raw.hpp"
#include "System/CalculateTaskTypes.hpp"
#include "Types.hpp"

void sead::CalculateTaskDelegate::invoke()
{
    sead::CalculateTask* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return;
        }
        pcall<void>(owner, (void*)mFunction);
    }
}
