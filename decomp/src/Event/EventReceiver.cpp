#include "Event/EventReceiver.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

EventReceiver::~EventReceiver()
{
    if (mIsRegistered) {
        sead::ListImpl* list = mList;
        if (list) {
            mList = NULL;
            mListNode.erase();
            list->mCount--;
        }
        mIsRegistered = false;
    }
}
