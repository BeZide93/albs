#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class ShadowMgrDisposer : public sead::IDisposer
{
public:
    ShadowMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~ShadowMgrDisposer(); // 001B93DC

};
