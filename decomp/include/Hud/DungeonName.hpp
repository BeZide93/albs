#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class TextBox; } }

// The name of the dungeon, shown for two seconds on the way in.
// 0x90 bytes
class DungeonName : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(DungeonName, LayoutWindow);
    DungeonName(); // 0043BA8C
    virtual void update(); // 0043B9B0 v0C
    virtual void startIn(); // 0043B5E4 v14
    virtual void updateWait(); // 0043B5CC v28
    virtual void onHidden(); // 0043BA6C v34
    void updateName(); // 0043B640
    void requestShow(); // 0043B614

    LayoutAnim mWaitAnim; // 74
    nw::lyt::TextBox* mNameTextBox; // 80
    s32 mShowFrames; // 84
    s32 mTimer; // 88
    bool mIsShowRequested; // 8C
    u8 unk8D[0x3];
};
