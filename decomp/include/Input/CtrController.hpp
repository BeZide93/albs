#pragma once

#include "Input/Controller.hpp"
#include "Types.hpp"

namespace nn { namespace hid { class AnalogStickClamper; } }
namespace nn { namespace hid { class Pad; } }
namespace nn { namespace hid { class PadReader; } }
namespace nn { namespace hid { class PadStatus; } }
namespace sead { class ControllerMgr; }
namespace sead { class CtrController; }

// Cuts the dead zone and the edge off what the Circle Pad says. The mode decides on the shape: 0 circle, 1 cross, 2 the smallest dead zone.
// 0x24 bytes, as far as is known
class nn::hid::AnalogStickClamper
{
public:
    void initialize(); // 003D4CD4
    void limitRanges(); // 003D4978
    void clamp(s16* outX, s16* outY, s32 x, s32 y); // 003D4C40
    void normalizeStickWithScale(f32* outX, f32* outY, s16 x, s16 y); // 003D49C4

    s16 mMinOfCircle; // 0
    s16 mMinOfCross; // 2
    s16 mMinOfMinimum; // 4
    s16 mMaxOfCircle; // 6
    s16 mMaxOfCross; // 8
    s16 mMaxOfMinimum; // A
    u8 mClampMode; // C
    u8 unkD[0x1];
    s16 mThreshold; // E
    f32 mScale; // 10
    f32 mLength; // 14
    f32 mLengthSpeed; // 18
    f32 mRawLength; // 1C
    f32 mRawLengthSpeed; // 20
};

// 0x40 bytes, as far as is known
class nn::hid::PadReader
{
public:
    PadReader(nn::hid::Pad* pad); // 003D5684
    bool readLatest(nn::hid::PadStatus* out); // 003D3800
    void normalizeStickWithScale(f32* outX, f32* outY, s16 x, s16 y); // 003D566C

    nn::hid::Pad* mPad; // 0
    s32 mIndex; // 4
    u32 mLatestHold; // 8
    nn::hid::AnalogStickClamper mStickClamper; // C
    bool mIsFirstRead; // 30
    u8 unk31[0x7];
    s32 mTick[2]; // 38
};

// The console's own buttons, Circle Pad and touch screen as a sead controller.
// 0x15c bytes
class sead::CtrController : public sead::Controller
{
public:
    CtrController(sead::ControllerMgr* mgr); // 0048D77C
    virtual void calcImpl(); // 0048D4B4 v18

};
