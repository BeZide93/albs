#pragma once

#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/SwitchDoorBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class CameraEvent;
class Event;
class MojDoorHolocaust;
struct S_00304BBC_4E4;
struct S_MojDoorHolocaust_4C0;
struct S_MojDoorHolocaust_50C;

// 0x4 bytes, as far as is known
struct S_MojDoorHolocaust_4C0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MojDoorHolocaust_50C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00304BBC_4E4
{
    u8 unk0[0x4];
};

// Shuts behind the player for a fight and opens when all monsters of the room are beaten. One of the doors of a room leads, the others follow it.
// 0x520 bytes
class MojDoorHolocaust : public SwitchDoorBase
{
public:
    enum State {
        cState_OpenStay = 0,
        cState_Close = 1,
        cState_TurnBack = 2,
        cState_CloseStay = 3,
        cState_WaitOpened = 4,
        cState_Open = 5,
    };

    SEAD_RTTI_OVERRIDE(MojDoorHolocaust, SwitchDoorBase);
    MojDoorHolocaust(ActorParam* param); // 00304C64
    ~MojDoorHolocaust(); // 00305718
    virtual void calc(); // 00304AEC v1C
    virtual void onEventCalc(Event* event); // 00304610 v28
    virtual bool isInRange(); // 00304834 v34
    void executeOpenStay(); // 00304350
    void enterOpenStay(); // 0030460C
    void findOtherDoors(); // 00304878
    void addOtherDoorsToEvents(); // 003049A8
    void makeOtherDoorsFollow(); // 00304A18
    void executeClose(); // 0030426C
    void executeTurnBack(); // 003043B4
    void enterCloseStay(); // 00304808
    void executeCloseStay(); // 0030441C
    void exitCloseStay(s32 next); // 00304804
    void enterWaitOpened(); // 00304830
    void executeWaitOpened(); // 003045CC
    void enterOpen(); // 003042B8
    void executeOpen(); // 00304BBC

    StateMachine<MojDoorHolocaust> mStateMachine; // 4C0
    Timer mOpenTimer; // 4E4
    s32 mLeaderId; // 4F0
    s32 mOtherDoorIds[4]; // 4F4
    s16 mBgmKind; // 504
    u8 unk506[0x2];
    CameraEvent* mCameraEvent; // 508
    Timer mCameraTimer; // 50C
    bool mIsEventWanted; // 518
    bool mIsOpenSoundPlayed; // 519
    bool mIsOpenedByRequest; // 51A
    bool mHasFoundOtherDoors; // 51B
    bool mIsCloseEventWanted; // 51C
    bool mIsCameraRunning; // 51D
    bool mStartsOpen; // 51E
    u8 unk51F[0x1];
};
