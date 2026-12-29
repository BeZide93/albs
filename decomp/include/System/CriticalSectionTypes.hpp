#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

namespace sead { class CriticalSection; }
namespace sead { class Heap; }

// Nintendo's sead::CriticalSection.
// 0x14 bytes, as far as is known
class sead::CriticalSection : public sead::IDisposer
{
public:
    CriticalSection(); // 0010B830
    CriticalSection(sead::Heap* a1); // 0010EEE8
    ~CriticalSection(); // 0049116C
    void lock(); // 0010C0B8
    void unlock(); // 0010EEE0
    bool tryLock(); // 003CD8E0

    s32 unk10; // 10
};
