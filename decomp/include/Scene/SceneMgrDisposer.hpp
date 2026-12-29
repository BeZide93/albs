#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class SceneMgrDisposer : public sead::IDisposer
{
public:
    SceneMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~SceneMgrDisposer(); // 0014A898

};
