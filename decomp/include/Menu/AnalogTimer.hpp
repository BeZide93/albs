#pragma once

#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Math/Vector.hpp"
#include "Menu/C_006F8080.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class Pane; } }

// The clock in the race of the minigame: a meter that empties, and a warning in the last quarter.
// 0xd4 bytes
class AnalogTimer : public LayoutWindow, public C_006F8080
{
public:
    enum State {
        cState_Meter = 0,
        cState_TimeUp = 1,
    };

    SEAD_RTTI_OVERRIDE(AnalogTimer, LayoutWindow);
    AnalogTimer(); // 00480498
    virtual void startIn(); // 00480310 v14
    virtual void updateWait(); // 00480298 v28
    void executeMeter(); // 004801E0
    void enterMeter(); // 0048034C
    void enterTimeUp(); // 0048039C
    void executeTimeUp(); // 0048032C
    void showTimeUp(); // 00480484

    StateMachine<AnalogTimer> mStateMachine; // 78
    LayoutAnim mAttentionAnim; // 9C
    LayoutAnim mMeterAnim; // A8
    EventPlayer* mEventPlayer; // B4
    sead::Vector3f mEffectPosition; // B8
    xlink::HandleELink mDisappearEffect; // C4
    nw::lyt::Pane* mAllPane; // CC
    f32 mMeterFrames; // D0
};
