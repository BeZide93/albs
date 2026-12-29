#pragma once

#include "Layout/InOutWidgetTypes.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class AnimLayout;
class CurrentHeartIcon;
struct S_C_006F7EA4_38;

// 0x4 bytes, as far as is known
struct S_C_006F7EA4_38
{
    u8 unk0[0x4];
};

// The one heart of a life gauge that shows quarters and beats.
// 0xa0 bytes
class CurrentHeartIcon : public InOutWidget
{
public:
    enum State {
        cState_Wait = 0,
        cState_Down = 1,
        cState_Up = 2,
    };

    SEAD_RTTI_OVERRIDE(CurrentHeartIcon, InOutWidget);
    CurrentHeartIcon(AnimLayout* parent, const sead::SafeString& name); // 004A4BD4
    virtual void startIn(); // 004A4AC4 v14
    virtual bool isInDone(); // 001B6AAC v18
    virtual void startWait(); // 004A4A0C v24
    virtual void updateWait(); // 004A4908 v28
    virtual void playRecoverSE(); // 00581314 v3C
    void enterWait(); // 004A4B38
    void executeWait(); // 004A4BA4
    void enterDown(); // 00231774
    void executeDown(); // 004A4B70
    void enterUp(); // 004A4AE0
    void executeUp(); // 004A4B3C
    void setLife(u8 life, bool isActive, bool playsSE); // 004A4860
    void setActive(bool isActive, f32 rate); // 004A4980

    StateMachine<CurrentHeartIcon> mStateMachine; // 38
    LayoutAnim mActiveAnim; // 5C
    LayoutAnim mWaitAnim; // 68
    LayoutAnim mLifeAnim; // 74
    LayoutAnim unk80; // 80
    LayoutAnim unk8C; // 8C
    f32 mLifeAnimRate; // 98
    u8 mLife; // 9C
    u8 mHeartFlags; // 9D
    u8 unk9E[0x2];
};
