#pragma once

#include "System/Heap.hpp"

namespace sead { class FileDeviceMgrDisposer; }
namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class sead::FileDeviceMgrDisposer : public sead::IDisposer
{
public:
    FileDeviceMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~FileDeviceMgrDisposer(); // 0048E43C

};

extern sead::IDisposer* sFileDeviceMgrDisposer;
