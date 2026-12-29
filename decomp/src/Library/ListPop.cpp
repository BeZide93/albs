#include "Library/ListPop.hpp"

#include "System/Container.hpp"
#include "Types.hpp"

sead::ListNode* sead::ListImpl::popBack()
{
    sead::ListNode* prev;
    if (mCount <= 0) {
        prev = NULL;
    } else {
        prev = mStartEnd.mPrev;
        sead::ListNode* prev2 = prev->mPrev;
        if (prev2) prev2->mNext = prev->mNext;
        sead::ListNode* next = prev->mNext;
        if (next) next->mPrev = prev->mPrev;
        prev->mNext = NULL;
        prev->mPrev = NULL;
        mCount--;
    }
    return prev;
}

sead::ListNode* sead::ListImpl::popFront()
{
    sead::ListNode* next;
    if (mCount <= 0) {
        next = NULL;
    } else {
        next = mStartEnd.mNext;
        sead::ListNode* prev = next->mPrev;
        if (prev) prev->mNext = next->mNext;
        sead::ListNode* next2 = next->mNext;
        if (next2) next2->mPrev = next->mPrev;
        next->mNext = NULL;
        next->mPrev = NULL;
        mCount--;
    }
    return next;
}
