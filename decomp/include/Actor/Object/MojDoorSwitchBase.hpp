#pragma once

#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/SwitchDoorBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Event;

// A door that flags of the room open and close. States: 0 OpenStay, 1 WaitClosed, 2 Close, 3 TurnBack, 4 CloseStay, 5 WaitOpened, 6 Open.
// 0x51c bytes
class MojDoorSwitchBase : public SwitchDoorBase
{
public:
    enum State {
        cState_OpenStay = 0,
        cState_WaitClosed = 1,
        cState_Close = 2,
        cState_TurnBack = 3,
        cState_CloseStay = 4,
        cState_WaitOpened = 5,
        cState_Open = 6,
    };

    SEAD_RTTI_OVERRIDE(MojDoorSwitchBase, SwitchDoorBase);
    MojDoorSwitchBase(ActorParam* param); // 00332D8C
    ~MojDoorSwitchBase(); // 0033395C
    virtual void onEventCalc(Event* event); // 0033276C v28
    virtual bool isInRange(); // 00332840 v34
    void executeOpenStay(); // 003322EC
    void enterOpenStay(); // 00332710
    void selectEventDoors(); // 00332880
    void findPartners(s32 actorId); // 00332970
    void addPartnersToEvent(); // 00332AB8
    void requestPartners(); // 00332B3C
    void makePartnersFollowers(); // 00332BFC
    void enterWaitClosed(); // 00332838
    void executeWaitClosed(); // 00332680
    void enterClose(); // 003325A0
    void executeClose(); // 003320F4
    void exitClose(s32 next); // 00332594
    void enterTurnBack(); // 00332768
    void executeTurnBack(); // 003323DC
    void enterCloseStay(); // 003327FC
    void executeCloseStay(); // 003324CC
    void enterWaitOpened(); // 0033283C
    void executeWaitOpened(); // 003326C8
    void enterOpen(); // 0033222C
    void executeOpen(); // 00332CC8
    void exitOpen(s32 next); // 00332220

    StateMachine<MojDoorSwitchBase> mStateMachine; // 4C0
    Timer mTimer; // 4E4
    u8 unk4F0[0xc];
    s32 mPartnerIds[4]; // 4FC
    s32 mOpenEventDoorId; // 50C
    s32 mCloseEventDoorId; // 510
    bool mIsEventRequested; // 514
    bool mIsOpenSoundOn; // 515
    bool mIsOpenEventDone; // 516
    bool mIsCloseEventDone; // 517
    bool mHasPartners; // 518
    bool mIsEventLong; // 519
    u8 unk51A[0x2];
};

inline MojDoorSwitchBase::~MojDoorSwitchBase()
{

}
