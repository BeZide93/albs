#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class CullingMgrDisposer : public sead::IDisposer
{
public:
    CullingMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~CullingMgrDisposer(); // 00233214

};
