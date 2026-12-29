#pragma once

#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class TextMenu;
class TextMenuDrawer;
class TextMenuItem;

// A page of a TextMenu: a title and items to choose from.
// 0x84 bytes
class TextMenuPage : public sead::IDisposer
{
public:
    TextMenuPage(s32 id, const sead::SafeString& title); // 00494CF8
    ~TextMenuPage(); // 00494DFC
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual void draw(); // 00494850 v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 getItemNum() = 0; // v1C
    virtual TextMenuItem* getItem(s32 index) = 0; // v20
    virtual TextMenuItem* getNextItem(TextMenuItem* item) = 0; // v24
    virtual s32 getLineNum(); // 0057EF74 v28

    sead::ListNode mPageNode; // 10
    sead::ListNode mHistoryNode; // 18
    TextMenu* mMenu; // 20
    s32 mId; // 24
    s32 mSelected; // 28
    s32 mFirstLine; // 2C
    s32 unk30; // 30
    TextMenuDrawer* mDrawer; // 34
    sead::FixedSafeString<64> mTitle; // 38
};
