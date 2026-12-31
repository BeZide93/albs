#pragma once

#include "Layout/InOutWidgetTypes.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class AnimLayout;
class GameTextBox;
class MessageWriter;

// One of the answers that a talk window offers.
// 0x7c bytes, as far as is known
class TalkButton : public InOutWidget
{
public:
    enum State {
        cState_ToIdle = 0,
        cState_Idle = 1,
        cState_ToSelected = 2,
        cState_Selected = 3,
        cState_Decide = 4,
        cState_Decided = 5,
    };

    SEAD_RTTI_OVERRIDE(TalkButton, InOutWidget);
    TalkButton(AnimLayout* parent, const sead::SafeString& name); // 00425D24
    virtual void updateWait(); // 004258DC v28
    virtual void startOut(); // 004259E4 v2C
    virtual void onHidden(); // 00425CC8 v34
    void executeToIdle(); // 0042599C
    void enterToIdle(); // 00425B24
    void enterIdle(); // 004259EC
    void executeIdle(); // 00425D20
    void enterToSelected(); // 00425BCC
    void executeToSelected(); // 00425B48
    void enterSelected(); // 00425BAC
    void executeSelected(); // 00425A04
    void exitSelected(s32 next); // 00425B94
    void enterDecide(); // 00425A34
    void executeDecide(); // 00425954
    void enterDecided(); // 00425B90
    void executeDecided(); // 004259E8
    void selectAtOnce(); // 00231320
    void reset(); // 00425BEC
    void setText(MessageWriter* writer); // 00425C38
    bool isDeciding(); // 00570138
    bool isDecided(); // 0057014C

    StateMachine<TalkButton> mStateMachine; // 38
    LayoutAnim mAnim; // 5C
    LayoutAnim mLoopAnim; // 68
    GameTextBox* mText; // 74
    bool mIsYes; // 78
    bool mIsEnabled; // 79
    u8 unk7A[0x2];
};
