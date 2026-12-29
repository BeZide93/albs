#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class StageMgrDisposer : public sead::IDisposer
{
public:
    StageMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~StageMgrDisposer(); // 004EF258

};
