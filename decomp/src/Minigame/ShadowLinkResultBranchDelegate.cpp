#include "Minigame/ShadowLinkResultBranchDelegate.hpp"

#include "Minigame/ShadowLinkResultEvent.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 ShadowLinkResultBranchDelegate::invoke(s32 branchNum, s32 branch)
{
    ShadowLinkResultEvent* object = mObject;
    if (object) {
        if (mFunction == 0) {
            s32 adjust = mAdjust;
            if ((adjust & 1) == 0 || adjust == 0) return 0;
        }
        return pcall<s32>(object, &mFunction, branchNum, branch);
    }
    return 0;
}
