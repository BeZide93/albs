#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class OffscreenMgrDisposer : public sead::IDisposer
{
public:
    OffscreenMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~OffscreenMgrDisposer(); // 002C30B4

};
