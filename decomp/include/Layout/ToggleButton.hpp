#pragma once

#include "Layout/InOutWidgetTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class AnimLayout;
class LayoutWidget;
struct S_002BFF00_0;
struct S_002BFF00_8;
struct S_C_006DBA50_38;
class ToggleButton;
class TouchArea;
namespace nw { namespace lyt { class Pane; } }
namespace sead { class ControllerBase; }

// Where a widget can be touched and what the pen does there. mFlags: 8 touched, 10h let go inside, 20h let go outside, 40h can be touched.
// 0x20 bytes, as far as is known
class TouchArea
{
public:
    TouchArea(); // 002C0294
    void reset(); // 002C00A8
    nw::lyt::Pane* findPane(const sead::SafeString& name); // 005438D8
    void connect(LayoutWidget* widget, AnimLayout* layout); // 002C00D4
    bool canBeTouched(); // 005438EC
    bool updateTouch(bool isTouched, bool isTouchStarted, sead::Vector2f* position); // 002BFF00
    bool updateButtons(sead::ControllerBase* pad); // 002C0174
    bool updateShortcutButtons(sead::ControllerBase* pad); // 002C020C

    LayoutWidget* mWidget; // 0
    nw::lyt::Pane* mPane; // 4
    s32 mTouchFrames; // 8
    s32 mButtons; // C
    s32 mShortcutButtons; // 10
    u8 mPriority; // 14
    u8 unk15[0x1];
    u16 mFlags; // 16
    s32 unk18; // 18
    s32 unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_C_006DBA50_38
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002BFF00_8
{
    u8 unk0[0x4];
};

// 0xf bytes, as far as is known
struct S_002BFF00_0
{
    u8 unk0[0xd];
    u8 unkD; // D
    u8 unkE; // E
};

// A button of the lower screen that stays on until it is touched again.
// 0x60 bytes, as far as is known
class ToggleButton : public InOutWidget
{
public:
    enum State {
        cState_Idle = 0,
        cState_Push = 1,
        cState_Pop = 2,
        cState_Invalid = 3,
    };

    SEAD_RTTI_OVERRIDE(ToggleButton, InOutWidget);
    ToggleButton(); // 002BFBF0
    virtual void startIn(); // 002BF8B4 v14
    virtual void updateWait(); // 002BF834 v28
    virtual void startOut(); // 002BF934 v2C
    virtual void onHidden(); // 002BFB18 v34
    virtual s32 vf3C() { return 0; } // never called: not in the game, v3C
    virtual void showOff(); // 002BFA18 v40
    virtual void playPushOff(); // 002BFAC0 v44
    virtual void playReleaseOff(); // 002BFA90 v48
    virtual void playTurnOn(); // 002BFA94 v4C
    virtual void showOn(); // 002BF988 v50
    virtual void playPushOn(); // 002BFA8C v54
    virtual void playReleaseOn(); // 002BFA88 v58
    virtual void playTurnOff(); // 002BFAC4 v5C
    virtual void showInvalid(); // 002BFABC v60
    virtual bool isAnimPlaying(); // 002BFA80 v64
    void turnOff(bool isEnabled); // 002BF950
    void enterIdle(); // 002BFA1C
    void executeIdle(); // 002BFB44
    void enterPush(); // 002BFA60
    void executePush(); // 002BFB90
    void enterPop(); // 002BF98C
    void executePop(); // 002BFAC8
    void enterInvalid(); // 002BFA98
    void executeInvalid(); // 002BFA14
    void turnOn(bool isEnabled); // 002BF8D4

    StateMachine<ToggleButton> mStateMachine; // 38
    bool mIsEnabled; // 5C
    bool mIsOn; // 5D
    bool mIsDecided; // 5E
    bool mIsToggled; // 5F
};

s32 compareTouchAreas(TouchArea* a, TouchArea* b); // 002C0028
