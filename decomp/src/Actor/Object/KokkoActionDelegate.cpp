#include "Actor/Object/KokkoActionDelegate.hpp"

#include "Actor/Object/Kokko.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool KokkoActionDelegate::invoke(s32 action)
{
    Kokko* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return false;
        }
        return pcall<bool>(owner, (void*)mFunction, action);
    }
    return false;
}
