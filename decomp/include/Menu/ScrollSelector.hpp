#pragma once

#include "Menu/LayoutAnim.hpp"
#include "Types.hpp"

class AnimLayout;
class SelectPowerUpDelegate;

// Moves a selection to the next or the previous entry, with an animation for each direction.
// 0x40 bytes, as far as is known
class ScrollSelector
{
public:
    ScrollSelector(); // 00421D24
    void init(AnimLayout* layout, s16 nextAnim, s32 isNextReversed, s16 prevAnim, s32 isPrevReversed); // 00421CC8
    void setStartDelegates(SelectPowerUpDelegate* next, SelectPowerUpDelegate* prev); // 00421C18
    void setEndDelegates(SelectPowerUpDelegate* next, SelectPowerUpDelegate* prev); // 00421C24
    void setRange(s32 lastIndex, s32 targetIndex); // 0042198C
    void showRest(); // 00421CC0
    void stop(); // 00421D14
    void scrollNext(s32 goesToTarget); // 004219B0
    void scrollPrev(s32 goesToTarget); // 00421A38
    bool scrollToTarget(); // 00421ABC
    void update(); // 00421C30

    LayoutAnim mNextAnim; // 0
    LayoutAnim mPrevAnim; // C
    SelectPowerUpDelegate* mNextStartDelegate; // 18
    SelectPowerUpDelegate* mPrevStartDelegate; // 1C
    SelectPowerUpDelegate* mNextEndDelegate; // 20
    SelectPowerUpDelegate* mPrevEndDelegate; // 24
    LayoutAnim* mRestAnim; // 28
    s32 mLastIndex; // 2C
    s32 mIndex; // 30
    s32 mPrevIndex; // 34
    s32 mTargetIndex; // 38
    u8 mDirection; // 3C
    u8 mFlags; // 3D
    u8 unk3E[0x2];
};
