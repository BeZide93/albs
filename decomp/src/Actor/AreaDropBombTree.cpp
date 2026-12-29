#include "Actor/AreaDropBombTree.hpp"

#include "Actor/EventPlayerHost.hpp"
#include "System/SafeString.hpp"

AreaDropBombTree::~AreaDropBombTree()
{

}

void AreaDropBombTree::drop()
{
    dropBomb();
}

sead::SafeString* AreaDropBombTree::getEventPlayerName()
{
    return &sEmptyString;
}
