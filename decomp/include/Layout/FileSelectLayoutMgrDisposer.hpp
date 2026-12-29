#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class FileSelectLayoutMgrDisposer : public sead::IDisposer
{
public:
    FileSelectLayoutMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~FileSelectLayoutMgrDisposer(); // 002DFC88

};
