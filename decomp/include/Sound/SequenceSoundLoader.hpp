#pragma once

#include "Sound/LoadItemInfo.hpp"
#include "Sound/SoundTask.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { class SoundDataManager; } }
namespace nw { namespace snd { class SoundPlayer; } }
namespace nw { namespace snd { namespace internal { class PlayerHeap; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundLoader; } } } }

// Loads the files of a sequence sound that aren't in memory yet into the player's heap.
// 0x80 bytes, as far as is known
class nw::snd::internal::driver::SequenceSoundLoader : public nw::snd::internal::Task
{
public:
    SequenceSoundLoader() : nw::snd::internal::Task(), mSoundArchive(NULL), mSoundDataManager(NULL), mSoundPlayer(NULL) {}
    virtual void execute(); // 0041B2F0 v08
    bool isInUse(); // 0041B530
    void freePlayerHeap(); // 0041B54C

    nw::snd::SoundArchive* mSoundArchive; // 1C
    nw::snd::SoundDataManager* mSoundDataManager; // 20
    nw::snd::SoundPlayer* mSoundPlayer; // 24
    nw::snd::internal::LoadItemInfo mSequenceFile; // 28
    nw::snd::internal::LoadItemInfo mBankFiles[4]; // 30
    void* mLoadedSequenceFile; // 50
    void* mLoadedBankFiles[4]; // 54
    void* mLoadedWaveArchiveFiles[4]; // 64
    bool mIsLoadIndividual[4]; // 74
    nw::snd::internal::PlayerHeap* mPlayerHeap; // 78
    bool mIsSucceeded; // 7C
    u8 unk7D[0x3];
};
