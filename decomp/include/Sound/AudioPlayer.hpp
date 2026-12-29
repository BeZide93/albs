#pragma once

#include "Sound/SoundArchivePlayer.hpp"
#include "Sound/SoundSource.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { class SoundHandle; } }
namespace nw { namespace snd { class StartInfo; } }
namespace sead { class AudioDataHeap; }
namespace sead { class AudioDataMgr; }
namespace sead { class AudioPlayer; }
namespace sead { class AudioPlayerSetupArg; }
namespace sead { class Heap; }

// 0x16c bytes
class sead::AudioPlayer : public nw::snd::SoundStartable, public nw::snd::SoundArchivePlayer
{
public:
    SEAD_RTTI_OVERRIDE(sead::AudioPlayer, nw::snd::SoundStartable);
    AudioPlayer(); // 0010B64C
    virtual ~AudioPlayer(); // 0048EEC0 v08
    virtual void vf10(); // 0048EABC v10
    virtual void finalize(); // 0048ED90 v14
    virtual void calc(); // 0048ECF4 v18
    virtual s32 setupSound(nw::snd::SoundHandle* handle, u32 soundId, bool isHeld, nw::snd::StartInfo* startInfo); // v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual s32 vf2C() { return 0; } // never called: not in the game, v2C
    virtual s32 vf30() { return 0; } // never called: not in the game, v30
    virtual s32 vf34() { return 0; } // never called: not in the game, v34
    virtual s32 vf38() { return 0; } // never called: not in the game, v38
    void pauseAll(s32 fadeFrames); // 0048EE5C
    void resumeAll(s32 fadeFrames); // 0048EAC0
    void stopAll(s32 fadeFrames); // 0048ED44
    void setUp(sead::AudioPlayerSetupArg* arg); // 0048EB14
    void setUp(s32 extraStreamBufferSize, s32 streamCacheSizePerSound, s32 userParamSizePerSound, sead::Heap* heap); // 0048EB80
    void setUp(nw::snd::SoundArchive* archive, s32 streamBufferSize, s32 streamCacheSizePerSound, s32 userParamSizePerSound, sead::Heap* heap); // 0048EBE8
    void createDataHeap(s32 size, sead::Heap* heap); // 00495760
    void update(); // 0048ECF0

    s32 unk11C; // 11C
    void* mSetupBuffer; // 120
    s32 mRequiredBufferSize; // 124
    void* mStreamBuffer; // 128
    s32 mStreamBufferSize; // 12C
    s32 mRequiredStreamBufferSize; // 130
    s32 unk134; // 134
    void* mStreamCacheBuffer; // 138
    s32 mStreamCacheSize; // 13C
    sead::AudioDataMgr* mDataMgr; // 140
    sead::AudioDataHeap* mDataHeap; // 144
    bool mIsPaused; // 148
    u8 unk149[0x3];
    sead::CriticalSection mCriticalSection; // 14C
    u8 unk160[0x8];
    bool mUsesLock; // 168
    u8 unk169[0x3];
};
