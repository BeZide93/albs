#include "System/TickTimeDiffToNow.hpp"

#include "Heap/HeapMgrInitialize.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void getTimeSince(sead::TickSpan* outSpan, sead::TickTime* start)
{
    s32 nowHigh;
    s32 nowLow = svc<0x28, 0x0>(nowHigh);
    s32 startLow = field<s32>(start, 0x0);
    s32 spanHigh = nowHigh - field<s32>(start, 0x4) - (((u32)nowLow >= (u32)startLow) ^ 1);
    field<s32>(outSpan, 0x0) = nowLow - startLow;
    field<s32>(outSpan, 0x4) = spanHigh;
}
