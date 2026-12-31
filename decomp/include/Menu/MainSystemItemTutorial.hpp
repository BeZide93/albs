#pragma once

#include "Layout/ItemIconTypes.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class GameTextBox;
class MessageWriter;

// Tells on the upper screen what the item that is chosen on the lower screen is and what it does.
// 0xe4 bytes
class MainSystemItemTutorial : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(MainSystemItemTutorial, LayoutWindow);
    MainSystemItemTutorial(); // 004864E8
    virtual void updateWait(); // 00486004 v28
    virtual void onHidden(); // 004864E4 v34
    void appendLevelSuffix(sead::BufferedSafeString* label); // 004860F8
    void showItem(); // 00486244
    void setItem(s8 item, bool isImmediate); // 004861DC
    void hide(); // 00486240

    ItemIcon mItemIcon; // 74
    LayoutAnim mChangeAnim; // C4
    MessageWriter* mNameWriter; // D0
    MessageWriter* mInstructionWriter; // D4
    GameTextBox* mNameText; // D8
    GameTextBox* mInstructionText; // DC
    s8 mShownItem; // E0
    s8 mItem; // E1
    bool mIsChanging; // E2
    u8 unkE3[0x1];
};
