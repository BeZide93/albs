#include "Event/AreaFirstSaveEventDelegate.hpp"

#include "Event/AreaFirstSave.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool AreaFirstSaveEventDelegate::invoke(s32 event)
{
    AreaFirstSave* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return false;
        }
        return pcall<bool>(owner, (void*)mFunction, event);
    }
    return false;
}
