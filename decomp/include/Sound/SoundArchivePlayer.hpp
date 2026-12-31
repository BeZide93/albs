#pragma once

#include "Sound/MmlParser.hpp"
#include "Sound/MmlSequenceTrackAllocator.hpp"
#include "Sound/SequenceNoteOnCallback.hpp"
#include "Sound/SequenceSoundInstanceManager.hpp"
#include "Sound/SequenceSoundLoaderManager.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Sound/StreamBufferPool.hpp"
#include "Sound/WaveSoundInstanceManager.hpp"
#include "Sound/WaveSoundLoaderManager.hpp"
#include "Types.hpp"

struct S_00409DE4;
namespace nw { namespace snd { class SoundActor; } }
namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { class SoundArchiveFilesHook; } }
namespace nw { namespace snd { class SoundArchivePlayer; } }
namespace nw { namespace snd { class SoundDataManager; } }
namespace nw { namespace snd { class StartInfo; } }
namespace nw { namespace snd { namespace internal { class SequenceSound; } } }
namespace nw { namespace snd { namespace internal { class StreamSound; } } }
namespace nw { namespace snd { namespace internal { class WaveSound; } } }

// Starts sounds of a sound archive: it owns the sound objects, the players and the loading tasks.
// 0x118 bytes, as far as is known
class nw::snd::SoundArchivePlayer
{
public:
    SoundArchivePlayer(); // 0010C67C
    virtual ~SoundArchivePlayer(); // 0040C55C v00
    virtual s32 setupSound(nw::snd::SoundHandle* handle, u32 soundId, bool isHeld, nw::snd::StartInfo* startInfo); // 0040A32C v08
    s32 prepareWaveSoundImpl(nw::snd::internal::WaveSound* sound, nw::snd::SoundInfo* soundInfo, nw::snd::WaveSoundInfo* waveSoundInfo, s32 startOffsetType, s32 startOffset, nw::snd::StartInfoWaveSound* externalInfo); // 0040A588
    s32 setupSoundImpl(nw::snd::SoundHandle* handle, u32 soundId, nw::snd::internal::AmbientInfo* ambientInfo, nw::snd::SoundActor* actor, bool holdFlag, nw::snd::StartInfo* startInfo); // 0040A7EC
    s32 prepareStreamSoundImpl(nw::snd::internal::StreamSound* sound, nw::snd::SoundInfo* soundInfo, nw::snd::StreamSoundInfo* streamSoundInfo, nw::snd::StreamSoundInfo2* streamSoundInfo2, s32 startOffsetType, s32 startOffset, void* externalInfo); // 0040B28C
    s32 prepareSequenceSoundImpl(nw::snd::internal::SequenceSound* sound, nw::snd::SoundInfo* soundInfo, nw::snd::SequenceSoundInfo* sequenceSoundInfo, s32 startOffsetType, s32 startOffset, nw::snd::StartInfoSequenceSound* externalInfo); // 0040B7B8
    bool isAvailable(); // 00569F1C
    u32 getRequiredMemSize(nw::snd::SoundArchive* archive, s32 userParamSizePerSound); // 00569F3C
    u32 getRequiredStreamCacheSize(nw::snd::SoundArchive* archive, s32 sizePerSound); // 0056A0A0
    u32 getRequiredStreamBufferSize(nw::snd::SoundArchive* archive); // 0056A0D0
    bool setupWaveSound(s32 count, void** buffer, void* bufferEnd); // 00409F8C
    bool setupSoundPlayer(nw::snd::SoundArchive* archive, void** buffer, void* bufferEnd); // 0040A180
    bool setupSequenceSound(s32 count, void** buffer, void* bufferEnd); // 0040A35C
    bool setupUserParamForBasicSound(void** buffer, void* bufferEnd, u32 userParamSize); // 0040BD34
    bool setupMram(nw::snd::SoundArchive* archive, void* buffer, u32 size, u32 userParamSize); // 0040C38C
    bool initialize(S_00409DE4* param); // 00409DE4
    void finalize(); // 0040C0CC
    void update(); // 0040BE08
    nw::snd::SoundPlayer* getSoundPlayer(u32 playerId); // 00409F74

    nw::snd::SoundArchive* mSoundArchive; // 4
    nw::snd::internal::SequenceNoteOnCallback mSequenceCallback; // 8
    void* mSequenceUserProcCallback; // 10
    void* mSequenceUserProcCallbackArg; // 14
    u32 mSoundPlayerCount; // 18
    nw::snd::SoundPlayer* mSoundPlayers; // 1C
    nw::snd::internal::SequenceSoundInstanceManager mSequenceSoundInstanceManager; // 20
    nw::snd::internal::driver::SequenceSoundLoaderManager mSequenceSoundLoaderManager; // 40
    nw::snd::internal::WaveSoundInstanceManager mWaveSoundInstanceManager; // 6C
    nw::snd::internal::driver::WaveSoundLoaderManager mWaveSoundLoaderManager; // 8C
    nw::snd::internal::StreamSoundInstanceManager mStreamSoundInstanceManager; // B8
    nw::snd::internal::driver::StreamBufferPool mStreamBufferPool; // D8
    nw::snd::internal::driver::MmlSequenceTrackAllocator* mSequenceTrackAllocator; // F0
    nw::snd::internal::driver::MmlSequenceTrackAllocator mMmlSequenceTrackAllocator; // F4
    nw::snd::internal::driver::MmlParser mMmlParser; // 100
    void* mSetupBufferAddress; // 104
    u32 mSetupBufferSize; // 108
    u32 mSoundUserParamSize; // 10C
    nw::snd::SoundDataManager* mSoundDataManager; // 110
    nw::snd::SoundArchiveFilesHook* mSoundArchiveFilesHook; // 114
};
