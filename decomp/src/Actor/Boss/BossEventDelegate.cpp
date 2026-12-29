#include "Actor/Boss/BossEventDelegate.hpp"

#include "Actor/Boss/BossEvent.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void BossEventDelegate::invoke()
{
    BossEvent* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return;
        }
        pcall<void>(owner, (void*)mFunction);
    }
}
