#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class ActorMgrDisposer : public sead::IDisposer
{
public:
    ActorMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~ActorMgrDisposer(); // 004C4D24

};
