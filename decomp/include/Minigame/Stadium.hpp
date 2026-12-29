#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class DoButton;
class MessageWriter;
class NumberWidget;
namespace nw { namespace lyt { class Pane; } }

// The display of the rupee ball game: the balls left, the rupees won so far, and at the end how they go to the player's own.
// 0xd0 bytes
class Stadium : public LayoutWindow
{
public:
    enum State {
        cState_Game = 0,
        cState_ResultWait = 1,
        cState_ChangeResult = 2,
        cState_Payoff = 3,
        cState_GetRupee = 4,
        cState_Finished = 5,
    };

    SEAD_RTTI_OVERRIDE(Stadium, LayoutWindow);
    Stadium(); // 0046D150
    virtual void startIn(); // 0046CC4C v14
    virtual void updateWait(); // 0046CBD4 v28
    virtual void startOut(); // 0046CD94 v2C
    void enterGame(); // 0046CE10
    void executeGame(); // 0046D074
    void executeResultWait(); // 0046CE4C
    void enterChangeResult(); // 0046D008
    void executeChangeResult(); // 0046CE8C
    void executePayoff(); // 0046CD44
    void enterGetRupee(); // 0046CEB4
    void executeGetRupee(); // 0046CDE8
    void executeFinished(); // 0046CDD4
    void showResult(); // 0046CD30

    StateMachine<Stadium> mStateMachine; // 74
    LayoutAnim mResultAnim; // 98
    LayoutAnim mClothesAnim; // A4
    DoButton* mDoButton; // B0
    NumberWidget* mScoreCounter; // B4
    NumberWidget* mRupeeCounter; // B8
    MessageWriter* mMessageWriter; // BC
    nw::lyt::Pane* mBallNumPane; // C0
    s32 mScore; // C4
    s32 mRupeeNum; // C8
    s8 mBallNum; // CC
    u8 unkCD[0x3];
};
