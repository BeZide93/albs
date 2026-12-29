#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

s32 nw::snd::internal::PoolImpl::createImpl(void* buffer, u32 size, u32 objectSize)
{
    s32 object = (s32)((u8*)buffer + 0x3) & ~3;
    s32 alignedSize = (s32)objectSize + 3 & ~3;
    s32 objectCount = (s32)((u8*)buffer + size - object) / (u32)alignedSize;
    s32 i = 0;
    if (objectCount != 0) {
        do {
            i++;
            field<s32>(object, 0x0) = (s32)mNext;
            mNext = (nw::snd::internal::PoolImpl*)object;
            object += alignedSize;
        } while ((u32)objectCount > (u32)i);
    }
    return objectCount;
}
