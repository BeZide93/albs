#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class GameOverButton;
class GameTextBox;
class MessageWriter;

// 0xd0 bytes
class GameOver : public LayoutWindow
{
public:
    enum State {
        cState_Wait = 0,
        cState_BtnIn = 1,
        cState_SelectCnt = 2,
        cState_SelectEnd = 3,
        cState_BtnOutCnt = 4,
        cState_RentItemBack = 5,
        cState_BtnInCnt = 6,
        cState_SelectDungeon = 7,
        cState_SelectHome = 8,
        cState_BtnOutEnd = 9,
        cState_BtnInEnd = 10,
        cState_SelectOK = 11,
        cState_SelectCancel = 12,
        cState_BtnOutCancel = 13,
        cState_End = 14,
    };

    SEAD_RTTI_OVERRIDE(GameOver, LayoutWindow);
    GameOver(); // 0046C0FC
    virtual void startIn(); // 0046AB44 v14
    virtual void startWait(); // 0046AB0C v24
    virtual void updateWait(); // 0046AA94 v28
    virtual void startOut(); // 0046ACD8 v2C
    virtual bool isOutDone(); // 0046AC50 v30
    virtual void onHidden(); // 0046C018 v34
    void enterWait(); // 0046ADC0
    void executeWait(); // 0046C0C8
    void enterBtnIn(); // 0046B010
    void executeBtnIn(); // 0046AA40
    void enterSelectCnt(); // 0046BBDC
    void executeSelectCnt(); // 0046B100
    void enterSelectEnd(); // 0046BC68
    void executeSelectEnd(); // 0046B2C0
    void enterBtnOutCnt(); // 0046BAE4
    void executeBtnOutCnt(); // 0046AF74
    void enterRentItemBack(); // 0046BEF0
    void executeRentItemBack(); // 0046B8E8
    void enterBtnInCnt(); // 0046B5B8
    void executeBtnInCnt(); // 0046AD44
    void enterSelectDungeon(); // 0046BF88
    void executeSelectDungeon(); // 0046BCF4
    void enterSelectHome(); // 0046BE28
    void executeSelectHome(); // 0046B3E0
    void enterBtnOutEnd(); // 0046BBC8
    void executeBtnOutEnd(); // 0046AFC8
    void enterBtnInEnd(); // 0046B6E0
    void executeBtnInEnd(); // 0046AD98
    void enterSelectOK(); // 0046B85C
    void executeSelectOK(); // 0046ADCC
    void enterSelectCancel(); // 0046BEFC
    void executeSelectCancel(); // 0046B9C8
    void enterBtnOutCancel(); // 0046BEB4
    void executeBtnOutCancel(); // 0046B570
    void enterEnd(); // 0046AD30
    void executeEnd(); // 0046C014
    void playEndAnim(); // 0046B55C

    LayoutAnim mButtonAnim; // 74
    LayoutAnim mWindowAnim; // 80
    LayoutAnim mEndAnim; // 8C
    StateMachine<GameOver> mStateMachine; // 98
    GameOverButton* mButtons[2]; // BC
    u8 mResult; // C4
    bool mIsWaiting; // C5
    bool mIsRentItemBackDone; // C6
    u8 unkC7[0x1];
    GameTextBox* mWindowText; // C8
    MessageWriter* mMessageWriter; // CC
};
