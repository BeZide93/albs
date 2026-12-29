#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Layout/StaffCreditText.hpp"
#include "Layout/StaffCreditTitle.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class MessageWriter;

// The names at the end of the game.
// 0x4c0 bytes
class StaffCredit : public LayoutWindow
{
public:
    enum State {
        cState_Wait = 0,
        cState_Title = 1,
        cState_Intro = 2,
        cState_Staff = 3,
        cState_Interval = 4,
        cState_Rights = 5,
        cState_Outro = 6,
        cState_End = 7,
    };

    SEAD_RTTI_OVERRIDE(StaffCredit, LayoutWindow);
    StaffCredit(); // 00445280
    virtual void update(); // 004451A8 v0C
    virtual void startIn(); // 00444AE0 v14
    virtual void updateWait(); // 00444A68 v28
    virtual void startOut(); // 00444BC0 v2C
    virtual bool isOutDone(); // 00444B6C v30
    virtual void onHidden(); // 0044520C v34
    void enterWait(); // 00444C04
    void executeWait(); // 00445250
    bool isTitleDone(); // 0057464C
    bool areNamesDone(); // 00574678
    void enterTitle(); // 00445080
    void executeTitle(); // 00444A34
    void enterIntro(); // 00444C68
    void executeIntro(); // 0044482C
    void enterStaff(); // 00444C88
    void executeStaff(); // 00444888
    void enterInterval(); // 00445118
    void executeInterval(); // 00444C14
    void enterRights(); // 0044508C
    void executeRights(); // 00444B08
    void enterOutro(); // 00444C78
    void executeOutro(); // 00444864
    void enterEnd(); // 00444C00
    void executeEnd(); // 004451A4

    StateMachine<StaffCredit> mStateMachine; // 74
    StaffCreditTitle mTitle; // 98
    StaffCreditText mTexts[12]; // C4
    MessageWriter* mMessageWriter; // 4B4
    u16 mTimer; // 4B8
    u8 mTextIndex; // 4BA
    u8 mCreditIndex; // 4BB
    bool mIsStartRequested; // 4BC
    bool mAreRightsWanted; // 4BD
    u8 unk4BE[0x2];
};
