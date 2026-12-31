#pragma once

#include "Library/Input/GyroscopeLowStatus.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_003D3BFC;
struct S_003D3BFC_;
struct S_003D3BFC_0;
struct S_003D3BFC___14C0;
struct S_003D3DB8;
struct S_003D4220_;
struct S_003D4DFC;
struct S_003D4DFC_;
struct S_003E5F2C_;
struct S_003E5F2C__;
struct S_003E60D4;
struct S_003E6100_;
struct S_003E6100__;
struct S_003E6274_;
struct S_003E6274__;
struct S_003E63E8_;
struct S_003E63E8__;
namespace nn { namespace hid { class Accelerometer; } }
namespace nn { namespace hid { class AccelerometerLifoRing; } }
namespace nn { namespace hid { class AccelerometerReader; } }
namespace nn { namespace hid { class AccelerometerStatus; } }
namespace nn { namespace hid { class Direction; } }
namespace nn { namespace hid { class GyroscopeLowLifoRing; } }
namespace nn { namespace hid { class GyroscopeReader; } }
namespace nn { namespace hid { class GyroscopeStatus; } }
namespace nn { namespace hid { class HidDevices; } }
namespace nn { namespace hid { class Pad; } }
namespace nn { namespace hid { class PadLifoRing; } }
namespace nn { namespace hid { class PadStatus; } }
namespace nn { namespace hid { class TouchPanel; } }
namespace nn { namespace hid { class TouchPanelLifoRing; } }
namespace nn { namespace hid { class TouchPanelReader; } }
namespace nn { namespace hid { class TouchPanelStatus; } }

// The buttons and the Circle Pad at one moment.
// 0x10 bytes, as far as is known
class nn::hid::PadStatus
{
public:
    void clear(); // 003D5650

    u32 mHold; // 0
    u32 mTrigger; // 4
    u32 mRelease; // 8
    s16 mStickX; // C
    s16 mStickY; // E
};

// 0x8 bytes, as far as is known
struct S_003E5F2C_
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
class nn::hid::Pad
{
public:
    s32 mEvent; // 0
    nn::hid::PadLifoRing* mRing; // 4
};

// 0x4 bytes, as far as is known
struct S_003D3BFC_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D3BFC
{
    S_003D3BFC_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D3BFC_0
{
    u8 unk0[0x4];
};

// Which way the console is turned: its three axes.
// 0x24 bytes, as far as is known
class nn::hid::Direction
{
public:
    sead::Vector3f mX; // 0
    sead::Vector3f mY; // C
    sead::Vector3f mZ; // 18
};

// How fast the console turns, how far it has turned, and which way it points.
// 0x3c bytes, as far as is known
class nn::hid::GyroscopeStatus
{
public:
    GyroscopeStatus(); // 003D48E4

    sead::Vector3f mSpeed; // 0
    sead::Vector3f mAngle; // C
    nn::hid::Direction mDirection; // 18
};

// Turns what the gyroscope measures into speed, angle and direction. The game never makes one.
// 0x1500 bytes, as far as is known
class nn::hid::GyroscopeReader
{
public:
    bool readLatest(nn::hid::GyroscopeStatus* out); // 003D3904
    void read(nn::hid::GyroscopeStatus* out, s32* outReadNum, s32 num); // 003D4220
    void updateDirection(); // 003D3A30
    void updateAxis(f32* outSpeed, s32* outSteadyNum, f32* drift, f32 scale, s32 value, s32* history); // 003D3BFC
    f32 reviseDirectionByAcceleration(nn::hid::Direction* direction, sead::Vector3f* acceleration); // 003D3DB8

    s32 mBufferedNum; // 0
    nn::hid::GyroscopeStatus mBuffered[32]; // 4
    bool mIsFirstRead; // 784
    u8 unk785[0x5b];
    nn::hid::GyroscopeStatus mStatus; // 7E0
    nn::hid::AccelerometerReader* mAccelerometerReader; // 81C
    sead::Vector3f mPreviousSpeed; // 820
    sead::Vector3f mSpeedChange; // 82C
    sead::Vector3f mSpeedScale; // 838
    f32 mDirectionStep; // 844
    f32 mAngleStep; // 848
    f32 unk84C; // 84C
    f32 unk850; // 850
    bool mIsZeroPlayEnabled; // 854
    bool mIsZeroDriftEnabled; // 855
    bool mIsDirectionRevised; // 856
    bool mIsRotationEnabled; // 857
    f32 mZeroPlayRadius; // 858
    f32 mZeroDriftRadius; // 85C
    s32 mZeroDriftCount; // 860
    f32 mZeroDriftPower; // 864
    f32 mDirectionRevisePower; // 868
    f32 mDirectionReviseRange; // 86C
    f32 mZeroPlayEffect; // 870
    f32 mZeroDriftEffect; // 874
    f32 mDirectionReviseEffect; // 878
    sead::Vector3f mZeroOffset; // 87C
    f64 mRawScale[3]; // 888
    f32 mDrift[3]; // 8A0
    s32 mHistoryIndex; // 8AC
    s32 mHistoryX[256]; // 8B0
    s32 mHistoryY[256]; // CB0
    s32 mHistoryZ[256]; // 10B0
    f32 mAxisFactor[3]; // 14B0
    u8 unk14BC[0x8];
    s32 mIndex; // 14C4
    s32 mTick[2]; // 14C8
    sead::Matrix34f mRotation; // 14D0
};

// 0x18 bytes, as far as is known
struct S_003D3DB8
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_003D4220_
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_003E6100_
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// Reads the states of the touch screen.
// 0x10 bytes, as far as is known
class nn::hid::TouchPanelReader
{
public:
    TouchPanelReader(nn::hid::TouchPanel* touchPanel) : mTouchPanel(touchPanel), mIndex(-1) { mTick[0] = mTick[1] = -1; }
    bool readLatest(nn::hid::TouchPanelStatus* out); // 003D48F4

    nn::hid::TouchPanel* mTouchPanel; // 0
    s32 mIndex; // 4
    s32 mTick[2]; // 8
};

// 0x8 bytes, as far as is known
class nn::hid::TouchPanel
{
public:
    s32 mEvent; // 0
    nn::hid::TouchPanelLifoRing* mRing; // 4
};

// 0x8 bytes, as far as is known
struct S_003E63E8_
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
class nn::hid::Accelerometer
{
public:
    s32 mEvent; // 0
    nn::hid::AccelerometerLifoRing* mRing; // 4
};

// 0x6 bytes, as far as is known
class nn::hid::AccelerometerStatus
{
public:
    s16 mX; // 0
    s16 mY; // 2
    s16 mZ; // 4
};

// Reads the accelerometer and takes the jitter out of its values; an offset and a rotation can be applied to them.
// 0x58 bytes, as far as is known
class nn::hid::AccelerometerReader
{
public:
    AccelerometerReader(nn::hid::Accelerometer* accelerometer); // 003D52C4
    void resetRotation(); // 003D4E78
    void read(nn::hid::AccelerometerStatus* out, s32* outReadNum, s32 num); // 003D4F20
    bool readLatest(nn::hid::AccelerometerStatus* out); // 003D4D38
    void transform(nn::hid::AccelerometerStatus* status); // 003D5148
    void convertToAcceleration(sead::Vector3f* out, s32 num, nn::hid::AccelerometerStatus* statuses); // 003D4DFC

    nn::hid::Accelerometer* mAccelerometer; // 0
    s16 mPlay; // 4
    s16 mSensitivity; // 6
    nn::hid::AccelerometerStatus mLatest; // 8
    nn::hid::AccelerometerStatus mOffset; // E
    u8 unk14[0x4];
    sead::Matrix34f mRotation; // 18
    bool mIsOffsetEnabled; // 48
    bool mIsRotationEnabled; // 49
    u8 unk4A[0x2];
    s32 mIndex; // 4C
    s32 mTick[2]; // 50
};

// 0x4 bytes, as far as is known
struct S_003E5F2C__
{
    s32 unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_003E60D4
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    u8 unkC; // C
    u8 unkD; // D
    u8 unkE[0x2];
    u16 unk10; // 10
    u16 unk12; // 12
    u16 unk14; // 14
    u16 unk16; // 16
};

// 0x4 bytes, as far as is known
struct S_003E6100__
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
class nn::hid::TouchPanelStatus
{
public:
    u16 mX; // 0
    u16 mY; // 2
    bool mIsTouched; // 4
    u8 unk5[0x3];
};

// 0x4 bytes, as far as is known
struct S_003E6274_
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_003E6274__
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_003E63E8__
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_003D3BFC___14C0
{
    u8 unk0[0x8];
    nn::hid::GyroscopeLowLifoRing* unk8; // 8
};

// The last eight states of the buttons, in the memory shared with the input service.
// 0xa8 bytes, as far as is known
class nn::hid::PadLifoRing
{
public:
    void read(nn::hid::PadStatus* out, s32 num, s32* outReadNum, s32* tick, s32* index); // 003E5F2C

    s32 mTick[2]; // 0
    s32 mPreviousTick[2]; // 8
    s32 mIndex; // 10
    u8 unk14[0x14];
    nn::hid::PadStatus mStatuses[8]; // 28
};

// The last 32 values of the gyroscope, in the memory shared with the input service.
// 0xe0 bytes, as far as is known
class nn::hid::GyroscopeLowLifoRing
{
public:
    void read(nn::hid::GyroscopeLowStatus* out, s32 num, s32* outReadNum, s32* tick, s32* index); // 003E6274

    s32 mTick[2]; // 0
    s32 mPreviousTick[2]; // 8
    s32 mIndex; // 10
    u8 unk14[0xc];
    nn::hid::GyroscopeLowStatus mStatuses[32]; // 20
};

// 0x8 bytes, as far as is known
struct S_003D4DFC
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// 0x20 bytes, as far as is known
struct S_003D4DFC_
{
    u8 unk0[0x10];
    sead::Matrix34f* unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32* unk1C; // 1C
};

// The last eight states of the touch screen, in the memory shared with the input service.
// 0x60 bytes, as far as is known
class nn::hid::TouchPanelLifoRing
{
public:
    void read(nn::hid::TouchPanelStatus* out, s32 num, s32* outReadNum, s64* tick, s32* index); // 003E6100

    s64 mTick; // 0
    s64 mPreviousTick; // 8
    s32 mIndex; // 10
    u8 unk14[0xc];
    nn::hid::TouchPanelStatus mStatuses[8]; // 20
};

// The last eight values of the accelerometer, in the memory shared with the input service.
// 0x50 bytes, as far as is known
class nn::hid::AccelerometerLifoRing
{
public:
    void read(nn::hid::AccelerometerStatus* out, s32 num, s32* outReadNum, s32* tick, s32* index); // 003E63E8

    s32 mTick[2]; // 0
    s32 mPreviousTick[2]; // 8
    s32 mIndex; // 10
    u8 unk14[0xc];
    nn::hid::AccelerometerStatus mStatuses[8]; // 20
};

s32 func_003CD750(); // 003CD750
namespace nn { namespace hid { nn::hid::TouchPanel* getTouchPanel(); } } // 003D37F4
namespace nn { namespace hid { nn::hid::Accelerometer* getAccelerometer(); } } // 003D48E8
namespace nn { namespace hid { void normalizeDirection(nn::hid::Direction* direction, f32 threshold); } } // 003D534C
namespace nn { namespace hid { nn::hid::Pad* getPad(); } } // 003D55A8
namespace nn { namespace hid { s32 filterAccelerometerAxis(s32 value, s32 previous, s32 play, s32 sensitivity); } } // 003D55B4
namespace nn { namespace hid { s32 cmdEnableAccelerometer(); } } // 003D5608
s32 func_003D5638(); // 003D5638
namespace nn { namespace hid { s32 clampStickCross(s16* outX, s16* outY, s32 x, s32 y, s32 min, s32 max); } } // 003E5B78
namespace nn { namespace hid { s32 clampStickCircle(s16* outX, s16* outY, s32 x, s32 y, s32 min, s32 max); } } // 003E5C7C
namespace nn { namespace hid { void clampStickMinimum(s16* outX, s16* outY, s32 x, s32 y, s32 min, s32 max); } } // 003E5D60
void func_003E60D4(S_003E60D4* a0); // 003E60D4

extern nn::hid::HidDevices sHidDevices;
