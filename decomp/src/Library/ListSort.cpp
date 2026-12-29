#include "Library/ListSort.hpp"

#include "System/Container.hpp"
#include "Types.hpp"

void func_0049F434(sead::ListImpl* a0, s32 a1, s32 a2)
{
    sead::ListNode* next;
    s32 v = a0->mCount;
    if (v > 1) {
        sead::ListNode* listNode = (u32)v > 1 ? a0->mStartEnd.mNext->mNext : NULL;
        if ((s32)listNode != (s32)a0) {
            do {
                sead::ListNode* prev = listNode->mPrev;
                next = listNode->mNext;
                s32 v2 = (s32)((u8*)listNode + -a1);
                s32 v3 = ((s32 (*)(s32, s32))a2)((s32)((u8*)prev + -a1), (s32)((u8*)listNode + -a1));
                if (v3 > 0) {
                    sead::ListNode* prev2 = prev->mPrev;
                    while ((s32)prev2 != (s32)a0) {
                        s32 v5 = ((s32 (*)(s32, s32))a2)((s32)((u8*)prev2 + -a1), v2);
                        if (v5 <= 0) break;
                        prev2 = prev2->mPrev;
                    }
                    sead::ListNode* prev3 = listNode->mPrev;
                    if (prev3) prev3->mNext = listNode->mNext;
                    sead::ListNode* next2 = listNode->mNext;
                    if (next2) next2->mPrev = listNode->mPrev;
                    listNode->mNext = NULL;
                    listNode->mPrev = NULL;
                    sead::ListNode* next3 = prev2->mNext;
                    prev2->mNext = listNode;
                    listNode->mNext = next3;
                    listNode->mPrev = prev2;
                    if (next3) next3->mPrev = listNode;
                }
                listNode = next;
            } while ((s32)next != (s32)a0);
        }
    }
}

s32 func_0049F500(sead::ListImpl* a0, s32 a1, s32 a2)
{
    s32 count = a0->mCount;
    if (count > 1) {
        sead::ListNode* next = a0->mStartEnd.mNext;
        while ((s32)next != (s32)a0) {
            sead::ListNode* next2 = next->mNext;
            if ((s32)next2 != (s32)a0) {
                s32 v = (s32)((u8*)next + -a1);
                do {
                    count = ((s32 (*)(s32, s32))a2)(v, (s32)((u8*)next2 + -a1));
                    if (count != 0) {
                        next2 = next2->mNext;
                    } else {
                        sead::ListNode* listNode = next2;
                        sead::ListNode* prev = next2->mPrev;
                        next2 = next2->mNext;
                        if (prev) prev->mNext = listNode->mNext;
                        sead::ListNode* next3 = listNode->mNext;
                        if (next3) next3->mPrev = listNode->mPrev;
                        listNode->mNext = NULL;
                        listNode->mPrev = NULL;
                        count = a0->mCount;
                        a0->mCount = count - 1;
                    }
                } while ((s32)next2 != (s32)a0);
            }
            next = next->mNext;
        }
    }
    return count;
}
