#include "Library/PtrArrayImpl.hpp"

#include "Heap/DeleteArray.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void freePtrArray(sead::PtrArrayImpl* array)
{
    void** ptrs = array->mPtrs;
    if (ptrs) {
        deleteArray(ptrs);
        array->mPtrs = NULL;
        array->mPtrNum = 0;
        array->mPtrNumMax = 0;
    }
}

void sortPtrArray(sead::PtrArrayImpl* array, void* compare)
{
    s32 lastSwap;
    s32 num = array->mPtrNum;
    void** ptrs = array->mPtrs;
    if (num > 1) {
        s32 first = 0;
        s32 last = num - 1;
        do {
            lastSwap = first;
            s32 i = lastSwap;
            if (first < last) {
                do {
                    void** item = &ptrs[i];
                    if (((s32 (*)(s32, s32))compare)((s32)ptrs[i], (s32)item[1]) > 0) {
                        void* next = item[1];
                        lastSwap = i;
                        item[1] = ptrs[i];
                        ptrs[i] = next;
                    }
                    i++;
                } while (i < last);
            }
            last = lastSwap;
            if (first == last) break;
            s32 j = lastSwap;
            if (lastSwap > first) {
                do {
                    void** item2 = &ptrs[j];
                    if (((s32 (*)(s32, s32))compare)((s32)ptrs[j], (s32)item2[-1]) < 0) {
                        void* prev = item2[-1];
                        lastSwap = j;
                        item2[-1] = ptrs[j];
                        ptrs[j] = prev;
                    }
                    j--;
                } while (j > first);
            }
            first = lastSwap;
        } while (lastSwap != last);
    }
}

void sead::PtrArrayImpl::erase(s32 index, s32 num)
{
    if (index < 0 || num < 0) return;
    s32 ptrNum = mPtrNum;
    if (ptrNum >= index + num) {
        if (ptrNum > index + num) {
            void** ptrs = mPtrs;
            memmove(&ptrs[index], &ptrs[index + num], (ptrNum - (index + num)) * 4);
        }
        mPtrNum -= num;
    }
}

void sead::PtrArrayImpl::insert(s32 index, void* object)
{
    if (index < 0) return;
    s32 ptrNum = mPtrNum;
    if (mPtrNumMax >= ptrNum + 1 && ptrNum >= index) {
        if (ptrNum > index) {
            void** ptrs = mPtrs;
            memmove(&ptrs[index + 1], &ptrs[index], (ptrNum - index) * 4);
        }
        mPtrs[index] = object;
        mPtrNum++;
    }
}
