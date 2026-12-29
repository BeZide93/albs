#pragma once

#include "System/Heap.hpp"

namespace sead { class AudioSystemDisposer; }
namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class sead::AudioSystemDisposer : public sead::IDisposer
{
public:
    AudioSystemDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~AudioSystemDisposer(); // 0049E84C

};
