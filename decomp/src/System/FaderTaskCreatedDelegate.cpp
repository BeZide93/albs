#include "System/FaderTaskCreatedDelegate.hpp"

#include "Library/FaderTaskBaseTypes.hpp"
#include "Raw.hpp"
#include "System/TaskBase.hpp"
#include "Types.hpp"

void sead::FaderTaskCreatedDelegate::invoke(sead::TaskBase* task)
{
    sead::FaderTaskBase* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return;
        }
        pcall<void>(owner, (void*)mFunction, (s32)task);
    }
}
