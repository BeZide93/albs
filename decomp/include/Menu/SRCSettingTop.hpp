#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class SRCSetting;
class ShadowLinkPanel;
class ShadowLinkSettingModel;
namespace nw { namespace lyt { class Pane; } }

// The upper window for setting up the own Shadow Link for StreetPass: its two items and its model.
// 0xf4 bytes
class SRCSettingTop : public LayoutWindow
{
public:
    enum State {
        cState_Idle = 0,
        cState_ChangeWait = 1,
        cState_WaitFrame = 2,
        cState_ItemSelect = 3,
        cState_ItemRefresh = 4,
        cState_BoardChange = 5,
        cState_DecidePause = 6,
    };

    SEAD_RTTI_OVERRIDE(SRCSettingTop, LayoutWindow);
    SRCSettingTop(); // 00470A94
    virtual void update(); // 0047087C v0C
    virtual void startIn(); // 0046FC74 v14
    virtual void startWait(); // 0046FBAC v24
    virtual void updateWait(); // 0046FA00 v28
    virtual void startOut(); // 0047000C v2C
    virtual void onHidden(); // 004708EC v34
    virtual void leave(); // 004705FC v44
    virtual void resetTouchAreas(); // 004704E4 v48
    void enterIdle(); // 0047009C
    void showSetting(s32 showsAll); // 0047061C
    void executeIdle(); // 00470980
    void enterChangeWait(); // 004704E8
    void executeChangeWait(); // 004700C0
    void executeWaitFrame(); // 004700AC
    void executeItemSelect(); // 004701B8
    void enterItemRefresh(); // 00470544
    void executeItemRefresh(); // 00470498
    void enterBoardChange(); // 00367DAC
    void executeBoardChange(); // 0047031C
    void enterDecidePause(); // 00427930
    void executeDecidePause(); // 0047035C
    void open(SRCSetting* setting); // 0046FFCC

    StateMachine<SRCSettingTop> mStateMachine; // 74
    ShadowLinkSettingModel* mModel; // 98
    LayoutAnim mLoopAnim; // 9C
    LayoutAnim mHeartOneLineAnim; // A8
    LayoutAnim mHeartTwoLinesAnim; // B4
    LayoutAnim mButtonAnim; // C0
    LayoutAnim mChangeAnim; // CC
    s32 mRankAnimNum; // D8
    LayoutAnim* mRankAnims; // DC
    ShadowLinkPanel* mPanel; // E0
    SRCSetting* mSetting; // E4
    nw::lyt::Pane* mPowerUpSwordPane; // E8
    u8 mCursorPosition; // EC
    bool mHasPouch; // ED
    bool mWasClearing; // EE
    u8 mSelectedItem; // EF
    s32 mModelAngle; // F0
};
