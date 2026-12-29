#include "Actor/AreaDropAppleTree.hpp"

#include "Actor/ActorCallbacks4.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "System/SafeString.hpp"

void AreaDropAppleTree::drop()
{
    dropApple();
}

AreaDropAppleTree::~AreaDropAppleTree()
{

}

sead::SafeString* AreaDropAppleTree::getEventPlayerName()
{
    return &sEmptyString;
}
