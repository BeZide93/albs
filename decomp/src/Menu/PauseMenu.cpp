#include "Menu/PauseMenuParts.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/RenderViewport.hpp"
#include "Gfx/TaskRender.hpp"
#include "Menu/PauseMenu.hpp"
#include "Menu/TextMenu.hpp"
#include "Menu/TextMenuItem.hpp"
#include "Menu/TextMenuItemNode.hpp"
#include "Menu/TextMenuListPage.hpp"
#include "Menu/TextMenuPage.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays8.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "Types.hpp"

// The first word of a free item leads to the next one.
static void allocItems(TextMenuListPage* page, s32 itemMax)
{
    TextMenuItemNode* items = (TextMenuItemNode*)operator new[](itemMax * sizeof(TextMenuItemNode), NULL, 4);
    if (items == NULL) return;
    page->mFreeItems = items;
    for (s32 i = 0; i < itemMax - 1; i++) *(TextMenuItemNode**)&items[i] = &items[i + 1];
    *(TextMenuItemNode**)&items[itemMax - 1] = NULL;
    page->mItemBuffer = items;
    page->mItemMax = itemMax;
}

static TextMenuItemNode* addItem(TextMenuListPage* page)
{
    if (page->mItems.mCount >= page->mItemMax) return NULL;
    TextMenuItemNode* item = page->mFreeItems;
    if (item != NULL) {
        page->mFreeItems = *(TextMenuItemNode**)item;
        new ((TextMenuItem*)item) TextMenuItem();
        item->mListNode.mPrev = NULL;
        item->mListNode.mNext = NULL;
    }
    page->mItems.mStartEnd.insertFront(&item->mListNode);
    page->mItems.mCount++;
    return item;
}

PauseMenu::PauseMenu()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap),
      mViewport(*sTaskRender->mTopViewport),
      mIsVisible(false)
{
    const f32 height = mViewport.mMax.y - mViewport.mMin.y;
    mViewport.mMin.x = sPauseMenuX;
    mViewport.mMin.y = height - sPauseMenuY - sPauseMenuHeight;
    mViewport.mMax.x = mViewport.mMin.x + sPauseMenuWidth;
    mViewport.mMax.y = mViewport.mMin.y + sPauseMenuHeight;
    mMenu.mViewport = &mViewport;

    TextMenuListPage* page = new (NULL, 4) TextMenuListPage(0, "Pause Menu");
    allocItems(page, 2);
    mMenu.addPage(page);
    mMenu.setPage(page, true);
    for (s32 i = 0; i < 2; i++) {
        const sead::SafeString name = sPauseMenuItemNames[i].cstr();
        TextMenuItem* item = addItem(page);
        item->mIndex = i;
        item->unk8 = -1;
        item->mText.copy(name);
        item->mIndent = 0;
    }
}

PauseMenu::~PauseMenu()
{

}

void TextMenu::addPage(TextMenuPage* page)
{
    mPages.mStartEnd.insertFront((sead::ListNode*)((u8*)page + mPageNodeOffset));
    mPages.mCount++;
    page->mMenu = this;
    page->mDrawer = mDrawer;
}

// If the page was shown before, everything after it is taken off the history.
void TextMenu::setPage(TextMenuPage* page, bool remembersCurrent)
{
    TextMenuPage* currentPage = mCurrentPage;
    if (currentPage != page && page) {
        if (currentPage) {
            s32 historyNodeOffset = mHistoryNodeOffset;
            s32 isInHistory = 0;
            s32 historyPage = (s32)((u8*)mHistory.mStartEnd.mNext + -historyNodeOffset);
            s32 nextNode = field<s32>(historyPage, historyNodeOffset + 0x4);
            for (;;) {
                s32 v4 = historyPage;
                s32 historyEnd = (s32)((u8*)this + -mHistoryNodeOffset + 0x14);
                if (v4 == historyEnd) break;
                if (isInHistory == 0) {
                    if ((u32)(s32)page == (u32)historyPage) {
                        ((sead::ListNode*)(historyPage + mHistoryNodeOffset))->erase();
                        isInHistory = 1;
                        mHistory.mCount--;
                    }
                } else {
                    ((sead::ListNode*)(historyPage + mHistoryNodeOffset))->erase();
                    mHistory.mCount--;
                }
                historyPage = nextNode - historyNodeOffset;
                nextNode = field<s32>(nextNode, 0x4);
            }
            if ((remembersCurrent & ~isInHistory) != 0) {
                mHistory.mStartEnd.insertFront((sead::ListNode*)((u8*)mCurrentPage + mHistoryNodeOffset));
                mHistory.mCount++;
            }
        }
        mCurrentPage = page;
    }
}
