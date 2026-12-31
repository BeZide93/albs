#include "Actor/Object/ObjTurtleBulliedFlowDelegate.hpp"

#include "Actor/Object/ObjTurtleBullied.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool ObjTurtleBulliedFlowDelegate::invoke(s32 kind)
{
    ObjTurtleBullied* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return false;
        }
        return pcall<bool>(owner, (void*)mFunction, kind);
    }
    return false;
}
