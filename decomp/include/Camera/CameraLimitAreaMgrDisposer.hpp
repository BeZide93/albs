#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class CameraLimitAreaMgrDisposer : public sead::IDisposer
{
public:
    CameraLimitAreaMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~CameraLimitAreaMgrDisposer(); // 00394B90

};
