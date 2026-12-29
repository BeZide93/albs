#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class FileFormatLayoutMgrDisposer : public sead::IDisposer
{
public:
    FileFormatLayoutMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~FileFormatLayoutMgrDisposer(); // 002DF8FC

};
