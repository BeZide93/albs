#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class WindowFocusMgrDisposer : public sead::IDisposer
{
public:
    WindowFocusMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~WindowFocusMgrDisposer(); // 001666EC

};
