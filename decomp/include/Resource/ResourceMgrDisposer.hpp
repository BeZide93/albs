#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }
namespace sead { class ResourceMgrDisposer; }

// 0x10 bytes, as far as is known
class sead::ResourceMgrDisposer : public sead::IDisposer
{
public:
    ResourceMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~ResourceMgrDisposer(); // 0048B9D0

};

extern sead::IDisposer* sResourceMgrDisposer;
