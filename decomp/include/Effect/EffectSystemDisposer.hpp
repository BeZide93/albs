#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class EffectSystemDisposer : public sead::IDisposer
{
public:
    EffectSystemDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~EffectSystemDisposer(); // 002E39B4

};
