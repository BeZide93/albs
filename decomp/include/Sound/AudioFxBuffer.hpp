#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

namespace sead { class AudioFxBuffer; }
namespace sead { class Heap; }

// The memory that a sound effect like the reverb works in.
// 0x1c bytes, as far as is known
class sead::AudioFxBuffer : public sead::IDisposer
{
public:
    AudioFxBuffer() : sead::IDisposer(), mSize(0), mBuffer(NULL) {}
    ~AudioFxBuffer(); // 0048C7E8

    s32 mSize; // 10
    void* mBuffer; // 14
    sead::Heap* mHeap; // 18
};
