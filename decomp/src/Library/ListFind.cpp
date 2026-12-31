#include "Library/ListFind.hpp"

#include "System/Container.hpp"
#include "Types.hpp"

// The comparison returns 0 for items that match.
sead::ListNode* findInList(sead::ListNode* list, void* item, s32 offset, void* compare)
{
    sead::ListNode* next = list->mNext;
    if (next != list) {
        while (((s32 (*)(s32, s32))compare)((s32)((u8*)next + -offset), (s32)item) != 0) {
            next = next->mNext;
            if (next == list) return NULL;
        }
        return next;
    }
    return NULL;
}

s32 sead::ListImpl::indexOf(const sead::ListNode* node) const
{
    sead::ListNode* next = mStartEnd.mNext;
    s32 i = 0;
    if ((s32)next != (s32)this) {
        while (next != node) {
            next = next->mNext;
            i++;
            if ((s32)next == (s32)this) return -1;
        }
        return i;
    }
    return -1;
}
