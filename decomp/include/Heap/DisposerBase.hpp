#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// A sead::IDisposer that adds nothing of its own.
// 0x10 bytes, as far as is known
class DisposerBase : public sead::IDisposer
{
public:
    DisposerBase(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~DisposerBase(); // 001B9684

};

inline DisposerBase::~DisposerBase()
{

}
