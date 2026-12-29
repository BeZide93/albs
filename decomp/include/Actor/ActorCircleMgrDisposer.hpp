#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class ActorCircleMgrDisposer : public sead::IDisposer
{
public:
    ActorCircleMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~ActorCircleMgrDisposer(); // 00260DFC

};
