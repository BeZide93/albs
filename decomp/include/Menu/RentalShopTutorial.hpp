#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class GameTextBox;
class MessageWriter;
namespace nw { namespace lyt { class TextBox; } }

// Tells on the lower screen how the item that was rented is used.
// 0x8c bytes
class RentalShopTutorial : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(RentalShopTutorial, LayoutWindow);
    RentalShopTutorial(); // 00488DC8
    virtual void onHidden(); // 00488DA0 v34
    bool setItem(s32 kind); // 00488C14

    LayoutAnim mItemAnim; // 74
    MessageWriter* mMessageWriter; // 80
    nw::lyt::TextBox* mNameText; // 84
    GameTextBox* mText; // 88
};
