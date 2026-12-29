#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class EventMgrDisposer : public sead::IDisposer
{
public:
    EventMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~EventMgrDisposer(); // 004CD8BC

};
