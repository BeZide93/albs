#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class GameTextBox;
class MessageWriter;
namespace nw { namespace lyt { class TextBox; } }

// Tells on the lower screen what the thing that was bought or found is and how it is used.
// 0x8c bytes
class ShopTutorial : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(ShopTutorial, LayoutWindow);
    ShopTutorial(); // 00486984
    virtual void startOut(); // 004867D0 v2C
    bool setItem(s32 kind); // 004867F8

    LayoutAnim mItemAnim; // 74
    MessageWriter* mMessageWriter; // 80
    nw::lyt::TextBox* mNameText; // 84
    GameTextBox* mText; // 88
};

extern const char* sItemNameUpperFileName;
