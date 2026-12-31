#include "Actor/Player/PlayerAction.hpp"

#include "Actor/Player/PlayerActionKind.hpp"

// The destructor of an entry of the table of actions: there is nothing to do.
void destroyActionInfo()
{

}

void PlayerAction::reset()
{
    mKind = cPlayerAction_None;
    mActorId = 0;
    mInfo.mItemId = 0;
    mInfo.mActorHandle = 0;
    mInfo.mIndex = -1;
}
