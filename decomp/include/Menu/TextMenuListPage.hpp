#pragma once

#include "Menu/TextMenuPage.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class TextMenuItem;
class TextMenuItemNode;

// A page that holds its items itself.
// 0x9c bytes, as far as is known
class TextMenuListPage : public TextMenuPage
{
public:
    TextMenuListPage(s32 id, const sead::SafeString& title) : TextMenuPage(id, title), mFreeItems(NULL), mItemBuffer(NULL), mItemMax(0) {}
    ~TextMenuListPage(); // 00688848
    virtual s32 getItemNum(); // 00691560 v1C
    virtual TextMenuItem* getItem(s32 index); // 00688818 v20
    virtual TextMenuItem* getNextItem(TextMenuItem* item); // 00688830 v24

    sead::ListImpl mItems; // 84
    TextMenuItemNode* mFreeItems; // 90
    TextMenuItemNode* mItemBuffer; // 94
    s32 mItemMax; // 98
};
