#pragma once

#include "Layout/ButtonWidget.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

// The parent of the buttons on the lower screen of the file selection.
// 0xac bytes, as far as is known
class FileSelectButtonBase : public ButtonWidget
{
public:
    SEAD_RTTI_OVERRIDE(FileSelectButtonBase, ButtonWidget);
    virtual void startIn(); // 004827A0 v14
    virtual void updateWait(); // 004826A0 v28
    virtual void onHidden(); // 0012CE34 v34

    LayoutAnim mWaitAnim; // 90
    LayoutAnim mWaitInOutAnim; // 9C
    bool mIsKeyDecided; // A8
    bool mIsDecideStart; // A9
    bool mIsDecideEnd; // AA
    u8 unkAB[0x1];
};
