#pragma once

#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class AudioFxObject; }
namespace sead { class Heap; }

// Nintendo's sead::AudioFxObject.
// 0x18 bytes, as far as is known
class sead::AudioFxObject
{
public:
    AudioFxObject(); // 0010C908
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    SEAD_RTTI_BASE(sead::AudioFxObject);
    bool allocateBuffer(); // 0048C7F8
    void freeBuffer(); // 0048C91C
    u32 getRequiredMemSize(); // 0048C980

    void* mFx; // 4
    void* mBuffer; // 8
    sead::Heap* mHeap; // C
    sead::ListNode mListNode; // 10
};
