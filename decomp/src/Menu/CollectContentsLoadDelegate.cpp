#include "Menu/CollectContentsLoadDelegate.hpp"

#include "Menu/CollectContents.hpp"
#include "Raw.hpp"
#include "Resource/GameResourceMgrFind.hpp"
#include "Types.hpp"

void CollectContentsLoadDelegate::invoke(GameLoadArg* arg)
{
    CollectContents* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return;
        }
        pcall<void>(owner, (void*)mFunction, (s32)arg);
    }
}
