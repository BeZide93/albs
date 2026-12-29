#include "Library/DateTime.hpp"

#include "Library/DateTimeParameters.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/SystemClock.hpp"
#include "Library/ThreadSync.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Takes the heap out of the list of the heap that it lies in, or of the list of all heaps.
void nn::fnd::ExpHeapHead::finalize()
{
    s32 rootHeap = 0;
    nn::fnd::List* list = &sRootHeaps;
    nn::fnd::List* list2 = list;
    for (;;) {
        rootHeap = nn::fnd::getNextListObject(list2, rootHeap);
        if (rootHeap != 0) {
            if ((u32)field<s32>(rootHeap, 0x18) > (u32)(s32)this || (u32)(s32)this >= (u32)field<s32>(rootHeap, 0x1C)) continue;
            break;
        }
    L18:;
        list->remove(this);
        return;
    }
    nn::fnd::ExpHeapHead* parentHeap = ((nn::fnd::List*)(rootHeap + 0xC))->findContainingHeap(this);
    if (!parentHeap) parentHeap = (nn::fnd::ExpHeapHead*)rootHeap;
    list = &parentHeap->mChildren;
    goto L18;
}

// Days since January 1, 2000. The years begin in March, so that the leap day is the last one.
s32 nn::fnd::DateTime::dateToDays(s32 year, s32 month, s32 day)
{
    s32 monthsSinceMarch;
    s32 yearsSince2000 = year - 0x7D0;
    if (month <= 2) {
        monthsSinceMarch = month + 9;
        yearsSince2000--;
    } else {
        monthsSinceMarch = month - 3;
    }
    s32 yearCorrection = 1;
    if (yearsSince2000 < 0) {
        s32 v4 = (s32)(((s64)0x51EB851F * yearsSince2000) >> 32);
        if (yearsSince2000 + (((v4 >> 7) - (v4 >> 0x1F)) * (-0x19) << 4) != 0) {
            s32 v5 = ((v4 >> 5) - (v4 >> 0x1F)) * (-0x19);
            yearCorrection = yearsSince2000 + (v5 << 2);
            if (yearsSince2000 + (v5 << 2) == 0) goto L1B;
            if ((yearsSince2000 & 3) != 0) {
                yearCorrection = 0;
                goto L1B;
            }
        }
        yearCorrection = 1;
    }
L1B:;
    s32 v6 = (s32)(((s64)0x51EB851F * yearsSince2000) >> 32);
    s32 v7 = monthsSinceMarch * 0x11;
    s32 centuries = (v6 >> 5) - (v6 >> 0x1F);
    s32 v9 = (s32)(((s64)0x66666667 * (v7 * 9 + 2)) >> 32);
    s32 v10 = (yearsSince2000 + (centuries * (-0x19) << 2)) * 0x5B5;
    return (s32)(((s32)(centuries * 0x23AB1 + ((u32)(centuries * 0x23AB1 >> 0x1F) >> 0x1E)) >> 2) + ((s32)(v10 + ((u32)(v10 >> 0x1F) >> 0x1E)) >> 2) + ((v9 >> 1) - (v9 >> 0x1F)) + day + yearCorrection) + 0x3A;
}

// The other way around: what date it is so many days after January 1, 2000.
void nn::fnd::DateTime::daysToDate(s32* outYear, s32* outMonth, s32* outDay, s32 days)
{
    s32 month;
    s32 v = (s32)(((s64)0x396B06BD * (days - 0x3C)) >> 32);
    s32 cyclesOf400Years = (v >> 0xF) - (v >> 0x1F);
    s32 dayOf400Years = cyclesOf400Years * (-0x23AB1) + days - 0x3C;
    if (dayOf400Years < 0) {
        cyclesOf400Years--;
        dayOf400Years += 0x23AB1;
    }
    s32 v4 = (s32)((join(0, dayOf400Years) + (s64)(s32)(s32)0xE5AC81FB * dayOf400Years) >> 32);
    s32 centuries = (v4 >> 0xF) - (v4 >> 0x1F);
    s32 v6 = (s32)((join(0, dayOf400Years) + (s64)(s32)(s32)0xE5AC81FB * dayOf400Years) >> 32);
    s32 dayOfCentury = dayOf400Years + (((v6 >> 0xF) - (v6 >> 0x1F)) * (-0x23AB) << 2);
    s32 v8 = (s32)(((s64)0x166DB073 * dayOfCentury) >> 32);
    s32 cyclesOf4Years = (v8 >> 7) - (v8 >> 0x1F);
    s32 dayOf4Years = cyclesOf4Years * (-0x5B5) + dayOfCentury;
    s32 v11 = (s32)((join(0, dayOf4Years) + (s64)(s32)(s32)0xB38CF9B1 * dayOf4Years) >> 32);
    s32 yearOf4Years = (v11 >> 8) - (v11 >> 0x1F);
    s32 v13 = (s32)((join(0, dayOf4Years) + (s64)(s32)(s32)0xB38CF9B1 * dayOf4Years) >> 32);
    s32 v14 = yearOf4Years;
    s32 v15 = 4;
    if (v14 != v15) {
        v14 = centuries;
        v15 = 4;
    }
    s32 dayOfYear = ((v13 >> 8) - (v13 >> 0x1F)) * (-0x16D) + dayOf4Years;
    s32 v17 = dayOfYear * 5 + 2;
    s32 v18 = (s32)((join(0, v17) + (s64)(s32)(s32)0xD62B80D7 * v17) >> 32);
    s32 monthsSinceMarch = (v18 >> 7) - (v18 >> 0x1F);
    s32 v20 = monthsSinceMarch * 0x11;
    s32 v21 = (s32)(((s64)0x66666667 * (v20 * 9 + 2)) >> 32);
    s32 year = cyclesOf400Years * 0x190 + centuries * 0x64 + (cyclesOf4Years << 2) + yearOf4Years + 0x7D0;
    s32 day = dayOfYear - ((v21 >> 1) - (v21 >> 0x1F)) + 1;
    if (v14 == v15) {
        monthsSinceMarch = 0xB;
        day = 0x1D;
        year--;
    } else if (monthsSinceMarch <= 9) {
        month = monthsSinceMarch + 3;
        goto L53;
    }
    month = monthsSinceMarch - 9;
    year++;
L53:;
    if (outYear) *outYear = year;
    if (outMonth) *outMonth = month;
    if (outDay) *outDay = day;
}

void nn::cec::toTime(s64* outTime, nn::cec::DateTime* date)
{
    ((nn::fnd::DateTime*)outTime)->set(date->mYear, date->mMonth, date->mDay, date->mHour, date->mMinute, date->mSecond, date->mMilliSecond);
}

void nn::fnd::DateTime::set(s32 year, s32 month, s32 day, s32 hour, s32 minute, s32 second, s32 milliSecond)
{
    const s32 days = dateToDays(year, month, day);
    mMilliSeconds = (s64)days * (24 * 60 * 60 * 1000) + (s64)hour * (60 * 60 * 1000) + (s64)minute * (60 * 1000) + (s64)second * 1000 + milliSecond;
}

void nn::fnd::DateTime::getNow(nn::fnd::DateTime* out)
{
    nn::fnd::TimeSpan timeSince1900;
    nn::fnd::DateTime dateTime;
    s64 q1;
    q1 = nn::fnd::getMilliSecondsSince1900();
    s64 v = (s32)q1;
    s32 v2 = (s32)(q1 >> 32);
    field<s32>(&timeSince1900, 0x0) = (s32)((s64)((u64)(u32)v * (u32)0xF4240));
    field<s32>(&timeSince1900, 0x4) = v * 0 + (v2 * 0xF4240 + (s32)(((s64)((u64)(u32)v * (u32)0xF4240)) >> 32));
    dateTime = *&sDateTime1900;
    dateTime.add(&timeSince1900);
    *out = dateTime;
}

void nn::fnd::DateTime::fromParameters(nn::fnd::DateTime* out, s32 year, s32 month, s32 day, s32 hour, s32 minute, s32 second, s32 milliSecond)
{
    nn::fnd::DateTime dateTime;
    dateTime.set(year, month, day, hour, minute, second, milliSecond);
    *out = dateTime;
}

void nn::fnd::DateTime::add(nn::fnd::TimeSpan* span)
{
    s32 v2 = field<s32>(span, 0x0);
    s32 v = field<s32>(span, 0x4);
    s32 v3 = (s32)((s64)((u64)(u32)v * (u32)(s32)(s32)0xD7B634DB));
    s32 v4 = v2 * 0 + (0 * (s32)0xD7B634DB + (s32)(((s64)((u64)(u32)v2 * (u32)(s32)(s32)0xD7B634DB)) >> 32));
    s32 v5 = v * 0 + ((v >> 0x1F) * (s32)0xD7B634DB + (s32)(((s64)((u64)(u32)v * (u32)(s32)(s32)0xD7B634DB)) >> 32)) + ((u32)(v3 + v4) < (u32)v4);
    s32 v6 = (s32)((s64)((u64)(u32)v * (u32)0x431BDE82));
    s32 v7 = v2 * 0 + (0 * 0x431BDE82 + (s32)(((s64)((u64)(u32)v2 * (u32)0x431BDE82)) >> 32)) + ((u32)((s32)((s64)((u64)(u32)v2 * (u32)0x431BDE82)) + (v3 + v4)) < (u32)(v3 + v4));
    s32 v8 = (v7 >> 0x1F) + (v5 >> 0x1F) + ((u32)(v7 + v5) < (u32)v5) + (v * 0 + ((v >> 0x1F) * 0x431BDE82 + (s32)(((s64)((u64)(u32)v * (u32)0x431BDE82)) >> 32))) + ((u32)(v7 + v5 + v6) < (u32)v6);
    s32 v9 = (u32)field<s32>(span, 0x4) >> 0x1F;
    s32 v10 = (u32)(v7 + v5 + v6) >> 0x12 | v8 << 0xE;
    s32 v11 = field<s32>(this, 0x0);
    s32 v12 = (v8 >> 0x12) + ((u32)(v10 + v9) < (u32)v9) + field<s32>(this, 0x4) + ((u32)(v10 + v9 + v11) < (u32)v11);
    field<s32>(this, 0x0) = v10 + v9 + v11;
    field<s32>(this, 0x4) = v12;
}

nn::hid::HidDevices* nn::hid::HidDevices::destruct()
{
    s32 v6;
    s32 v8;
    s32 v10;
    s32 v12;
    s32 v14;
    s32 v4;
    mSharedMemory.close();
    s32 handle = mSharedMemory.mHandle;
    if (handle != 0) {
        s32 v3 = ::svc<0x23, 0x1>(v4, handle);
        mSharedMemory.mHandle = 0;
    }
    s32 debugPadEvent = mDebugPadEvent;
    if (debugPadEvent != 0) {
        s32 v5 = ::svc<0x23, 0x1>(v6, debugPadEvent);
        mDebugPadEvent = 0;
    }
    s32 gyroscopeEvent = mGyroscopeEvent;
    if (gyroscopeEvent != 0) {
        s32 v7 = ::svc<0x23, 0x1>(v8, gyroscopeEvent);
        mGyroscopeEvent = 0;
    }
    s32 accelerometerEvent = mAccelerometerEvent;
    if (accelerometerEvent != 0) {
        s32 v9 = ::svc<0x23, 0x1>(v10, accelerometerEvent);
        mAccelerometerEvent = 0;
    }
    s32 touchEvent = mTouchEvent;
    if (touchEvent != 0) {
        s32 v11 = ::svc<0x23, 0x1>(v12, touchEvent);
        mTouchEvent = 0;
    }
    s32 padEvent = mPadEvent;
    if (padEvent != 0) {
        s32 v13 = ::svc<0x23, 0x1>(v14, padEvent);
        mPadEvent = 0;
    }
    return this;
}
