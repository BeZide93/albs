#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class MessageWriter;
class NumberWidget;
namespace nw { namespace lyt { class TextBox; } }

// The result of Hyrule Hotfoot: the time that was left and the rupees that it is worth, counted up digit by digit.
// 0xf0 bytes
class GiriGiriResult : public LayoutWindow
{
public:
    enum State {
        cState_Wait = 0,
        cState_Count = 1,
        cState_EndWait = 2,
        cState_Bonus = 3,
    };

    SEAD_RTTI_OVERRIDE(GiriGiriResult, LayoutWindow);
    GiriGiriResult(); // 00483908
    virtual void startIn(); // 00482E1C v14
    virtual void updateWait(); // 00482DA4 v28
    virtual void startOut(); // 00483044 v2C
    void enterWait(); // 00483610
    void calcCountSpeed(); // 00483614
    void setUp(); // 0048371C
    void executeWait(); // 00483904
    void enterCount(); // 004836BC
    void executeCount(); // 00482D70
    void enterEndWait(); // 004836D8
    void executeEndWait(); // 00483064
    void enterBonus(); // 00483698
    void executeBonus(); // 00482BF0
    void startBonus(f32 rate); // 00482B8C
    void countBonus(); // 004836E8
    void startCount(); // 00483708
    void setHasBonus(bool hasBonus); // 004836DC
    void playPosAnim(); // 004838F4
    bool isBonusShown(); // 0057B93C
    bool isReadyToCount(); // 0057B974
    bool isCountEnd(); // 0057B9A8
    bool updateCount(); // 00483084

    StateMachine<GiriGiriResult> mStateMachine; // 74
    LayoutAnim mStateAnim; // 98
    LayoutAnim mPosAnim; // A4
    LayoutAnim mLinkColorAnim; // B0
    MessageWriter* mMessageWriter; // BC
    nw::lyt::TextBox* mTimeText; // C0
    nw::lyt::TextBox* mResultText; // C4
    NumberWidget* mRupeeNumber; // C8
    f32 mShownDigits[4]; // CC
    u8 mDigitStep[4]; // DC
    sead::SafeString* mBonusLabel; // E0
    f32 mShownRupeeNum; // E4
    u16 mRupeeNum; // E8
    u16 mCountFrames; // EA
    bool mClosesAfterCount; // EC
    u8 unkED[0x3];
};
