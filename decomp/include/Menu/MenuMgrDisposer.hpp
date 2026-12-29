#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class MenuMgrDisposer : public sead::IDisposer
{
public:
    MenuMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~MenuMgrDisposer(); // 0051B620

};
