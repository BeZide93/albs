#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class StaffrollShadowLinksDisposer : public sead::IDisposer
{
public:
    StaffrollShadowLinksDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~StaffrollShadowLinksDisposer(); // 00261660

};
