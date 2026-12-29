#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class CollisionMgrDisposer : public sead::IDisposer
{
public:
    CollisionMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~CollisionMgrDisposer(); // 004A99AC

};
