#include "System/TaskCtrStereoDelegate.hpp"

#include "Raw.hpp"
#include "System/TaskCtrStereo.hpp"
#include "Types.hpp"

void sead::TaskCtrStereoDelegate::invoke()
{
    sead::TaskCtrStereo* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return;
        }
        pcall<void>(owner, (void*)mFunction);
    }
}
