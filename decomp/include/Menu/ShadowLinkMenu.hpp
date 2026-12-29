#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

class C_006F1BC0;
class SRCJudge;
class SRCMainSystemBase;
class SRCMedalWindow;
class SRCRecordListWindow;
class SRCResult;
class SRCResultTimeUp;
class SRCSetting;
class SRCSettingBottom;
class SRCSettingTop;
class SRCShadowLinkInfo;
class SRCSignBoard;
class SRCStart;
class SRCTimeUp;

// 0x48 bytes
class ShadowLinkMenu : public sead::IDisposer
{
public:
    ShadowLinkMenu(); // 0014D78C
    ~ShadowLinkMenu(); // 004A151C
    void exitCourse(); // 0014D134
    void prepareCourse(); // 0014D328
    void prepareStage(); // 0014D244
    void showCountdown(s16 index); // 0014D1C0
    void hideCountdown(); // 0014D1EC
    void showResult(s32 rupees, bool isClosing); // 0014D218
    void showMedals(u32* newMedals); // 0014D550
    void showWin(); // 0014D5E8
    void showDraw(bool isTimeUp); // 0014D644
    void showLose(bool isTimeUp); // 0014D668
    void showResultTimeUp(bool isShadowLink); // 0014D68C
    bool isResultDone(); // 00520DF0
    bool isMedalsDone(); // 00520E08
    bool isResultTimeUpDone(); // 00520EAC
    void openSettingBottom(); // 0014D494
    void openSetting(SRCSetting* setting); // 0014D4E8
    void closeSettingBottom(); // 0014D4FC
    void openRecordList(); // 0014D594
    void openShadowLinkInfo(); // 0014D604
    void closeShadowLinkInfo(); // 0014D630
    bool isRecordListDone(); // 00520E34
    void exitStage(); // 0014D6CC
    bool isSettingBottomShown(); // 00520E60

    bool mNeedsSetting; // 10
    bool mNeedsSignBoard; // 11
    bool mNeedsShadowLinkInfo; // 12
    u8 unk13; // 13
    SRCSettingTop* mSettingTop; // 14
    SRCSettingBottom* mSettingBottom; // 18
    SRCJudge* mJudge; // 1C
    SRCMainSystemBase* mMainSystemBase; // 20
    SRCStart* mStart; // 24
    SRCSignBoard* mSignBoard; // 28
    SRCShadowLinkInfo* mShadowLinkInfo; // 2C
    SRCRecordListWindow* mRecordList; // 30
    SRCResult* mResult; // 34
    SRCMedalWindow* mMedalWindow; // 38
    SRCTimeUp* mTimeUp; // 3C
    C_006F1BC0* unk40; // 40
    SRCResultTimeUp* mResultTimeUp; // 44
};
