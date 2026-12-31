#pragma once

#include "Library/OsConfigDsp.hpp"
#include "Library/OsLightEvent.hpp"
#include "Net/BoxName.hpp"
#include "Types.hpp"

struct S_003D30B8;
namespace nn { namespace fnd { class ExpHeap; } }
namespace nn { namespace fnd { class ExpHeapAllocator; } }

// A heap whose blocks can be freed one by one.
// 0x64 bytes, as far as is known
class nn::fnd::ExpHeap
{
public:
    void initialize(s32 address, s32 size, s32 flags); // 00102588
    void finalize(); // 003D308C
    void* allocate(s32 size, s32 alignment, u16 group, s32 mode, bool isReused); // 0010AC54
    void free(void* memory); // 003D306C

    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    nn::fnd::ExpHeapHead mHead; // 18
    s32 mAllocationNum; // 54
    nn::os::CriticalSection mLock; // 58
};

// 0x10 bytes, as far as is known
struct S_003D30B8
{
    u16 unk0; // 0
    u16 unk2; // 2
    s32 unk4; // 4
    S_003D30B8* unk8; // 8
    S_003D30B8* unkC; // C
};

// Lets the library's parts take their memory from an ExpHeap without knowing what it is.
// 0xc bytes, as far as is known
class nn::fnd::ExpHeapAllocator : public nn::fnd::IAllocator
{
public:
    virtual void* allocate(u32 size, s32 alignment); // 00676788 v00
    virtual void free(void* memory); // 00676758 v04
    virtual void vf08(); // 003D30B4 v08

    nn::fnd::ExpHeap* mHeap; // 4
    u8 mGroupId; // 8
    u8 mAllocMode; // 9
    bool mUsesMarginOfAlignment; // A
    u8 unkB[0x1];
};

namespace nn { namespace fnd { void freeToExpHeap(nn::fnd::ExpHeapHead* heap, void* memory); } } // 003D30B8
namespace nn { namespace fnd { void destroyExpHeap(nn::fnd::ExpHeapHead* heap); } } // 003D3254
