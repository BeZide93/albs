#pragma once

#include "Types.hpp"

namespace sead { class AudioFxMgr; }
namespace sead { class AudioFxObject; }
namespace sead { class AudioFxSocket; }
namespace sead { class AudioSystem; }
namespace sead { class Heap; }

// 0x1c bytes
class sead::AudioFxMgr
{
public:
    AudioFxMgr(); // 001095EC
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual void initialize(sead::AudioSystem* system, sead::Heap* heap); // 0048CB18 v14
    virtual void finalize(); // 0048CEC0 v18
    virtual void calc(); // 0048CBFC v1C
    bool attach(s32 bus, sead::AudioFxObject* fx, sead::Heap* heap); // 0048CD0C
    void resume(); // 0048CE10
    void suspend(s32 fadeFrames); // 0048CE44

    s32 unk4; // 4
    s32 unk8; // 8
    sead::AudioSystem* mSystem; // C
    s32 mSocketNum; // 10
    bool mIsInitialized; // 14
    u8 unk15[0x3];
    sead::AudioFxSocket** mSockets; // 18
};
