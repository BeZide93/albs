#pragma once

#include "Layout/TouchButton.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class AnimLayout;

// A touch button whose look is made of animations: TouchOnOff, TouchDecide and Disable.
// 0x70 bytes
class AnimTouchButton : public TouchButton
{
public:
    SEAD_RTTI_OVERRIDE(AnimTouchButton, TouchButton);
    AnimTouchButton(AnimLayout* layout, const sead::SafeString& partName); // 0028BE38
    virtual void startIn(); // 0028BC54 v14
    virtual void onHidden(); // 002BF3DC v34
    virtual void showIdle(); // 0028BDB8 v40
    virtual void playPush(); // 0028BCB0 v44
    virtual void playDecide(); // 0028BD7C v48
    virtual void playCancel(); // 0028BCE8 v4C
    virtual void showInvalid(); // 0028BDFC v50
    virtual bool isAnimPlaying(); // 0028BC74 v54

    LayoutAnim mAnim; // 60
    s32 mShortcutButtons; // 6C
};
