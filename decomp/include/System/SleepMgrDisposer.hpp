#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class SleepMgrDisposer : public sead::IDisposer
{
public:
    SleepMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~SleepMgrDisposer(); // 002DF418

};

extern sead::IDisposer* sSleepMgrDisposer;
