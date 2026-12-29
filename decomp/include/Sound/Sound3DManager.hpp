#pragma once

#include "Library/LinkListConstructors.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class Sound3DEngine; } }
namespace nw { namespace snd { class Sound3DManager; } }
namespace nw { namespace snd { class Sound3DParam; } }
namespace nw { namespace snd { class SoundAmbientParam; } }
namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { namespace internal { class BasicSound; } } }

// The same class as nw::snd::Sound3DManager, by its constructor.
// 0x3c bytes
class nw::snd::Sound3DManager
{
public:
    Sound3DManager(); // 0010C51C
    virtual void* allocAmbientArg(u32 size); // v00
    virtual void freeAmbientArg(void* arg, nw::snd::internal::BasicSound* sound); // v04
    virtual void updateAmbientParam(nw::snd::Sound3DParam* param, u32 soundId, nw::snd::SoundAmbientParam* ambientParam); // 00408FD0 v08
    virtual s32 getAmbientPriority(nw::snd::Sound3DParam* param, u32 soundId); // 00408F94 v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    bool initialize(nw::snd::SoundArchive* archive, void* buffer, u32 size); // 00408EC4
    u32 getRequiredMemSize(nw::snd::SoundArchive* archive); // 00408F50
    bool finalize(); // 00409008

    s32 unk4; // 4
    nw::snd::internal::PoolImpl mParamPool; // 8
    nw::ut::internal::LinkListImpl mListenerList; // C
    nw::snd::Sound3DEngine* mEngine; // 18
    s32 mMaxPriorityReduction; // 1C
    f32 mPanRange; // 20
    f32 mSonicVelocity; // 24
    s32 mBiquadFilterType; // 28
    void* mBuffer; // 2C
    u32 mBufferSize; // 30
    s32 unk34; // 34
    bool mIsInitialized; // 38
    u8 unk39[0x3];
};
