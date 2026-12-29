#pragma once

#include "System/Heap.hpp"

namespace sead { class GlobalRandomDisposer; }
namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class sead::GlobalRandomDisposer : public sead::IDisposer
{
public:
    GlobalRandomDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~GlobalRandomDisposer(); // 0048BFF4

};
