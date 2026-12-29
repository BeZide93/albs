#pragma once

#include "Layout/InOutWidgetTypes.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"

class AnimLayout;

// The button that shows the other world on the map.
// 0x74 bytes
class MapSwitchButton : public InOutWidget
{
public:
    enum State {
        cState_Idle = 0,
        cState_Push = 1,
        cState_Pop = 2,
        cState_Invalid = 3,
    };

    SEAD_RTTI_OVERRIDE(MapSwitchButton, InOutWidget);
    MapSwitchButton(AnimLayout* parent, const sead::SafeString& name); // 0046A304
    virtual void startIn(); // 0046A0FC v14
    virtual void updateWait(); // 0046A084 v28
    virtual void startOut(); // 0046A118 v2C
    void enterIdle(); // 0046A168
    void executeIdle(); // 0046A2B0
    void enterPush(); // 0046A1B0
    void executePush(); // 0046A2D4
    void enterPop(); // 0046A140
    void executePop(); // 0046A25C
    void enterInvalid(); // 0046A230
    void executeInvalid(); // 0046A164
    void setTouchable(bool isTouchable); // 0046A1D4

    LayoutAnim mPushAnim; // 38
    LayoutAnim unk44; // 44
    StateMachine<MapSwitchButton> mStateMachine; // 50
};
