#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class DemoMgrDisposer : public sead::IDisposer
{
public:
    DemoMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~DemoMgrDisposer(); // 004B2B88

};
