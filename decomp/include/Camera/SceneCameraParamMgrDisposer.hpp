#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class SceneCameraParamMgrDisposer : public sead::IDisposer
{
public:
    SceneCameraParamMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~SceneCameraParamMgrDisposer(); // 00328178

};
