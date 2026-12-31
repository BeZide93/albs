#pragma once

#include "Library/SndSequenceTrackParam.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/StreamDataLoadTask.hpp"
#include "Sound/StreamSoundPlayer.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class StreamDataInfo; } }
namespace nw { namespace snd { class StreamSoundHandle; } }
namespace nw { namespace snd { namespace internal { class StreamSound; } } }
namespace nw { namespace snd { namespace internal { class StreamSoundInstanceManager; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class BasicSoundPlayer; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamBufferPool; } } } }

// 0x2c30 bytes, as far as is known
class nw::snd::internal::StreamSound : public nw::snd::internal::BasicSound
{
public:
    StreamSound(nw::snd::internal::StreamSoundInstanceManager* manager); // 0040F100
    ~StreamSound(); // 0040F184
    virtual void* getRuntimeTypeInfo(); // 0056A198 v00
    virtual void initialize(); // 0040EAE4 v0C
    virtual void finalize(); // 0040F084 v10
    virtual bool isPrepared(); // 0056A180 v14
    virtual bool isAttachedTempSpecialHandle(); // 0040EF3C v18
    virtual void detachTempSpecialHandle(); // 00409B7C v1C
    virtual nw::snd::internal::driver::BasicSoundPlayer* getBasicSoundPlayer(); // 0040EF34 v20
    virtual void onUpdatePlayerPriority(); // 0040EE8C v24
    virtual void updateMoveValue(); // 0040ED7C v28
    virtual void updateParam(); // 0040EC00 v30
    bool readStreamDataInfo(nw::snd::StreamDataInfo* out); // 0056A1A4
    void setTrackVolume(s32 trackMask, s32 frames, f32 volume); // 0040ECC8
    s32 getPlaySamplePosition(); // 0056A1C0
    void setup(nw::snd::internal::driver::StreamBufferPool* bufferPool, s32 allocChannelCount, u16 allocTrackFlags, f32 pitch, void* trackInfos, u8 streamType, bool isLoop, u32 loopStartFrame, u32 loopEndFrame, u8 mainSend, u8* fxSend); // 0040EF54
    void prepare(s32 startOffsetType, s32 startOffset, void* fileStream); // 0040F028
    void setTrackPan(s32 trackMask, f32 pan); // 0040EBA8
    void setTrackSurroundPan(s32 trackMask, f32 surroundPan); // 0040EE34

    nw::snd::internal::driver::StreamSoundPlayer mPlayer; // 114
    nw::snd::internal::driver::StreamSoundLoader mLoader; // 1DAC
    nw::snd::StreamSoundHandle* mTempSpecialHandle; // 29E0
    nw::snd::internal::StreamSoundInstanceManager* mManager; // 29E4
    nw::snd::internal::MoveValue mTrackVolumes[4]; // 29E8
    u8 unk2A28[0x204];
    u16 mAllocTrackFlags; // 2C2C
    bool mIsInitialized; // 2C2E
    u8 unk2C2F[0x1];
};
