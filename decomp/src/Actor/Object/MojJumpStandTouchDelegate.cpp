#include "Actor/Object/MojJumpStandTouchDelegate.hpp"

#include "Actor/Object/MojJumpStandBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void MojJumpStandTouchDelegate::invoke(s32* actorId, bool isTouching)
{
    MojJumpStandBase* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return;
        }
        pcall<void>(owner, (void*)mFunction, (s32)actorId, isTouching);
    }
}
