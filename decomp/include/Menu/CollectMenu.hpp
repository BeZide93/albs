#pragma once

#include "Layout/LayoutWindow.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class AnimTouchButton;
class CollectContents;

// The Gear screen; what it shows is loaded in the background when it opens.
// 0x80 bytes
class CollectMenu : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(CollectMenu, LayoutWindow);
    CollectMenu(); // 00437E0C
    virtual void startIn(); // 00437C74 v14
    virtual void startWait(); // 00437C44 v24
    virtual void updateWait(); // 00437A78 v28
    virtual void startOut(); // 00437D1C v2C
    virtual void onHidden(); // 00437D50 v34

    AnimTouchButton* mCloseButton; // 74
    CollectContents* mContents; // 78
    bool mIsClosing; // 7C
    u8 unk7D[0x3];
};

extern sead::SafeString sCollectMenuLayoutName;
