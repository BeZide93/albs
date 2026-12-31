#include "Actor/Object/ObjTurtleBulliedStartDelegate.hpp"

#include "Actor/Object/ObjTurtleBullied.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void ObjTurtleBulliedStartDelegate::invoke()
{
    ObjTurtleBullied* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return;
        }
        pcall<void>(owner, (void*)mFunction);
    }
}
