#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ArrowIcon;
class ShadowLinkPanel;
namespace nw { namespace lyt { class Pane; } }

// 0xd0 bytes
class SRCSignBoard : public LayoutWindow
{
public:
    enum State {
        cState_ArrowIn = 0,
        cState_Wait = 1,
        cState_LeaveDecide = 2,
        cState_GuideRemove = 3,
        cState_AskLeave = 4,
    };

    SEAD_RTTI_OVERRIDE(SRCSignBoard, LayoutWindow);
    SRCSignBoard(); // 00454394
    virtual void startIn(); // 00453CE0 v14
    virtual bool isInDone(); // 00453C40 v18
    virtual void startWait(); // 00453CC0 v24
    virtual void updateWait(); // 00453BC8 v28
    virtual bool isOutDone(); // 00453FE4 v30
    virtual void onHidden(); // 00454270 v34
    void executeArrowIn(); // 00454034
    void enterArrowIn(); // 004540BC
    void enterWait(); // 00454064
    void executeWait(); // 00454298
    void enterLeaveDecide(); // 00454180
    void executeLeaveDecide(); // 004540CC
    void enterGuideRemove(); // 0045415C
    void executeGuideRemove(); // 00454094
    void enterAskLeave(); // 004540F4
    void executeAskLeave(); // 00454060
    void closeWithAnim(); // 004541D8
    void close(); // 00453C78
    bool isAskingLeave(); // 00575C2C

    StateMachine<SRCSignBoard> mStateMachine; // 74
    ShadowLinkPanel* mPanel; // 98
    ArrowIcon* mArrowIcon; // 9C
    nw::lyt::Pane* mGuidePane; // A0
    LayoutAnim mPosAnim; // A4
    LayoutAnim mWindowAnim; // B0
    LayoutAnim mGuideAnim; // BC
    s32 mRankAnimNum; // C8
    LayoutAnim* mRankAnims; // CC
};
