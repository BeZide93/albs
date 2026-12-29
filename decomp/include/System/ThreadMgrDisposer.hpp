#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }
namespace sead { class ThreadMgrDisposer; }

// 0x10 bytes, as far as is known
class sead::ThreadMgrDisposer : public sead::IDisposer
{
public:
    ThreadMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~ThreadMgrDisposer(); // 004A1568

};
