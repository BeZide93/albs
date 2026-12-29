#pragma once

#include "Input/ControllerWrapperBase.hpp"
#include "Types.hpp"

namespace sead { class ControllerWrapper; }

// Nintendo's sead::ControllerWrapper: takes each of its buttons from the button of the real controller that its table names.
// 0x190 bytes, as far as is known
class sead::ControllerWrapper : public sead::ControllerWrapperBase
{
public:
    ControllerWrapper(); // 0049481C
    ~ControllerWrapper(); // 0049484C
    virtual void calc(u32 prevHold, bool wasPointerOn); // 004946A4 v10
    void setPadConfig(s32 bitNum, u8* config, bool enablesStickCross); // 004945FC

    u8 unk150[0x20];
    u8 mPadConfig[32]; // 170
};

inline sead::ControllerWrapper::~ControllerWrapper()
{

}
