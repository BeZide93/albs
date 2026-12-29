#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class ShadowLinkMgrDisposer : public sead::IDisposer
{
public:
    ShadowLinkMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~ShadowLinkMgrDisposer(); // 004C68F0

};
