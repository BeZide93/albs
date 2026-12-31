#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class PlayerObjectMgrDisposer : public sead::IDisposer
{
public:
    PlayerObjectMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~PlayerObjectMgrDisposer(); // 00518454

};
