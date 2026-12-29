#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class C_006F5124 : public sead::IDisposer
{
public:
    C_006F5124(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~C_006F5124(); // 0048C1F8

};
