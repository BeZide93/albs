#pragma once

#include "System/Heap.hpp"

class LayoutArchiveMgrDisposer;
namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class LayoutArchiveMgrDisposer : public sead::IDisposer
{
public:
    LayoutArchiveMgrDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~LayoutArchiveMgrDisposer(); // 00503C48

};

namespace nw { namespace lyt { void freeDeviceMemory(void* p); } } // 0040445C
