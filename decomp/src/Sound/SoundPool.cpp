#include "Sound/SoundPool.hpp"

#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

void nw::snd::internal::PoolImpl::destroyImpl(void* buffer, u32 size)
{
    nw::snd::internal::PoolImpl* self = this;
    nw::snd::internal::PoolImpl* object = self->mNext;
    while (object) {
        if ((u32)buffer <= (u32)object && (u32)(s32)object < (u32)(s32)((u8*)buffer + size)) {
            self->mNext = object->mNext;
        } else {
            self = object;
        }
        object = object->mNext;
    }
}

void nw::snd::internal::PoolImpl::freeImpl(void* object)
{
    field<s32>(object, 0x0) = (s32)mNext;
    mNext = (nw::snd::internal::PoolImpl*)object;
}

void* nw::snd::internal::PoolImpl::allocImpl()
{
    nw::snd::internal::PoolImpl* next = mNext;
    if (next) mNext = next->mNext;
    return next;
}
