#include "Library/DuplicateHandle.hpp"

#include "Raw.hpp"
#include "Types.hpp"

s32 svcDuplicateHandle(u32* outHandle, u32 handle)
{
    s32 handle_;
    s32 result = svc<0x27, 0x2>(handle_, handle);
    *outHandle = handle_;
    return result;
}
