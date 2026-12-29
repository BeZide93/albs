#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class LightMgrDisposer : public sead::IDisposer
{
public:
    LightMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~LightMgrDisposer(); // 0016B880

};
