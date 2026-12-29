#pragma once

#include "Sound/LoadItemInfo.hpp"
#include "Sound/SoundTask.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { class SoundDataManager; } }
namespace nw { namespace snd { class SoundPlayer; } }
namespace nw { namespace snd { namespace internal { class PlayerHeap; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class WaveSoundLoader; } } } }

// Loads the files of a wave sound that aren't in memory yet into the player's heap.
// 0x44 bytes, as far as is known
class nw::snd::internal::driver::WaveSoundLoader : public nw::snd::internal::Task
{
public:
    WaveSoundLoader() : nw::snd::internal::Task(), mSoundArchive(NULL), mSoundDataManager(NULL), mSoundPlayer(NULL), mWaveSoundIndex(0) {}
    virtual void execute(); // 004189C8 v08
    bool isInUse(); // 00418AE4
    void freePlayerHeap(); // 00418B00

    nw::snd::SoundArchive* mSoundArchive; // 1C
    nw::snd::SoundDataManager* mSoundDataManager; // 20
    nw::snd::SoundPlayer* mSoundPlayer; // 24
    nw::snd::internal::LoadItemInfo mWaveSoundFile; // 28
    s32 mWaveSoundIndex; // 30
    void* mLoadedWaveSoundFile; // 34
    void* mLoadedWaveFile; // 38
    nw::snd::internal::PlayerHeap* mPlayerHeap; // 3C
    bool mIsSucceeded; // 40
    u8 unk41[0x3];
};
