#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }
namespace sead { class PrimitiveRendererDisposer; }

// 0x10 bytes, as far as is known
class sead::PrimitiveRendererDisposer : public sead::IDisposer
{
public:
    PrimitiveRendererDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~PrimitiveRendererDisposer(); // 00495030

};
