#pragma once

#include "Sound/AudioStopper.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

struct S_0049E89C_0;
namespace sead { class AudioPlayer; }
namespace sead { class AudioRenderer; }
namespace sead { class AudioResourceLoader; }
namespace sead { class AudioStopperCtr; }
namespace sead { class AudioSystem; }
namespace sead { class AudioSystemArg; }
namespace sead { class Heap; }

// 0x3c bytes, as far as is known
class sead::AudioSystem
{
public:
    void calc(); // 0049E89C
    void initialize(sead::AudioSystemArg* arg, sead::Heap* heap); // 0049E9DC
    static sead::AudioSystem* createInstance(sead::Heap* heap); // 0049E74C
    static void deleteInstance(); // 0049E800
    void finalize(); // 0049E92C

    S_0049E89C_0* unk0; // 0
    sead::IDisposer unk4; // 4
    sead::AudioRenderer* mRenderer; // 14
    sead::AudioStopper* unk18; // 18
    sead::AudioPlayer* mPlayer; // 1C
    sead::AudioResourceLoader* mResourceLoader; // 20
    sead::ListImpl mModules; // 24
    s32 mModulesOffset; // 30
    sead::Heap* mHeap; // 34
    bool mIsInitialized; // 38
    bool mOwnsRenderer; // 39
    u8 unk3A; // 3A
    bool mOwnsPlayer; // 3B
};

// Waits until the master volume has faded to nothing and then stops all sounds.
// 0x10 bytes
class sead::AudioStopperCtr : public sead::AudioStopper
{
public:
    AudioStopperCtr(); // 00493EAC
    virtual void vf04(); // 00493EDC v04
    virtual sead::AudioStopper* initialize(sead::AudioSystem* system); // 0048CF50 v08
    virtual void calc(); // 00493D8C v0C
    virtual bool isStopping(); // 0057EE84 v14

    u8 mStopState; // 8
    u8 mFadeState; // 9
    u8 unkA[0x2];
    f32 unkC; // C
};
