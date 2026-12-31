#pragma once

#include "Event/AreaEventTalk.hpp"
#include "Event/AreaEventTalkBranchDelegate.hpp"
#include "Event/AreaEventTalkEventDelegate.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
class AreaEventTalk_;
struct S_AreaEventTalk__B10;

// 0x4 bytes, as far as is known
struct S_AreaEventTalk__B10
{
    u8 unk0[0x4];
};

// The talks that begin by themselves and need events of their own: the energy gauge's tutorial, the one after the Master Sword, and the Sand Rod being taken back.
// 0xb24 bytes
class AreaEventTalk_ : public AreaEventTalk
{
public:
    SEAD_RTTI_OVERRIDE(AreaEventTalk_, AreaEventTalk);
    AreaEventTalk_(ActorParam* param); // 0036DC00
    ~AreaEventTalk_(); // 0036DDE4
    virtual sead::SafeString* getEventPlayerName(); // 00557FD4 v48
    virtual s32 vf90() { return 0; } // never called: not in the game, v90
    bool handleTutorialEvent(s32 event); // 0036D994
    s32 checkTutorialBranch(); // 0036DAEC
    bool handleMSGetAfterEvent(s32 event); // 0036DAF4
    s32 checkMSGetAfterBranch(); // 0036DB84
    bool handleCollectSandRodEvent(s32 event); // 0036DB8C
    s32 checkCollectSandRodBranch(); // 0036DBF8

    AreaEventTalkBranchDelegate mBranchDelegate; // AF0
    AreaEventTalkEventDelegate mEventDelegate; // B00
    s32 mStep; // B10
    bool mHasGaugeStarted; // B14
    u8 unkB15[0x3];
    s32 mFrame; // B18
    s32 mFrameNum; // B1C
    f32 unkB20; // B20
};
