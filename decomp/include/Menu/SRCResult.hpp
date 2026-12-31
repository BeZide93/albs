#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class MessageInfo;
class MessageWriter;
class NumberWidget;
namespace nw { namespace lyt { class Pane; } }

// The reward after a battle with a shadow Link, which is counted over to the player's rupees.
// 0xdc bytes
class SRCResult : public LayoutWindow
{
public:
    enum State {
        cState_Counting = 0,
        cState_Finished = 1,
        cState_Idle = 2,
    };

    SEAD_RTTI_OVERRIDE(SRCResult, LayoutWindow);
    SRCResult(); // 00443A4C
    virtual void startIn(); // 00443854 v14
    virtual void updateWait(); // 004437DC v28
    void enterCounting(); // 0034C0AC
    void executeCounting(); // 0044390C
    void enterFinished(); // 00443A38
    void executeFinished(); // 0044395C
    void executeIdle(); // 00443A48
    void show(s32 reward, bool isClosing); // 0044399C
    bool isDone(); // 005742C4

    StateMachine<SRCResult> mStateMachine; // 74
    NumberWidget* mRewardCounter; // 98
    NumberWidget* mRupeeCounter; // 9C
    MessageWriter* mPlusRupeeWriter; // A0
    nw::lyt::Pane* mPlusRupeePane; // A4
    MessageInfo* mPlusRupeeMessage; // A8
    LayoutAnim mLevelAnim; // AC
    LayoutAnim mFinishedAnim; // B8
    LayoutAnim mClothesAnim; // C4
    s32 mRupeeNum; // D0
    s32 mReward; // D4
    bool mIsClosing; // D8
    u8 unkD9[0x3];
};
