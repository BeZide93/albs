#pragma once

#include "Raw.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundArchiveFileReaderInfo.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class FileInfo; } }
namespace nw { namespace snd { class MemorySoundArchive; } }
namespace nw { namespace snd { class WaveArchiveInfo; } }
namespace nw { namespace snd { namespace internal { class ArchiveFileStream; } } }
namespace nw { namespace snd { namespace internal { class FileInfoRecord; } } }
namespace nw { namespace snd { namespace internal { class InternalFileInfo; } } }

// 0xc bytes, as far as is known
class nw::snd::FileInfo
{
public:
    u32 mFileSize; // 0
    u32 mOffset; // 4
    const char* mExternalPath; // 8
};

// 0xc bytes, as far as is known
class nw::snd::WaveArchiveInfo
{
public:
    u32 mFileId; // 0
    u32 mWaveCount; // 4
    bool mIsLoadIndividual; // 8
    u8 unk9[0x3];
};

// Where the sound archive has a file: inside itself or beside it.
// 0x8 bytes, as far as is known
class nw::snd::internal::FileInfoRecord
{
public:
    const char* getExternalFilePath(); // 0056B80C
    s32 getLocationType(); // 0056B838
    nw::snd::internal::InternalFileInfo* getInternalFileInfo(); // 0056B85C

    u16 mLocationType; // 0
    u8 unk2[0x2];
    s32 mLocationOffset; // 4
};

// A sound archive that lies in memory as a whole.
// 0x160 bytes, as far as is known
class nw::snd::MemorySoundArchive : public nw::snd::SoundArchive
{
public:
    MemorySoundArchive(); // 00409DAC
    ~MemorySoundArchive(); // 00409DD4
    virtual void* getFileAddress(u32 fileId); // 00569DE8 v08
    virtual nw::snd::internal::ArchiveFileStream* openStream(void* buffer, s32 size, u32 begin, u32 length); // 00409CD8 v10
    virtual void* openExternalStream(void* buffer, s32 size, const char* path, void* cacheBuffer, u32 cacheSize, s32 priority); // 00569DC0 v14
    s32 getItemId(const char* name); // 0056D3E4
    bool initialize(void* data); // 00409C60
    void finalize(); // 00408B58
    virtual u32 getRequiredStreamBufferSize() { return 0; } // never called: not in the game, v0C

    void* mData; // 11C
    nw::snd::internal::SoundArchiveFileReader mReader; // 120
};
