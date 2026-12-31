#include "Library/ListConstruct.hpp"

#include "System/Container.hpp"
#include "Types.hpp"

// Sorts a list of pointers by their addresses.
s32 comparePointers(u32* a, u32* b)
{
    s32 result;
    u32 pointerA = *a;
    u32 pointerB = *b;
    if ((s32)pointerA == (s32)pointerB) {
        result = 0;
        if (pointerA >= pointerB) return result;
    } else if (pointerA > pointerB) {
        result = 1;
        return result;
    }
    result = -1;
    return result;
}

void constructListImpl(sead::ListImpl* list)
{
    list->mStartEnd.mNext = &list->mStartEnd;
    list->mCount = 0;
    list->mStartEnd.mPrev = &list->mStartEnd;
}

void constructListImpl_00689C78(sead::ListImpl* list)
{
    list->mStartEnd.mNext = &list->mStartEnd;
    list->mCount = 0;
    list->mStartEnd.mPrev = &list->mStartEnd;
}
