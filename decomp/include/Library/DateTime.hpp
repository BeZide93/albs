#pragma once

#include "System/Startup.hpp"
#include "Types.hpp"

struct S_003D32CC;
struct S_003D33C4;
struct S_003D33C4_;
struct S_003D33C4__;
namespace nn { namespace cec { class DateTime; } }
namespace nn { namespace fnd { class List; } }
namespace nn { namespace hid { class HidDevices; } }

// 0xc bytes, as far as is known
struct S_003D32CC
{
    u8 unk0[0xc];
};

// 0x4 bytes, as far as is known
struct S_003D33C4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D33C4_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D33C4__
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
class nn::cec::DateTime
{
public:
    s32 mYear; // 0
    s8 mMonth; // 4
    s8 mDay; // 5
    u8 unk6[0x1];
    s8 mHour; // 7
    s8 mMinute; // 8
    s8 mSecond; // 9
    s16 mMilliSecond; // A
};

// The events and shared memory of all input devices, as the input service gives them.
// 0x48 bytes, as far as is known
class nn::hid::HidDevices
{
public:
    s32 initialize(const char* serviceName); // 001025B0
    const char* finalize(s32 a1, s32 a2); // 001026D8
    nn::hid::HidDevices* destruct(); // 003D374C

    s32 mPadEvent; // 0
    s32 mPadMemory; // 4
    s32 mTouchEvent; // 8
    s32 mTouchMemory; // C
    s32 mAccelerometerEvent; // 10
    s32 mAccelerometerMemory; // 14
    u8 unk18[0x4];
    s32 mGyroscopeEvent; // 1C
    s32 mGyroscopeMemory; // 20
    s32 mDebugPadEvent; // 24
    s32 mDebugPadMemory; // 28
    nn::os::SharedMemoryBlock mSharedMemory; // 2C
};

namespace nn { namespace cec { void toTime(s64* outTime, nn::cec::DateTime* date); } } // 003D3554

extern nn::fnd::List sRootHeaps;
