#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"

class MessageWriter;
class SRCResultGauge;
namespace nw { namespace lyt { class Pane; } }

// The screen after a fight with a shadow Link that ran out of time: a gauge each for the damage that both have taken, and the reward.
// 0xf4 bytes
class SRCResultTimeUp : public LayoutWindow
{
public:
    enum State {
        cState_CountWait = 0,
        cState_Count = 1,
        cState_Finish = 2,
    };

    SEAD_RTTI_OVERRIDE(SRCResultTimeUp, LayoutWindow);
    SRCResultTimeUp(); // 004847A0
    virtual void startIn(); // 00484564 v14
    virtual void startWait(); // 00484534 v24
    virtual void updateWait(); // 004844BC v28
    virtual void startOut(); // 004846F4 v2C
    void setOpponent(bool isShadowLink); // 00484648
    void executeCountWait(); // 00484738
    void executeCount(); // 00484438
    void executeFinish(); // 004846E0

    StateMachine<SRCResultTimeUp> mStateMachine; // 74
    LayoutAnim mRewardAnim; // 98
    LayoutAnim mLevelAnim; // A4
    MessageWriter* mMessageWriter; // B0
    LayoutAnim mGaugeAnims[4]; // B4
    SRCResultGauge* mPlayerGauge; // E4
    SRCResultGauge* mShadowLinkGauge; // E8
    nw::lyt::Pane* mJiisanIcon; // EC
    nw::lyt::Pane* mShadowLinkIcon; // F0
};
