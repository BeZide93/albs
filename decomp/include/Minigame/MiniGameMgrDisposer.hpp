#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class MiniGameMgrDisposer : public sead::IDisposer
{
public:
    MiniGameMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~MiniGameMgrDisposer(); // 0017234C

};
