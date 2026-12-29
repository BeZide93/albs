#pragma once

#include "Input/ControllerWrapper.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class TextMenuDrawer;
class TextMenuPage;
namespace sead { class Viewport; }

// A menu of plain texts for debugging: pages of items, drawn by a TextMenuDrawer.
// 0x1c8 bytes, as far as is known
class TextMenu
{
public:
    TextMenu(); // 004A0AFC
    virtual ~TextMenu(); // 004A0C0C v00
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void draw(); // 004A0AA8 v0C
    void addPage(TextMenuPage* page); // 004A0988
    void setPage(TextMenuPage* page, bool remembersCurrent); // 004A09C4

    sead::ListImpl mPages; // 4
    s32 mPageNodeOffset; // 10
    sead::ListImpl mHistory; // 14
    s32 mHistoryNodeOffset; // 20
    TextMenuPage* mCurrentPage; // 24
    bool mIsVisible; // 28
    u8 unk29[0x3];
    sead::Viewport* mViewport; // 2C
    sead::ControllerWrapper mController; // 30
    u8 unk1C0; // 1C0
    u8 unk1C1[0x3];
    TextMenuDrawer* mDrawer; // 1C4
};
