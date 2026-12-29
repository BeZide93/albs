#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class EffectMgrDisposer : public sead::IDisposer
{
public:
    EffectMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~EffectMgrDisposer(); // 004C8ED0

};
