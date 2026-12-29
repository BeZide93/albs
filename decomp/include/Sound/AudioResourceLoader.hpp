#pragma once

#include "Sound/AudioArchiveKind.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class AudioResourceLoader; }
namespace sead { class AudioSystem; }
namespace sead { class Heap; }

// 0x30 bytes
class sead::AudioResourceLoader
{
public:
    AudioResourceLoader(); // 001097A4
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual void load(sead::AudioSystem* system); // 004991E4 v10
    virtual void setUpPlayer(); // 004992EC v14
    virtual void vf18(); // 00499408 v18
    void openArchive(sead::Heap* heap); // 004991F0
    void setUpPlayer(sead::Heap* heap); // 004992F4
    void setPath(const sead::SafeString& path); // 00109790

    AudioArchiveKind mArchiveKind; // 4
    u8 unk5[0x3];
    sead::Heap* mHeap; // 8
    s32 mDataHeapSize; // C
    s32 mExtraStreamBufferSize; // 10
    f32 mStreamBufferScale; // 14
    s32 mStreamCacheSizePerSound; // 18
    s32 mUserParamSizePerSound; // 1C
    sead::SafeString mPath; // 20
    void* mArchiveData; // 28
    sead::AudioSystem* mSystem; // 2C
};
