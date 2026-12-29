#pragma once

#include "Library/Sound/PlayerHeapFileAddress.hpp"
#include "Sound/SoundArchiveLoader.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { namespace internal { class PlayerHeapDataManager; } } }

// Keeps track of the files loaded for a single sound while a loader task runs.
// 0x264 bytes, as far as is known
class nw::snd::internal::PlayerHeapDataManager
{
public:
    PlayerHeapDataManager(); // 0041308C
    virtual ~PlayerHeapDataManager(); // 004130D0 v00
    virtual void invalidateData(void* start, void* end); // 0041302C v08
    virtual void* setFileAddressToTable(u32 fileId, void* address); // 0058E4BC v0C
    virtual void* getFileAddressFromTable(u32 fileId); // 0056C768 v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    void initialize(nw::snd::SoundArchive* soundArchive); // 004112FC
    void finalize(); // 00413060
    void* getFileAddressImpl(u32 fileId); // 0058E59C

    s32 unk4; // 4
    s32 unk8; // 8
    nw::snd::internal::SoundArchiveLoader mSoundArchiveLoader; // C
    nw::snd::internal::PlayerHeapFileAddress mFileAddresses[9]; // 218
    bool mIsInitialized; // 260
    bool mIsFinalized; // 261
    u8 unk262[0x2];
};
