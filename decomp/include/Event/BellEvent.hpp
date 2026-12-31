#pragma once

#include "Event/BellEventDelegate.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorBase;

// The bell: choosing a place on the map, being picked up by the witch on the broom, flying off, and arriving.
// 0x28c bytes
class BellEvent : public CameraEvent
{
public:
    enum State {
        cState_Wait = 0,
        cState_UI = 1,
        cState_SwingBell = 2,
        cState_Warp = 3,
        cState_TakeOff = 4,
        cState_End = 5,
        cState_Miss = 6,
    };

    SEAD_RTTI_OVERRIDE(BellEvent, CameraEvent);
    BellEvent(); // 00230174
    ~BellEvent(); // 002305D8
    virtual void start(); // 0022FF2C v10
    virtual bool calc(); // 001661DC v1C
    virtual void end(); // 001660B4 v20
    virtual void cancel(); // 0022FFA0 v24
    virtual bool isActorActive(ActorBase* actor); // 0053283C v2C
    void executeWait(); // 0023004C
    void enterUI(); // 0022FA14
    void executeUI(); // 0022FFE0
    void enterSwingBell(); // 0022FF04
    void executeSwingBell(); // 0022FE54
    void enterWarp(); // 0022FD8C
    void executeWarp(); // 00230050
    void exitWarp(s32 next); // 0022FD5C
    void enterTakeOff(); // 0022FE74
    void executeTakeOff(); // 0022FAE8
    void enterEnd(); // 00165E20
    void executeEnd(); // 00230044
    void enterMiss(); // 0022FD88
    void executeMiss(); // 00230048
    bool onFlowEvent(s32 kind); // 0022FA4C
    bool endMiss(); // 0022FA24

    MessageFlowPlayer mFlowPlayer; // 108
    StateMachine<BellEvent> mStateMachine; // 250
    bool mIsDeparture; // 274
    bool mHasMissed; // 275
    bool mHasFoundTelephone; // 276
    u8 unk277[0x1];
    s32 mMapleId; // 278
    BellEventDelegate mFlowDelegate; // 27C
};
