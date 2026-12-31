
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
