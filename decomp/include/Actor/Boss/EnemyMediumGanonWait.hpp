#pragma once

#include "Actor/Boss/EnemyMediumGanonWaitDelegate.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Event/EventReceiver.hpp"
#include "Types.hpp"

class EnemyMediumGanon;
class Event;
class WaitEvent;

// Stops the game for some frames without a camera of its own.
// 0x80 bytes, as far as is known
class EnemyMediumGanonWait
{
public:
    EnemyMediumGanonWait(EnemyMediumGanon* owner); // 0036CC94
    virtual ~EnemyMediumGanonWait(); // 0036CDD8 v00
    void onEventCalc(Event* event); // 0036CC60
    void onWaitStart(); // 0036CC2C
    void onWaitEnd(); // 0036CBF0

    EnemyMediumGanon* mOwner; // 4
    WaitEvent* mWaitEvent; // 8
    EventReceiver mEventReceiver; // C
    EnemyMediumGanonWaitDelegate mStartDelegate; // 48
    EnemyMediumGanonWaitDelegate mEndDelegate; // 58
    Timer mTimer; // 68
    s32 mFrames; // 74
    s32 mStep; // 78
    u8 unk7C; // 7C
    u8 unk7D[0x3];
};
