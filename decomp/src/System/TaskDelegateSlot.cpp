#include "System/Container.hpp"
#include "System/TaskDelegateSlot.hpp"
#include "Types.hpp"

sead::TaskDelegateSlot::~TaskDelegateSlot()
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
