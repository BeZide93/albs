#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class WorldRendererDisposer : public sead::IDisposer
{
public:
    WorldRendererDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~WorldRendererDisposer(); // 001304A0

};
