#pragma once

#include "Types.hpp"

namespace sead { class AudioStopper; }
namespace sead { class AudioSystem; }

// Belongs to sead::AudioSystem, which lets it do its work in every frame; only the console's own version does something.
// 0x8 bytes, as far as is known
class sead::AudioStopper
{
public:
    AudioStopper(); // 0048CF5C
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual void vf04(); // 0048CF70 v04
    virtual sead::AudioStopper* initialize(sead::AudioSystem* system); // 0048CF54 v08
    virtual void calc() = 0; // v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual bool isStopping(); // 0057E050 v14

    sead::AudioSystem* mSystem; // 4
};
