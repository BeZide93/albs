#pragma once

#include "Sound/SoundArchiveLoader.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { class SoundDataManager; } }
namespace nw { namespace snd { namespace internal { class FileAddressTable; } } }

// 0x220 bytes, as far as is known
class nw::snd::SoundDataManager
{
public:
    SoundDataManager(); // 0010D370
    virtual ~SoundDataManager(); // 004095FC v00
    virtual void invalidateData(void* start, void* end); // 00409454 v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual void* getFileAddressFromTable(u32 fileId); // 00569D94 v10
    virtual void* getFileAddressImpl(u32 fileId); // 00569D04 v14
    void* getFileAddress(u32 fileId); // 00569D88
    u32 getRequiredMemSize(nw::snd::SoundArchive* soundArchive); // 00569D68
    bool initialize(nw::snd::SoundArchive* soundArchive, void* buffer, u32 size); // 00409348
    void finalize(); // 0040959C
    void* setFileAddressToTable(u32 fileId, void* address); // 0058E498
    void* getFileAddressForLoader(u32 fileId); // 0058E538

    s32 unk4; // 4
    s32 unk8; // 8
    nw::snd::internal::SoundArchiveLoader mSoundArchiveLoader; // C
    nw::snd::internal::FileAddressTable* mFileTable; // 218
    void* mFileManager; // 21C
};
