#include "Library/AssertEventSlot.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

sead::AssertEventSlot::~AssertEventSlot()
{
    if (mIsConnected) {
        sead::ListImpl* list = mList;
        if (list) {
            mList = NULL;
            mListNode.erase();
            list->mCount--;
        }
        mIsConnected = false;
    }
}
