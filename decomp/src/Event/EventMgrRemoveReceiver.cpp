#include "Event/EventMgrRemoveReceiver.hpp"

#include "Event/EventReceiver.hpp"
#include "Event/LMS_Color.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void EventMgr::removeReceiver(EventReceiver* receiver)
{
    sead::ListNode* isRegistered = (sead::ListNode*)receiver->mIsRegistered;
    if (isRegistered) {
        sead::ListImpl* list = receiver->mList;
        isRegistered = &receiver->mListNode;
        if (list) {
            field<s32>(isRegistered, 0xC) = 0;
            isRegistered->erase();
            isRegistered = (sead::ListNode*)(list->mCount - 1);
            list->mCount = (s32)isRegistered;
        }
        receiver->mIsRegistered = false;
    }
}
