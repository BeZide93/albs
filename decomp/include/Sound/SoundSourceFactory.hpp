#pragma once

#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class Actor;
class EventPlayerHost;
class SoundSource;

// Hands out the sound sources of one actor and takes them back.
// 0x1c bytes
class SoundSourceFactory
{
public:
    SoundSourceFactory(EventPlayerHost* host, Actor* actor); // 002978FC
    virtual SoundSource* create(); // 0029788C v00
    virtual void release(SoundSource* source); // 002978EC v04
    virtual sead::Matrix34f* getMatrix(const char* boneName); // 00540AF8 v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual ~SoundSourceFactory(); // 00297934 v20

    sead::IDisposer mDisposer; // 4
    EventPlayerHost* mHost; // 14
    Actor* mActor; // 18
};
