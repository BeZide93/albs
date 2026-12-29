#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class FogMgrDisposer : public sead::IDisposer
{
public:
    FogMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~FogMgrDisposer(); // 00504574

};
