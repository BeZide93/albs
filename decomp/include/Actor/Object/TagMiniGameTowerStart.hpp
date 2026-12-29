#pragma once

#include "Actor/ActorBase.hpp"
#include "Actor/Object/TagMiniGameTowerStartDelegate.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class CameraEvent;
class Event;
struct S_TagMiniGameTowerStart_328;
class TagMiniGameTowerStart;

// 0x18 bytes, as far as is known
struct S_TagMiniGameTowerStart_328
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// Starts the fight of the Treacherous Tower: the first number of its placement says which of the three courses.
// 0x350 bytes
class TagMiniGameTowerStart : public ActorBase
{
public:
    SEAD_RTTI_OVERRIDE(TagMiniGameTowerStart, ActorBase);
    TagMiniGameTowerStart(ActorParam* param); // 003A035C
    ~TagMiniGameTowerStart(); // 003A0450
    virtual void calc(); // 003A028C v1C
    virtual void onEventCalc(Event* event); // 003A0254 v28
    void onEventEnd(); // 003A023C
    void onEventStart(); // 003A0248

    u8 mStep; // 320
    u8 unk321[0x3];
    s32 mTimer; // 324
    CameraEvent* mEvent; // 328
    TagMiniGameTowerStartDelegate mStartDelegate; // 32C
    TagMiniGameTowerStartDelegate mEndDelegate; // 33C
    bool mIsEventWanted; // 34C
    bool mIsEventRunning; // 34D
    u8 unk34E[0x2];
};
