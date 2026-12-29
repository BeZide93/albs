#include "System/Mutex.hpp"

#include "Library/OsLightEvent.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 svcCreateMutex(u32* outHandle, bool isInitiallyLocked)
{
    s32 handle;
    s32 result = svc<0x13, 0x2>(handle, isInitiallyLocked);
    *outHandle = handle;
    return result;
}

sead::Mutex::Mutex()
{
    u32 handle;
    mHandle = 0;
    handle = 0;
    s32 result = svcCreateMutex(&handle, false);
    if ((s32)((u32)result >> 0x1F) == 0) {
        result = 0;
        mHandle = handle;
    }
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::handleFailure(result);
}

sead::Mutex::~Mutex()
{
    s32 v2;
    u32 handle = mHandle;
    if ((s32)handle != 0) {
        s32 v = svc<0x23, 0x1>(v2, handle);
        mHandle = 0;
    }
}
