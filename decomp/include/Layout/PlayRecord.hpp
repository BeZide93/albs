#pragma once

#include "Layout/LayoutWindow.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ArrowIcon;
class GameTextBox;
class MessageWriter;
class NumberWidget;
class PlayRecord;
struct S_C_006F314C_74;

// 0x4 bytes, as far as is known
struct S_C_006F314C_74
{
    u8 unk0[0x4];
};

// The numbers after the credits: rupees that were collected and how often the game was over.
// 0xb0 bytes
class PlayRecord : public LayoutWindow
{
public:
    enum State {
        cState_Wait = 0,
        cState_RupeeCount = 1,
        cState_RupeeFinish = 2,
        cState_DieCount = 3,
        cState_DieFinish = 4,
        cState_KeyWait = 5,
    };

    PlayRecord(); // 00473AD4
    virtual void startIn(); // 0047379C v14
    virtual void updateWait(); // 00473724 v28
    virtual void onHidden(); // 00473A9C v34
    void executeWait(); // 00473AB4
    void enterRupeeCount(); // 00473A7C
    void executeRupeeCount(); // 004739F8
    void executeRupeeFinish(); // 00473A3C
    void enterDieCount(); // 00473A5C
    void executeDieCount(); // 004739B0
    void executeDieFinish(); // 004739D8
    void enterKeyWait(); // 00473A20
    void executeKeyWait(); // 00473964

    StateMachine<PlayRecord> mStateMachine; // 74
    NumberWidget* mRupeeNumber; // 98
    NumberWidget* mGameOverNumber; // 9C
    ArrowIcon* mArrowIcon; // A0
    MessageWriter* mMessageWriter; // A4
    GameTextBox* mNameText; // A8
    bool mIsDone; // AC
    bool mIsHardMode; // AD
    u8 unkAE[0x2];
};

extern sead::SafeString sPlayRecordTLayoutName;
extern sead::SafeString sPlayRecordTAnimNames[4];
