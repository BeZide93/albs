#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class SceneEnvMgrDisposer : public sead::IDisposer
{
public:
    SceneEnvMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~SceneEnvMgrDisposer(); // 00272DC0

};
