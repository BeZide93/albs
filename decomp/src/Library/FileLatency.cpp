#include "Library/FileLatency.hpp"

#include "Raw.hpp"
#include "System/FramebufferState.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

// Waits as long as the system settings of a development console ask for.
void nn::fs::emulateLatency(bool isRead)
{
    s32 v3;
    s32 extraMilliSeconds = 0;
    if (sIsLatencyEmulated) {
        if (sIsLatencyRandom) {
            s32 tick = ::svc<0x28, 0x0>(v3);
            if ((tick & 16) != 0) extraMilliSeconds = (u32)(isRead ? 0x64 : 0x17C) / (u32)((tick & 0xF) + 1);
        }
        s32 v4 = sLatencyMilliSeconds[0] + extraMilliSeconds << 16;
        if ((s32)((u32)v4 >> 16) != 0) nn::os::sleepThread((s32)((s64)((u64)(u32)((u32)v4 >> 16) * (u32)0xF4240)), ((u32)v4 >> 16) * 0 + (0 * 0xF4240 + (s32)(((s64)((u64)(u32)((u32)v4 >> 16) * (u32)0xF4240)) >> 32)));
    }
}

nn::fs::ArchiveEntry::ArchiveEntry()
{
    mName[0] = 0;
    mName[1] = 0;
    mArchive = NULL;
}
