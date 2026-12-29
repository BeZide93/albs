#include "Event/GameOverActionDelegate.hpp"

#include "Event/GameOverEvent.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool GameOverActionDelegate::invoke(s32 action)
{
    GameOverEvent* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return false;
        }
        return pcall<bool>(owner, (void*)mFunction, action);
    }
    return false;
}
