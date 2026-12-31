#pragma once

#include "Layout/TouchButton.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class AnimLayout;

// Moves the list of floors of the dungeon map up or down, again every 8 frames while it is held.
// 0x98 bytes
class DungeonMapArrowButton : public TouchButton
{
public:
    SEAD_RTTI_OVERRIDE(DungeonMapArrowButton, TouchButton);
    DungeonMapArrowButton(AnimLayout* parent, const sead::SafeString& name); // 00484238
    virtual void startWait(); // 00484094 v24
    virtual void updateWait(); // 0048402C v28
    virtual void onHidden(); // 002BEDE8 v34
    virtual void showIdle(); // 00484198 v40
    virtual void playPush(); // 004840B4 v44
    virtual void playDecide(); // 0048414C v48
    virtual void playCancel(); // 00484100 v4C
    virtual void showInvalid(); // 004841EC v50

    LayoutAnim mTouchAnim; // 60
    LayoutAnim mEnableAnim; // 6C
    LayoutAnim mDisableAnim; // 78
    LayoutAnim mMaskAnim; // 84
    bool mIsRepeated; // 90
    bool mHasRepeated; // 91
    u8 unk92[0x2];
    s32 mRepeatTimer; // 94
};
