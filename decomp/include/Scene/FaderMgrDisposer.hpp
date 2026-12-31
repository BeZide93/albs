#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class FaderMgrDisposer : public sead::IDisposer
{
public:
    FaderMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~FaderMgrDisposer(); // 0014A3D8

};
