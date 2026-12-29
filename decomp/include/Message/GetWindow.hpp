#pragma once

#include "Menu/LayoutAnim.hpp"
#include "Message/MessageWindow.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

// Base of the windows that say which item the player has got: a gold, a silver and a bronze one.
// 0xf0 bytes
class GetWindow : public MessageWindow
{
public:
    SEAD_RTTI_OVERRIDE(GetWindow, MessageWindow);
    GetWindow(s32 kind); // 0045F2F8
    virtual void startIn(); // 0045F134 v14
    virtual void startWait(); // 0045F114 v24
    virtual void startOut(); // 0045F160 v2C
    virtual void onHidden(); // 0045F2C4 v34
    virtual void setPositionKind(u8 kind); // 0045F1F0 v4C

    LayoutAnim mLoopAnim; // E4
};
