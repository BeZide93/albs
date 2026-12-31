#pragma once

#include "Menu/LayoutAnim.hpp"
#include "System/Container.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class CounterDisplay;
class LayoutWindow;
class LiverCounter;
class RupeeCounter;
struct S_001E3270_18;
struct S_001E3270_1C;
struct S_001E3270_20;
struct S_001E3270_38;
struct S_001E3294_30;
struct S_001E3294_3C;
struct S_001E3294_58;
struct S_001E3294_C;

// 0x8 bytes, as far as is known
struct S_001E3294_58
{
    RupeeCounter* unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001E3294_C
{
    u8 unk0[0x4];
};

// The counters that slide in when a number changes: rupees, monster parts and two more, one after the other.
// 0x78 bytes, as far as is known
class CounterDisplay
{
public:
    CounterDisplay(); // 001E38D4
    void createCounters(); // 004B92E4
    void prepareStage(); // 001E3294
    void endHold(); // 001E3328
    void holdLivers(s32 kind); // 00369EBC
    void update(); // 001E3704
    void showLivers(); // 001E337C
    void showRupees(); // 001E34F0
    void executeItemIn(); // 001E3270
    void enterItemIn(); // 001E3338
    void executeItemOut(); // 001E3304
    void enterItemOut(); // 001E3688
    void resetIdleCounters(); // 001E36CC

    LayoutAnim mItemAnim; // 0
    StateMachine<CounterDisplay> mStateMachine; // C
    LayoutWindow* mWindow; // 30
    sead::PtrArrayImpl mIdleCounters; // 34
    void* mIdleCounterBuffer[4]; // 40
    sead::PtrArray<RupeeCounter> mShownCounters; // 50
    void* mShownCounterBuffer[4]; // 5C
    RupeeCounter* mRupeeCounter; // 6C
    LiverCounter* mLiverCounter; // 70
    u8 mFlags; // 74
    u8 unk75[0x3];
};

// 0x8 bytes, as far as is known
struct S_001E3294_3C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x1c bytes, as far as is known
struct S_001E3294_30
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_001E3270_38
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E3270_18
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E3270_1C
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E3270_20
{
    s32* unk0; // 0
};
