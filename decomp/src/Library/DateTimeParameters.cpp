#include "Library/DateTimeParameters.hpp"

#include "Library/LongDivision.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// The time counts from the year 2000; 0xB2407 is the number of days before it.
void nn::fnd::DateTime::getParameters(nn::fnd::DateTimeParameters* out, nn::fnd::DateTime* dateTime)
{
    s32 year;
    s32 month;
    s32 day[2];
    s32 r7;
    s32 r8;
    s32 low = field<s32>(dateTime, 0x0);
    s32 high = field<s32>(dateTime, 0x4) + ((u32)(low + 0x7CFC8400) < (u32)0x7CFC8400) + 0x395F;
    s32 milliSeconds = (s32)(join(low + 0x7CFC8400, high) % join(0x5265C00, 0));
    s32 days = (s32)(join(low + 0x7CFC8400, high) / join(0x5265C00, 0)) - 0xB2407;
    nn::fnd::DateTime::daysToDate(&year, &month, (s32*)day, days);
    s32 v5 = (s32)((join(0, days + 6) + (s64)(s32)(s32)0x92492493 * (days + 6)) >> 32);
    s32 yearValue = year;
    s32 weeks = (v5 >> 2) - (v5 >> 0x1F);
    s32 weekdayBase = days + (weeks - (weeks << 3)) + 0xD;
    s32 v8 = (s32)((join(0, weekdayBase) + (s64)(s32)(s32)0x92492493 * weekdayBase) >> 32);
    s32 weekdayWeeks = (v8 >> 2) - (v8 >> 0x1F);
    s32 v10 = (s32)(((s64)0x4A90BE59 * milliSeconds) >> 32);
    s32 date = ((weekdayWeeks - (weekdayWeeks << 3) + weekdayBase) * 0x10000 & 0xFF0000 | (((u8)month | r8 & ~0xFF) & ~0xFF00 | field<s32>(day, 0x0) << 8 & 0xFF00) & ~0xFF0000) & 0xFFFFFF | ((v10 >> 0x14) - (v10 >> 0x1F)) * 0x1000000;
    s32 v12 = (s32)(((s64)0x45E7B273 * milliSeconds) >> 32);
    s32 minutes = (v12 >> 0xE) - (v12 >> 0x1F);
    s32 v14 = (s32)((join(0, minutes) + (s64)(s32)(s32)0x88888889 * minutes) >> 32);
    s32 hours = (v14 >> 5) - (v14 >> 0x1F);
    s32 v16 = (s32)(((s64)0x10624DD3 * milliSeconds) >> 32);
    s32 seconds = (v16 >> 6) - (v16 >> 0x1F);
    s32 v18 = (s32)((join(0, seconds) + (s64)(s32)(s32)0x88888889 * seconds) >> 32);
    s32 secondsMinutes = (v18 >> 5) - (v18 >> 0x1F);
    field<s32>(out, 0x8) = (u16)((seconds + (secondsMinutes - (secondsMinutes << 4) << 2)) * 0x100 & 0xFF00 | (r7 & ~0xFF | (u8)(minutes + (hours - (hours << 4) << 2))) & ~0xFF00) | (milliSeconds + (seconds * (-0x7D) << 3)) * 0x10000;
    out->mYear = yearValue;
    field<s32>(out, 0x4) = date;
}

// Divides by a fixed number: multiplies by its inverse and takes the high half.
s64 nn::fnd::divideByConstant(nn::fnd::TimeSpan* value, s32 unused, s32 multiplierLow, s32 multiplierHigh, s32 shift)
{
    s64 q1;
    s32 low = field<s32>(value, 0x0);
    s32 high = field<s32>(value, 0x4);
    s32 v3 = low * 0 + (multiplierLow * 0 + (s32)(((s64)((u64)(u32)low * (u32)multiplierLow)) >> 32));
    s32 v4 = (s32)((s64)((u64)(u32)high * (u32)multiplierLow));
    s32 v5 = high * 0 + ((high >> 0x1F) * multiplierLow + (s32)(((s64)((u64)(u32)high * (u32)multiplierLow)) >> 32)) + ((u32)(v4 + v3) < (u32)v3);
    s32 v6 = (s32)((s64)((u64)(u32)high * (u32)multiplierHigh));
    s32 v7 = low * (multiplierHigh >> 0x1F) + (multiplierHigh * 0 + (s32)(((s64)((u64)(u32)low * (u32)multiplierHigh)) >> 32)) + ((u32)(v4 + v3 + (s32)((s64)((u64)(u32)low * (u32)multiplierHigh))) < (u32)(s32)((s64)((u64)(u32)low * (u32)multiplierHigh)));
    s32 v8 = v7 + v5 + v6;
    s32 v9 = (v7 >> 0x1F) + (v5 >> 0x1F) + ((u32)(v7 + v5) < (u32)v5) + (high * (multiplierHigh >> 0x1F) + ((high >> 0x1F) * multiplierHigh + (s32)(((s64)((u64)(u32)high * (u32)multiplierHigh)) >> 32))) + ((u32)(v7 + v5 + v6) < (u32)v6);
    if (multiplierHigh < 0) {
        s32 v10 = v8;
        v8 += low;
        v9 = v9 + high + ((u32)(v10 + low) < (u32)low);
    }
    q1 = func_00116224(v8, v9, shift);
    s64 quotientLow = (s32)q1;
    s32 quotientHigh = (s32)(q1 >> 32);
    s32 sign = (u32)field<s32>(value, 0x4) >> 0x1F;
    return join(quotientLow + sign, quotientHigh + ((u32)(quotientLow + sign) < (u32)sign));
}
