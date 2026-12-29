#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class SaveMgrDisposer : public sead::IDisposer
{
public:
    SaveMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~SaveMgrDisposer(); // 004C3DC0

};
