#pragma once

#include "Library/Color4fConstructor.hpp"
#include "Scene/ColorFadeColor.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

// A plain color that covers the screens, stays and goes away again.
// 0x38 bytes, as far as is known
class ColorFade : public sead::IDisposer
{
public:
    ColorFade(s32 nullOption = 3); // 003673F4
    ~ColorFade(); // 0036746C
    virtual bool update(); // 00367328 v08
    virtual void onCovered(); // 00367324 v0C
    virtual void onEnd(); // 003673F0 v10
    void start(u16 inFrames, u16 holdFrames, u16 outFrames, ColorFadeColor color, u8 screens, bool isRegistered); // 0036720C

    u16 mInFrames; // 10
    u16 mHoldFrames; // 12
    u16 mOutFrames; // 14
    bool mIsPaused; // 16
    u8 mScreens; // 17
    f32 mInRate; // 18
    f32 mOutRate; // 1C
    sead::Color4f mColor; // 20
    sead::ListNode mListNode; // 30
};
