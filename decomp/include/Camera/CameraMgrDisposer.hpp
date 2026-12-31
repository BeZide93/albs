#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class CameraMgrDisposer : public sead::IDisposer
{
public:
    CameraMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~CameraMgrDisposer(); // 004ED47C

};
