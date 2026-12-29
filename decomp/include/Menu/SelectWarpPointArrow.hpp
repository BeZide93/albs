#pragma once

#include "Layout/InOutWidgetTypes.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class AnimLayout;

// An arrow beside the name of the warp point: it stays lit while its buttons are held.
// 0x6c bytes
class SelectWarpPointArrow : public InOutWidget
{
public:
    enum State {
        cState_Wait = 0,
        cState_OnAnim = 1,
        cState_OnWait = 2,
        cState_Decide = 3,
    };

    SEAD_RTTI_OVERRIDE(SelectWarpPointArrow, InOutWidget);
    SelectWarpPointArrow(AnimLayout* layout, const sead::SafeString& paneName, s32 buttons); // 00489680
    virtual void startIn(); // 00489460 v14
    virtual void updateWait(); // 004893E8 v28
    void enterWait(); // 0048959C
    void executeWait(); // 0048967C
    void enterOnAnim(); // 0048960C
    void executeOnAnim(); // 004894A4
    void enterOnWait(); // 00489648
    void executeOnWait(); // 00489534
    void enterDecide(); // 004895D0
    void executeDecide(); // 0048947C

    LayoutAnim mAnim; // 38
    StateMachine<SelectWarpPointArrow> mStateMachine; // 44
    s32 mButtons; // 68
};
