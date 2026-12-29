#pragma once

#include "Menu/LayoutAnim.hpp"
#include "Message/MessageWindow.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

struct S_C_006F4138_14C;
struct S_C_006F4138_E4;
class TalkButton;
class TalkWindow;
namespace nw { namespace lyt { class Pane; } }

// 0x4 bytes, as far as is known
struct S_C_006F4138_E4
{
    u8 unk0[0x4];
};

// 0x48 bytes, as far as is known
struct S_C_006F4138_14C
{
    u8 unk0[0x3c];
    f32 unk3C; // 3C
    s32 unk40; // 40
    u8 unk44; // 44
    u8 unk45[0x3];
};

// Message window for talks: three lines, the name of who speaks, up to four buttons for a choice.
// 0x154 bytes
class TalkWindow : public MessageWindow
{
public:
    enum State {
        cState_Invalid = 0,
        cState_WriteMsg = 1,
        cState_BtnIn = 2,
        cState_BtnWait = 3,
        cState_Branch = 4,
        cState_BtnOut = 5,
    };

    SEAD_RTTI_OVERRIDE(TalkWindow, MessageWindow);
    TalkWindow(s32 kind); // 00488234
    ~TalkWindow(); // 00488ACC
    virtual void startIn(); // 00487930 v14
    virtual void startWait(); // 004878F8 v24
    virtual void updateWait(); // 00487828 v28
    virtual void startOut(); // 00487A88 v2C
    virtual bool isOutDone(); // 00487A0C v30
    virtual void onHidden(); // 00441298 v34
    virtual void setPositionKind(u8 kind); // 00487AFC v4C
    virtual void setName(s32 message); // 00487F34 v54
    virtual void setNameByLabel(const sead::SafeString& label); // 004880F0 v58
    virtual void hideName(); // 00488208 v5C
    virtual void onPageStart(); // 0048817C v6C
    virtual bool isSkipPressed(); // 0057CB54 v70
    virtual void onPageEnd(); // 00487F04 v74
    virtual void onChoiceStart(); // 00487C64 v78
    virtual bool isChoiceReady(); // 0057CBF0 v7C
    virtual void onChoiceChange(s32 previous); // 00487DD4 v88
    virtual bool isChoiceDeciding(); // 0057CBA0 v8C
    virtual bool isChoiceDecided(); // 0057CBC8 v90
    virtual bool isChoiceShown(); // 0057CB90 v94
    virtual void onReset(); // 00487A74 v98
    virtual bool isReady(); // 0057CB44 v9C
    virtual void shake(); // 00487C28 vA0
    void executeInvalid(); // 00487C20
    void enterInvalid(); // 00487EDC
    void enterWriteMsg(); // 00487EE0
    void executeWriteMsg(); // 00487C24
    void enterBtnIn(); // 00487C78
    void executeBtnIn(); // 004877DC
    void enterBtnWait(); // 00487ED8
    void executeBtnWait(); // 00487C00
    void enterBranch(); // 00487E74
    void executeBranch(); // 00487988
    void enterBtnOut(); // 00487EB0
    void executeBtnOut(); // 0048798C

    StateMachine<TalkWindow> mTalkStateMachine; // E4
    LayoutAnim mActionAnim; // 108
    LayoutAnim mButtonAnim2; // 114
    LayoutAnim mButtonAnim3; // 120
    LayoutAnim mButtonAnim4; // 12C
    LayoutAnim* mButtonAnim; // 138
    TalkButton* mButtons[4]; // 13C
    nw::lyt::Pane* mNamePane; // 14C
    f32 mNamePaneWidth; // 150
};
