#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class LayoutMgrDisposer : public sead::IDisposer
{
public:
    LayoutMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~LayoutMgrDisposer(); // 0012E744

};
