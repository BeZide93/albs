#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class SoundMgrDisposer : public sead::IDisposer
{
public:
    SoundMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~SoundMgrDisposer(); // 004EAC20

};
