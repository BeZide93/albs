// The engine's lists and arrays.
#pragma once

#include "Types.hpp"

namespace sead {

class Heap;

struct ListNode {
    ListNode* mPrev; // 0
    ListNode* mNext; // 4

    ListNode() : mPrev(NULL), mNext(NULL) {}

    void insertBack(ListNode* node);
    void insertFront(ListNode* node);
    void erase();
    bool isLinked() const { return mPrev != NULL || mNext != NULL; }
};

struct ListImpl {
    ListNode mStartEnd; // 0
    s32 mCount;         // 8

    ListImpl() : mCount(0) { mStartEnd.mPrev = &mStartEnd; mStartEnd.mNext = &mStartEnd; }
    void clear();
    ListNode* popBack();
    ListNode* popFront();
    ListNode* nth(s32 index) const;
    s32 indexOf(const ListNode* node) const;
    s32 size() const { return mCount; }
};

// A list of objects that have their node somewhere inside.
template <class T>
struct OffsetList : public ListImpl {
    s32 mOffset; // C

    T* object(ListNode* node) const { return (T*)((u8*)node - mOffset); }
    ListNode* node(T* object) const { return (ListNode*)((u8*)object + mOffset); }
    void erase(T* object)
    {
        node(object)->erase();
        mCount--;
    }
};

struct PtrArrayImpl {
    s32 mPtrNum;    // 0
    s32 mPtrNumMax; // 4
    void** mPtrs;   // 8

    void setBuffer(s32 max, void* buffer);
    void insert(s32 index, void* object);
    void erase(s32 index, s32 num);
    s32 size() const { return mPtrNum; }
};

template <class T>
struct PtrArray : public PtrArrayImpl {
    T* at(s32 index) const { return (u32)mPtrNum > (u32)index ? (T*)mPtrs[index] : NULL; }
    T* unsafeAt(s32 index) const { return (T*)mPtrs[index]; }
    T**& ptrs() { return (T**&)mPtrs; }

    void pushBack(T* object)
    {
        if (mPtrNum < mPtrNumMax) {
            mPtrs[mPtrNum] = object;
            mPtrNum++;
        }
    }
};

// An array that is made once. An index beyond its end gives its first element.
template <class T>
struct Buffer {
    s32 mSize;  // 0
    T* mBuffer; // 4

    Buffer() : mSize(0), mBuffer(NULL) {}

    void allocBuffer(s32 size, Heap* heap = NULL, s32 alignment = 4)
    {
        if (size > 0) {
            T* buffer = new (heap, alignment) T[size];
            if (buffer != NULL) {
                mSize = size;
                mBuffer = buffer;
            }
        }
    }

    s32 size() const { return mSize; }
    T& operator[](s32 index) const { return (u32)mSize > (u32)index ? mBuffer[index] : mBuffer[0]; }
};

} // namespace sead
