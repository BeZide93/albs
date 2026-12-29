#include "Gfx/MaterialHookDelegate.hpp"

#include "Gfx/MaterialHook.hpp"
#include "Gfx/MaterialHookArg.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void MaterialHookDelegate::invoke(MaterialHookArg* arg)
{
    MaterialHook* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return;
        }
        pcall<void>(owner, (void*)mFunction, (s32)arg);
    }
}
