#pragma once

#include "Layout/LayoutWindow.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class SRCRecordCompleteWindow;
class SRCRecordList;

// Shows the medals just earned for StreetPass, one after the other: scrolls to it, turns it over, counts it.
// 0x120 bytes
class SRCMedalWindow : public LayoutWindow
{
public:
    enum State {
        cState_MoveWait = 0,
        cState_Change = 1,
        cState_Stay = 2,
        cState_Complete = 3,
    };

    SEAD_RTTI_OVERRIDE(SRCMedalWindow, LayoutWindow);
    SRCMedalWindow(); // 00480DE4
    virtual void startIn(); // 004809EC v14
    virtual void startWait(); // 004809D0 v24
    virtual void updateWait(); // 00480958 v28
    virtual void startOut(); // 00480B14 v2C
    void executeMoveWait(); // 00480B94
    void enterMoveWait(); // 00480D58
    void enterChange(); // 00480C00
    void executeChange(); // 00480A60
    void executeStay(); // 00480DB8
    void enterComplete(); // 00480CDC
    void executeComplete(); // 00480B74
    void open(u32* medals, u32* newMedals); // 00480C60

    StateMachine<SRCMedalWindow> mStateMachine; // 74
    LayoutWindow mCountWindow; // 98
    SRCRecordList* mList; // 10C
    SRCRecordCompleteWindow* mCompleteWindow; // 110
    u32 mNewMedals[2]; // 114
    s32 mMedal; // 11C
};
