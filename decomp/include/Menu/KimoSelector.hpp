#pragma once

#include "Menu/KimoSelectorCancelDelegate.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/SelectButtonBase.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class AnimLayout;
class NumberWidget;
namespace nw { namespace lyt { class Pane; } }

// One kind of monster part in the menu of the potion shop: Up and Down choose how many to sell.
// 0x8c bytes
class KimoSelector : public SelectButtonBase
{
public:
    enum State {
        cState_Idle = 0,
        cState_ToSelect = 1,
        cState_Select = 2,
        cState_Count = 3,
        cState_Fixed = 4,
    };

    SEAD_RTTI_OVERRIDE(KimoSelector, SelectButtonBase);
    KimoSelector(AnimLayout* parent, const sead::SafeString& name); // 004A5DD8
    virtual void startWait(); // 004A5614 v24
    virtual void updateWait(); // 004A559C v28
    virtual bool isPressed(); // 005817AC v3C
    virtual bool isReady(); // 00532B98 v40
    virtual void setSelected(s32 isSelected); // 004A5838 v44
    virtual void select(); // 004A58FC v48
    virtual void deselect(); // 004A5C8C v4C
    virtual void press(); // 004A579C v50
    virtual bool isIdle(); // 00581694 v54
    virtual bool isFixed(); // 00581680 v58
    void executeIdle(); // 004A5D7C
    void executeToSelect(); // 004A59C8
    void enterSelect(); // 004A5D24
    void executeSelect(); // 004A5630
    void enterCount(); // 004A59F8
    void executeCount(); // 004A5290
    void enterFixed(); // 004A5C54
    void executeFixed(); // 004A555C
    void clearNum(); // 004A5D28
    void setChoosingNum(bool isChoosing); // 004A58B0
    void restoreNum(); // 004A5D48

    StateMachine<KimoSelector> mStateMachine; // 20
    NumberWidget* mNumberWidget; // 44
    nw::lyt::Pane* mUpArrowPane; // 48
    nw::lyt::Pane* mDownArrowPane; // 4C
    KimoSelectorCancelDelegate mCancelDelegate; // 50
    LayoutAnim mButtonAnim; // 60
    LayoutAnim mLoopAnim; // 6C
    LayoutAnim unk78; // 78
    s8 mNum; // 84
    s8 mPrevNum; // 85
    s8 mMaxNum; // 86
    bool mIsCountingUp; // 87
    bool mIsChoosingNum; // 88
    bool mIsLimitReached; // 89
    u8 unk8A[0x2];
};
