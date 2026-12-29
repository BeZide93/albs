#pragma once

#include "Actor/Npc/NpcBlacksmithWifeUraStateBase.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/CameraRequest.hpp"
#include "Math/Vector.hpp"
#include "Scene/FilterFade.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
class Event;
class NpcAnimEntry;
class NpcParam;

// The blacksmith's wife in Lorule. She wakes the player up at the start of that part of the story, and speaks up after a game over when rented items were taken back.
// 0xa10 bytes
class NpcBlacksmithWifeUra : public NpcBlacksmithWifeUraStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
    };

    SEAD_RTTI_OVERRIDE(NpcBlacksmithWifeUra, NpcBlacksmithWifeUraStateBase);
    NpcBlacksmithWifeUra(ActorParam* param); // 00388654
    ~NpcBlacksmithWifeUra(); // 00388BF0
    virtual void onEventCalc(Event* event); // 0038862C v28
    virtual bool updateTalkAction(s32 action); // 0038839C v54
    virtual void updateNpc(); // 003885AC v90
    bool updateWait(bool looksAtPlayer); // 0062EE4C
    void enterWait(); // 0062F1A0
    void executeWait(); // 0062F748
    void enterWalk(); // 0062F240
    void executeWalk(); // 0062F758
    void enterEvent(); // 0062F3C8
    void executeEvent(); // 0062EACC
    void enterEventEnd(); // 0062F5DC
    void executeEventEnd(); // 0062F0E8
    void exitEventEnd(s32 next); // 0062F5D8
    void enterHide(); // 0062F154
    void executeHide(); // 0062F744
    void exitHide(s32 next); // 0062F12C

    FilterFade mColorFade; // 98C
    CameraRequest mCameraRequest; // 9C4
    sead::Vector3f mCameraAt; // 9CC
    CameraParam mCameraParam; // 9D8
    u16 mWakeUpFrames; // A04
    bool mTalksAfterGameOver; // A06
    u8 unkA07[0x1];
    s32 unkA08; // A08
    u8 unkA0C[0x4];
};

extern sead::SafeString sNpcBlacksmithWifeUraAfterGameOverTalk;
extern NpcAnimEntry sNpcBlacksmithWifeUraAnimTable[3];
extern NpcParam sNpcBlacksmithWifeUraParam;
