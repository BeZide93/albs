#include "Actor/Enemy/EnemyEyegoreTouchDelegate.hpp"

#include "Actor/Enemy/EnemyEyegore.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void EnemyEyegoreTouchDelegate::invoke(s32* actorId, bool isTouching)
{
    EnemyEyegore* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return;
        }
        pcall<void>(owner, (void*)mFunction, (s32)actorId, isTouching);
    }
}
