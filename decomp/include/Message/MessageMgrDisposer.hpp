#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class MessageMgrDisposer : public sead::IDisposer
{
public:
    MessageMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~MessageMgrDisposer(); // 004AE7E8

};
