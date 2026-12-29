#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class PadMgrDisposer : public sead::IDisposer
{
public:
    PadMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~PadMgrDisposer(); // 0019ABC8

};
