#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class StaffCreditMgrDisposer : public sead::IDisposer
{
public:
    StaffCreditMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~StaffCreditMgrDisposer(); // 0029E3BC

};
