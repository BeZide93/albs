#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class GfxMemoryMgrDisposer : public sead::IDisposer
{
public:
    GfxMemoryMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~GfxMemoryMgrDisposer(); // 001B7BD4

};

extern sead::IDisposer* sGfxMemoryMgrDisposer;
