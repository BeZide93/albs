#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class PlayerMgrDisposer : public sead::IDisposer
{
public:
    PlayerMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~PlayerMgrDisposer(); // 003615A4

};
