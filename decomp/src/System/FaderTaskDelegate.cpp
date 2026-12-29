#include "System/FaderTaskDelegate.hpp"

#include "Library/FaderTaskBaseTypes.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void sead::FaderTaskDelegate::invoke()
{
    sead::FaderTaskBase* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return;
        }
        pcall<void>(owner, (void*)mFunction);
    }
}
