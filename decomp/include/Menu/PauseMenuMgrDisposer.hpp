#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class PauseMenuMgrDisposer : public sead::IDisposer
{
public:
    PauseMenuMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~PauseMenuMgrDisposer(); // 004AB548

};
