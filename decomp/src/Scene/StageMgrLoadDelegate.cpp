#include "Scene/StageMgrLoadDelegate.hpp"

#include "Raw.hpp"
#include "Resource/GameResourceMgrFind.hpp"
#include "Scene/StageMgr.hpp"
#include "Types.hpp"

void StageMgrLoadDelegate::invoke(GameLoadArg* arg)
{
    StageMgr* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return;
        }
        pcall<void>(owner, (void*)mFunction, (s32)arg);
    }
}
