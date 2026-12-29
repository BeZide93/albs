#pragma once

#include "Layout/LayoutWindow.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Epilogue;
struct S_C_006F3D5C_74;

// 0x4 bytes, as far as is known
struct S_C_006F3D5C_74
{
    u8 unk0[0x4];
};

// The last picture of the ending; after three seconds a button or a touch closes it.
// 0x9c bytes
class Epilogue : public LayoutWindow
{
public:
    enum State {
        cState_Wait = 0,
        cState_Input = 1,
        cState_End = 2,
    };

    SEAD_RTTI_OVERRIDE(Epilogue, LayoutWindow);
    Epilogue(); // 00485084
    virtual void updateWait(); // 00484FC8 v28
    void enterWait(); // 00485044
    void executeWait(); // 00485058
    void enterInput(); // 00485050
    void executeInput(); // 00484F7C
    void enterEnd(); // 00485040
    void executeEnd(); // 00485054

    StateMachine<Epilogue> mStateMachine; // 74
    u16 mWaitFrames; // 98
    u8 unk9A[0x2];
};

extern bool sAreTextCommandsDynamic;
