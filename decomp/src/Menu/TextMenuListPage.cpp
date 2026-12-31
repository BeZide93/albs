#include "Menu/TextMenuListPage.hpp"

#include "Heap/DeleteArray.hpp"
#include "Menu/TextMenuItem.hpp"
#include "Menu/TextMenuItemNode.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

sead::ListNode* sead::ListImpl::nth(s32 index) const
{
    sead::ListNode* next;
    if ((u32)mCount <= (u32)index) {
        next = NULL;
    } else {
        next = mStartEnd.mNext;
        if (index > 0) {
            if ((index & 1) != 0) next = next->mNext;
            s32 pairNum = index >> 1;
            if (pairNum != 0) {
                do {
                    pairNum--;
                    next = next->mNext->mNext;
                } while (pairNum != 0);
            }
        }
    }
    return next;
}

TextMenuItem* TextMenuListPage::getItem(s32 index)
{
    s32 v = (s32)mItems.nth(index);
    if (v != 0) v -= 0x5C;
    return (TextMenuItem*)v;
}

TextMenuItem* TextMenuListPage::getNextItem(TextMenuItem* item)
{
    s32 v = field<s32>(item, 0x60);
    return (u32)v == (u32)(s32)&mItems ? NULL : (TextMenuItem*)(v - 0x5C);
}

TextMenuListPage::~TextMenuListPage()
{
    sead::ListNode* next2;
    if (mItemBuffer) {
        sead::ListNode* next = mItems.mStartEnd.mNext;
        if ((s32)next != (s32)&mItems) {
            do {
                next2 = next->mNext;
                next->erase();
                mItems.mCount--;
                vcall<void>(((u8*)next + -0x5C), 0x0);
                field<s32>(next, -0x5C) = (s32)mFreeItems;
                mFreeItems = (TextMenuItemNode*)((u8*)next + -0x5C);
                next = next2;
            } while ((s32)next2 != (s32)&mItems);
        }
        deleteArray(mItemBuffer);
        mItemMax = 0;
        mFreeItems = NULL;
        mItemBuffer = NULL;
    }
}

s32 TextMenuListPage::getItemNum()
{
    return mItems.mCount;
}
