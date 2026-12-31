#include "Library/SystemClock.hpp"

#include "Library/DateTimeParameters.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// The console's clock, from the page of memory that the system shares with all programs; it reads again if the system wrote to the page in the meantime.
s64 nn::fnd::getMilliSecondsSince1900()
{
    nn::fnd::TimeSpan timeSpan2;
    s32 b58[2];
    s32 b50[4];
    nn::fnd::TimeSpan timeSpan;
    nn::fnd::DateTime dateTime;
    nn::fnd::DateTime start2000;
    s32 tickLow;
    s32 tickHigh;
    s32 updateCount;
    s32 updateTickLow;
    s32 baseTimeLow;
    s32 baseTimeHigh;
    s32 ticksPerSecond;
    s32 v26;
    s32 v27;
    s32 updateTickHigh;
    s64 q1;
    s64 q2;
    nn::fnd::DateTime::fromParameters(&dateTime, 0x7D0, 1, 1, 0, 0, 0, 0);
    s32 v3 = field<s32>(&dateTime, 0x0);
    s32 v4 = (s32&)sDateTime1900;
    s32 v5 = (v3 - v4) * 0 + ((field<s32>(&dateTime, 0x4) - data_0071497C - (((u32)v3 >= (u32)v4) ^ 1)) * 0xF4240 + (s32)(((s64)((u64)(u32)(v3 - v4) * (u32)0xF4240)) >> 32));
    field<s32>(&timeSpan, 0x0) = (s32)((s64)((u64)(u32)(v3 - v4) * (u32)0xF4240));
    field<s32>(&timeSpan, 0x4) = v5;
    q1 = nn::fnd::divideByConstant(&timeSpan, v5, (s32)(s32)0xD7B634DB, 0x431BDE82, 0x12);
    s64 v6 = (s32)q1;
    s32 v7 = (s32)(q1 >> 32);
    field<s32>(b50, 0x8) = v6;
    field<s32>(b50, 0xC) = v7;
    nn::fnd::DateTime::fromParameters(&dateTime, 0x834, 1, 1, 0, 0, 0, 0);
    nn::fnd::DateTime::fromParameters(&start2000, 0x7D0, 1, 1, 0, 0, 0, 0);
    s32 v12 = field<s32>(&dateTime, 0x0);
    s32 v13 = field<s32>(&start2000, 0x0);
    s32 v14 = (s32)((s64)((u64)(u32)(v12 - v13) * (u32)0xF4240));
    s32 v15 = (field<s32>(&dateTime, 0x4) - field<s32>(&start2000, 0x4) - (((u32)v12 >= (u32)v13) ^ 1)) * 0xF4240 + (s32)(((s64)((u64)(u32)(v12 - v13) * (u32)0xF4240)) >> 32);
    field<s32>(&timeSpan2, 0x0) = v14;
    field<s32>(&timeSpan2, 0x4) = (v12 - v13) * 0 + v15;
    q2 = nn::fnd::divideByConstant(&timeSpan2, v14, (s32)(s32)0xD7B634DB, 0x431BDE82, 0x12);
    s64 v16 = (s32)q2;
    s32 v17 = (s32)(q2 >> 32);
    do {
        tickLow = ::svc<0x28, 0x0>(tickHigh);
        updateCount = (*(s32*)0x1FF81000);
        s32 dateTimeInfo = ((updateCount & 1) << 5) + 0x1FF81020;
        baseTimeLow = field<s32>(dateTimeInfo, 0x0);
        baseTimeHigh = field<s32>(dateTimeInfo, 0x4);
        updateTickLow = field<s32>(dateTimeInfo, 0x8);
        ticksPerSecond = field<s32>(dateTimeInfo, 0x10);
        v26 = field<s32>(dateTimeInfo, 0x1C);
        v27 = field<s32>(dateTimeInfo, 0x18);
        updateTickHigh = field<s32>(dateTimeInfo, 0xC);
        set_cp15<7, 10, 0, 5>(0);
    } while (updateCount != updateCount);
    s32 v29 = tickHigh - updateTickHigh - (((u32)tickLow >= (u32)updateTickLow) ^ 1);
    s32 v30 = (s32)(join(0, 0x3E8) / join(ticksPerSecond, ticksPerSecond >> 0x1F));
    s32 v31 = (s32)((join(0, 0x3E8) / join(ticksPerSecond, ticksPerSecond >> 0x1F)) >> 32);
    s32 v32 = (s32)(((s64)((u64)(u32)(tickLow - updateTickLow) * (u32)v30)) >> 32);
    s32 v33 = (s32)((s64)((u64)(u32)v29 * (u32)v30));
    s32 v34 = (s32)((s64)((u64)(u32)v31 * (u32)(tickLow - updateTickLow)));
    s32 v35 = v33 + v34 + v32;
    s32 v36 = v29 * 0 + ((v29 >> 0x1F) * v30 + (s32)(((s64)((u64)(u32)v29 * (u32)v30)) >> 32)) + (v31 * 0 + ((v31 >> 0x1F) * (tickLow - updateTickLow) + (s32)(((s64)((u64)(u32)v31 * (u32)(tickLow - updateTickLow))) >> 32))) + ((u32)(v33 + v34) < (u32)v34) + ((s32)((s64)v29 * v31) + ((u32)(v32) < (u32)v32)) + ((u32)(v33 + v34 + v32) < (u32)v32) + baseTimeHigh + ((u32)(v35 + baseTimeLow) < (u32)baseTimeLow);
    s32 v37 = v35 + baseTimeLow - baseTimeLow;
    field<s32>(b58, 0x0) = 0x36EE80 - v37;
    field<s32>(b58, 0x4) = -(v36 - baseTimeHigh - (((u32)(v35 + baseTimeLow) >= (u32)baseTimeLow) ^ 1)) - ((0x36EE80 >= (u32)v37) ^ 1);
    field<s32>(b50, 0x0) = 0;
    field<s32>(b50, 0x4) = 0;
    s32 v38 = field<s32>(b58, 0x4);
    s32 v39 = field<s32>(-v38 - ((0 >= (u32)(0x36EE80 - v37)) ^ 1) < 0 ? b58 : b50, 0x0);
    s32 v40 = (s32)(join(0, v39) / join(0x36EE80, 0x36EE80 >> 0x1F));
    s32 v41 = (s32)((join(0, v39) / join(0x36EE80, 0x36EE80 >> 0x1F)) >> 32);
    s32 v42 = (s32)(((s64)((u64)(u32)v27 * (u32)v40)) >> 32);
    s32 v43 = (s32)((s64)((u64)(u32)v26 * (u32)v40));
    s32 v44 = (s32)((s64)((u64)(u32)v41 * (u32)v27));
    s32 v45 = v43 + v44 + v42;
    s32 v46 = v45 + (v35 + baseTimeLow);
    s32 v47 = field<s32>(b50, 0x8);
    s32 v48 = v26 * 0 + ((v26 >> 0x1F) * v40 + (s32)(((s64)((u64)(u32)v26 * (u32)v40)) >> 32)) + (v41 * 0 + ((v41 >> 0x1F) * v27 + (s32)(((s64)((u64)(u32)v41 * (u32)v27)) >> 32))) + ((u32)(v43 + v44) < (u32)v44) + ((s32)((s64)v26 * v41) + ((u32)(v42) < (u32)0)) + ((u32)(v43 + v44 + v42) < (u32)v42) + v36 + ((u32)(v45 + (v35 + baseTimeLow)) < (u32)(v35 + baseTimeLow)) - field<s32>(b50, 0xC) - (((u32)v46 >= (u32)v47) ^ 1);
    s32 v49 = (s32)(join(v46 - v47, v48) % join(v16, v17));
    s32 v50 = field<s32>(b50, 0x8);
    return join(v50 + v49, field<s32>(b50, 0xC) + (s32)((join(v46 - v47, v48) % join(v16, v17)) >> 32) + ((u32)(v50 + v49) < (u32)v49));
}
