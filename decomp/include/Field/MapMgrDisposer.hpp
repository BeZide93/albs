#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class MapMgrDisposer : public sead::IDisposer
{
public:
    MapMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~MapMgrDisposer(); // 004ACDC0

};
