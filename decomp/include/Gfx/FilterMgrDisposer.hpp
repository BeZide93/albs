#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class FilterMgrDisposer : public sead::IDisposer
{
public:
    FilterMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~FilterMgrDisposer(); // 00270920

};
