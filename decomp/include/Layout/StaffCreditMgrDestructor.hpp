#pragma once

#include "Types.hpp"

class PlayRecord;
class PlayRecordWindow;
class StaffCredit;
class StaffCreditFade;
namespace sead { class Heap; }

// The windows of the staff credits (kind 0) and of the play record after them (kind 1).
// 0x24 bytes, as far as is known
class StaffCreditMgr
{
public:
    virtual ~StaffCreditMgr(); // 0029E57C v00
    bool isTitleDone(); // 00541604
    static StaffCreditMgr* createInstance(sead::Heap* heap); // 0029E244
    void showHardModeMessage(bool isFirstTime); // 0029E2CC
    void closeStaffCredit(); // 0029E36C
    void openPlayRecord(); // 0029E380
    bool isPlayRecordOfHardMode(); // 005415F4
    bool isMessageClosed(); // 0054161C
    bool isStaffCreditClosed(); // 00541648
    bool isPlayRecordDone(); // 0054168C
    bool areNamesDone(); // 00541674
    void startRights(); // 0029E358
    void fadeIn(); // 0029E208
    void closeFade(); // 0029E21C
    void showStaffCredit(); // 0029E230
    void startStaffCredit(); // 0029E394
    void setFadeRate(f32 rate); // 0029E3A8
    void unload(); // 0029E40C
    void load(s32 kind); // 0029E454
    bool isFadeShown(); // 0029E528
    bool isFadeHidden(); // 0029E550

    u8 unk4[0x10];
    StaffCredit* mStaffCredit; // 14
    StaffCreditFade* mFade; // 18
    PlayRecordWindow* mRecordWindow; // 1C
    PlayRecord* mRecordCount; // 20
};
