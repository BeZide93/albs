#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class ModelResourceMgrDisposer : public sead::IDisposer
{
public:
    ModelResourceMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~ModelResourceMgrDisposer(); // 00505420

};
