#pragma once

#include "Types.hpp"

namespace nn { namespace fnd { class DateTime; } }
namespace nn { namespace fnd { class DateTimeParameters; } }
namespace nn { namespace fnd { class TimeSpan; } }

// How much time lies between two points.
// 0x8 bytes, as far as is known
class nn::fnd::TimeSpan
{
public:
    s64 mNanoSeconds; // 0
};

// A point in time, in milliseconds since January 1, 2000.
// 0x8 bytes, as far as is known
class nn::fnd::DateTime
{
public:
    static s32 dateToDays(s32 year, s32 month, s32 day); // 003D32CC
    static void daysToDate(s32* outYear, s32* outMonth, s32* outDay, s32 days); // 003D33C4
    static void getNow(nn::fnd::DateTime* out); // 003D35F8
    static void fromParameters(nn::fnd::DateTime* out, s32 year, s32 month, s32 day, s32 hour, s32 minute, s32 second, s32 milliSecond); // 003D3658
    void add(nn::fnd::TimeSpan* span); // 003D3690
    static void getParameters(nn::fnd::DateTimeParameters* out, nn::fnd::DateTime* dateTime); // 00564398
    void set(s32 year, s32 month, s32 day, s32 hour, s32 minute, s32 second, s32 milliSecond); // 003D3588

    s64 mMilliSeconds; // 0
};

namespace nn { namespace fnd { s64 divideByConstant(nn::fnd::TimeSpan* value, s32 unused, s32 multiplierLow, s32 multiplierHigh, s32 shift); } } // 00564538
