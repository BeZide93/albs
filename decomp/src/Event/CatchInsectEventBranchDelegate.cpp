#include "Event/CatchInsectEventBranchDelegate.hpp"

#include "Event/CatchInsectEvent.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 CatchInsectEventBranchDelegate::invoke(s32 branchNum, s32 branch)
{
    CatchInsectEvent* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return 0;
        }
        return pcall<s32>(owner, (void*)mFunction, branchNum, branch);
    }
    return 0;
}
