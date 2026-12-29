#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class GameResourceMgrDisposer : public sead::IDisposer
{
public:
    GameResourceMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~GameResourceMgrDisposer(); // 001E1858

};
