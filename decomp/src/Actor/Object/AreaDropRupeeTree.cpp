#include "Actor/Object/AreaDropRupeeTree.hpp"

#include "Actor/EventPlayerHost.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void AreaDropRupeeTree::drop()
{
    s16 args = mArgs[0];
    if (args == 0) {
        dropItem(0);
        return;
    }
    if (args == 1) {
        dropItem(1);
        return;
    }
    if (args != 2) return;
    dropItem(2);
}

AreaDropRupeeTree::~AreaDropRupeeTree()
{

}

sead::SafeString* AreaDropRupeeTree::getEventPlayerName()
{
    return &sEmptyString;
}
