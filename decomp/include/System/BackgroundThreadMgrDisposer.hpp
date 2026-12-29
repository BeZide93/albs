#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class BackgroundThreadMgrDisposer : public sead::IDisposer
{
public:
    BackgroundThreadMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~BackgroundThreadMgrDisposer(); // 001E2618

};
