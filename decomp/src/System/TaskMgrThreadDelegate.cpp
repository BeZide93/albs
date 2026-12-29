#include "System/TaskMgrThreadDelegate.hpp"

#include "Raw.hpp"
#include "System/TaskMgr.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void sead::TaskMgrThreadDelegate::invoke(sead::Thread* thread, s32 message)
{
    sead::TaskMgr* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return;
        }
        pcall<void>(owner, (void*)mFunction, (s32)thread, message);
    }
}
