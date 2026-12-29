#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class FontMgrDisposer : public sead::IDisposer
{
public:
    FontMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~FontMgrDisposer(); // 0013B47C

};
