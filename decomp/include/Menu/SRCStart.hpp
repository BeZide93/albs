#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ShadowLinkPanel;
namespace nw { namespace lyt { class Pane; } }

// The upper screen before a fight with a shadow Link: who it is and what they have.
// 0xd8 bytes
class SRCStart : public LayoutWindow
{
public:
    enum State {
        cState_Wait = 0,
        cState_InInfo = 1,
        cState_InfoWait = 2,
    };

    SEAD_RTTI_OVERRIDE(SRCStart, LayoutWindow);
    SRCStart(); // 0047DF20
    virtual void startIn(); // 0047DCC0 v14
    virtual void updateWait(); // 0047DC48 v28
    virtual void onHidden(); // 0047DF04 v34
    void showOpponent(); // 0047DD44
    void executeWait(); // 0047DF1C
    void enterInInfo(); // 0047DD20
    void executeInInfo(); // 0047DCF4
    void executeInfoWait(); // 0047DD1C
    void startInfo(); // 0047DD30

    StateMachine<SRCStart> mStateMachine; // 74
    LayoutAnim mLoopAnim; // 98
    LayoutAnim mInfoAnim; // A4
    LayoutAnim mHeartOneLineAnim; // B0
    LayoutAnim mHeartTwoLinesAnim; // BC
    s32 mLevelAnimNum; // C8
    LayoutAnim* mLevelAnims; // CC
    ShadowLinkPanel* mPanel; // D0
    nw::lyt::Pane* mPowerUpSwordPane; // D4
};
