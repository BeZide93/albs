#include "Heap/AllocateAligned.hpp"

#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "Sound/BiquadFilterBpf2048.hpp"
#include "System/BitFlag32.hpp"
#include "Types.hpp"

void* allocateAligned(s32 size, s32 alignment)
{
    sead::Heap* current = sead::Heap::getCurrent();
    if (!current) return current;
    return current->tryAlloc(size, alignment);
}

void nn::snd::BiquadFilterCoefs::clear()
{
    field<s32>(this, 0x0) = 0;
    field<s32>(this, 0x4) = 0;
    mA2 = 0;
}

void clearFileFlags(sead::BitFlag32* flags)
{
    flags->mBits = 0;
    field<s32>(flags, 0x4) = 0;
    field<s32>(flags, 0x8) = 0;
}
