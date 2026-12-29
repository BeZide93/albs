#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class DefaultShaderMgrDisposer : public sead::IDisposer
{
public:
    DefaultShaderMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~DefaultShaderMgrDisposer(); // 002C25DC

};
