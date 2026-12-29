#include "Actor/Boss/EnemyHagureBossTouchDelegate.hpp"

#include "Actor/Boss/EnemyHagureBoss.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void EnemyHagureBossTouchDelegate::invoke(s32* actorId, bool isTouching)
{
    EnemyHagureBoss* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return;
        }
        pcall<void>(owner, (void*)mFunction, (s32)actorId, isTouching);
    }
}
