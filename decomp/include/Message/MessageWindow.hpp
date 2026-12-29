#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Message/KenjaKind.hpp"
#include "Message/MessageText.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ArrowIcon;
class MessageInfo;
class MessageWindow;
class MessageWriter;
struct S_0044121C;
struct S_0044121C_0;
struct S_00441330;

// 0x8 bytes, as far as is known
struct S_00441330
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x5c bytes, as far as is known
struct S_0044121C_0
{
    u8 unk0[0x50];
    s32 unk50; // 50
    u8 unk54[0x4];
    s32 unk58; // 58
};

// 0xb0 bytes, as far as is known
struct S_0044121C
{
    S_0044121C_0* unk0; // 0
    u8 unk4[0x9];
    s8 unkD; // D
    u8 unkE; // E
    u8 unkF[0x65];
    MessageWriter* unk74; // 74
    u8 unk78[0xc];
    u8 unk84; // 84
    u8 unk85[0x7];
    StateMachine<MessageWindow> unk8C; // 8C
};

// Base of the windows that write a message page by page, with a choice at its end if the message has one.
// 0xe4 bytes, as far as is known
class MessageWindow : public LayoutWindow
{
public:
    enum State {
        cState_cBaseState_Invalid = 0,
        cState_cBaseState_RunMsg = 1,
        cState_cBaseState_WaitNext = 2,
        cState_cBaseState_WaitChoice = 3,
        cState_cBaseState_EndMsg = 4,
        cState_cBaseState_Reset = 5,
    };

    SEAD_RTTI_OVERRIDE(MessageWindow, LayoutWindow);
    MessageWindow(const sead::SafeString& layoutName, const sead::SafeString& textPaneName, const sead::SafeString& arrowIconName); // 00441330
    ~MessageWindow(); // 0044191C
    virtual void update(); // 0012C7F8 v0C
    virtual void startIn(); // 00440CE4 v14
    virtual void startWait(); // 00440CC0 v24
    virtual void updateWait(); // 00440C48 v28
    virtual void startOut(); // 00440E38 v2C
    virtual void onHidden(); // 004412DC v34
    virtual void setPositionKind(u8 kind); // 00440E60 v4C
    virtual void setKenja(KenjaKind kenja); // 00441290 v50
    virtual void setName(s32 message) {} // never called: not in the game, v54
    virtual void setNameByLabel(const sead::SafeString& label); // 00441218 v58
    virtual void hideName() {} // never called: not in the game, v5C
    virtual void startSaveIcon(u8 loopNum); // 00440E5C v60
    virtual void endSaveIcon(); // 00440E68 v64
    virtual bool isSaveIconShown(); // 00573C14 v68
    virtual void onPageStart(); // 00441294 v6C
    virtual bool isSkipPressed(); // 00573BFC v70
    virtual void onPageEnd(); // 00441214 v74
    virtual void onChoiceStart(); // 00440EE4 v78
    virtual bool isChoiceReady(); // 00573C54 v7C
    virtual bool isDownPressed(); // 00573C24 v80
    virtual bool isUpPressed(); // 00573C5C v84
    virtual void onChoiceChange(s32 previous); // 00440EF4 v88
    virtual bool isChoiceDeciding(); // 00573C0C v8C
    virtual bool isChoiceDecided(); // 00573C1C v90
    virtual bool isChoiceShown(); // 00573C04 v94
    virtual void onReset(); // 00440E34 v98
    virtual bool isReady(); // 00573BF4 v9C
    virtual void shake(); // 00440EE0 vA0
    void executecBaseState_Invalid(); // 00440E64
    void entercBaseState_Invalid(); // 004411CC
    void entercBaseState_RunMsg(); // 00440F34
    void executecBaseState_RunMsg(); // 00440D04
    void exitcBaseState_RunMsg(s32 next); // 00440F14
    void entercBaseState_WaitNext(); // 004411D0
    void executecBaseState_WaitNext(); // 00440E6C
    void entercBaseState_WaitChoice(); // 004411F4
    void executecBaseState_WaitChoice(); // 00440FD0
    void entercBaseState_EndMsg(); // 00440F20
    void executecBaseState_EndMsg(); // 00440D00
    void entercBaseState_Reset(); // 00440EE8
    void executecBaseState_Reset(); // 00440C18
    void setNextMessage(MessageInfo* message); // 0044121C
    void setMessage(MessageInfo* message); // 00441278
    void clearChoice(); // 00440F00
    void setGetItemMessage(const sead::SafeString& label); // 0045F178
    void setMessage(const sead::SafeString& label); // 004289CC

    MessageText mText; // 74
    bool mHasBigText; // 84
    u8 unk85[0x3];
    u8 mPositionKind; // 88
    u8 mChoiceNum; // 89
    s8 mChoice; // 8A
    u8 unk8B[0x1];
    StateMachine<MessageWindow> mStateMachine; // 8C
    sead::FixedSafeString<32> mLayoutName; // B0
    ArrowIcon* mArrowIcon; // DC
    u16 mPageWaitFrames; // E0
    bool mWritesAtOnce; // E2
    bool mClosesAtEnd; // E3
};
