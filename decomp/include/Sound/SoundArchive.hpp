#pragma once

#include "Library/OsConfigDsp.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class FileInfo; } }
namespace nw { namespace snd { class GroupInfo; } }
namespace nw { namespace snd { class PlayerInfo; } }
namespace nw { namespace snd { class SequenceSoundInfo; } }
namespace nw { namespace snd { class Sound3DInfo; } }
namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { class SoundArchiveParametersHook; } }
namespace nw { namespace snd { class SoundArchivePlayerInfo; } }
namespace nw { namespace snd { class SoundInfo; } }
namespace nw { namespace snd { class StreamSoundInfo; } }
namespace nw { namespace snd { class StreamSoundInfo2; } }
namespace nw { namespace snd { class WaveArchiveInfo; } }
namespace nw { namespace snd { class WaveSoundInfo; } }
namespace nw { namespace snd { namespace internal { class ArchiveFileStream; } } }
namespace nw { namespace snd { namespace internal { class SoundArchiveFileReader; } } }

// 0x11c bytes, as far as is known
class nw::snd::SoundArchive
{
public:
    SoundArchive(); // 00408B94
    virtual ~SoundArchive(); // 00408BC8 v00
    virtual void* getFileAddress(u32 fileId) = 0; // v08
    virtual u32 getRequiredStreamBufferSize() = 0; // v0C
    virtual nw::snd::internal::ArchiveFileStream* openStream(void* buffer, s32 size, u32 begin, u32 length) = 0; // v10
    virtual void* openExternalStream(void* buffer, s32 size, const char* path, void* cacheBuffer, u32 cacheSize, s32 priority) = 0; // v14
    bool readStreamSoundInfo(u32 soundId, nw::snd::StreamSoundInfo* info); // 00569A64
    bool readWaveSoundInfo(u32 soundId, nw::snd::WaveSoundInfo* info); // 00569BBC
    bool readSoundGroupInfo(u32 groupId, void* info); // 00569C10
    bool readSoundArchivePlayerInfo(nw::snd::SoundArchivePlayerInfo* info); // 00569C64
    bool readStreamSoundInfo2(u32 soundId, nw::snd::StreamSoundInfo2* info); // 00569CB0
    u32 getWaveArchiveCount(); // 0056CE98
    void* getWaveArchiveIdTable(u32 itemId); // 0056D220
    bool isAvailable(); // 00569658
    bool readBankInfo(u32 bankId, void* info); // 00569668
    bool readGroupInfo(u32 groupId, nw::snd::GroupInfo* info); // 005696BC
    bool readWaveArchiveInfo(u32 waveArchiveId, nw::snd::WaveArchiveInfo* info); // 00569AB8
    bool readFileInfo(u32 fileId, nw::snd::FileInfo* info); // 00569B0C
    const char* getItemLabel(u32 itemId); // 0056CAD4
    s32 getSoundType(u32 soundId); // 0056CB18
    u32 getPlayerCount(); // 0056CD08
    u32 getFileCount(); // 0056CAB8
    u32 getItemFileId(u32 itemId); // 0056CBF8
    bool readSequenceSoundInfo(u32 soundId, nw::snd::SequenceSoundInfo* info); // 00569B68
    bool readSoundInfo(u32 soundId, nw::snd::SoundInfo* info); // 00569710
    bool readPlayerInfo(u32 playerId, nw::snd::PlayerInfo* info); // 00569764
    bool readSound3DInfo(u32 soundId, nw::snd::Sound3DInfo* info); // 005697E0
    void setExternalFileRoot(const char* path); // 00408974
    void finalize(); // 00408B7C
    void initialize(nw::snd::internal::SoundArchiveFileReader* fileReader); // 004088FC
    nw::snd::internal::ArchiveFileStream* openFileStream(u32 fileId, void* buffer, s32 size, void* cacheBuffer, u32 cacheSize, const char* externalPath, s32 priority); // 00408A10
    nw::snd::internal::ArchiveFileStream* openExternalFileStream(void* buffer, s32 size, const char* path, void* cacheBuffer, u32 cacheSize, s32 priority); // 005698CC
    u32 getGroupCount(); // 0056CBDC
    u32 getSoundUserParam(u32 soundId); // 00569884

    nw::snd::internal::SoundArchiveFileReader* mFileReader; // 4
    nw::snd::SoundArchiveParametersHook* mParametersHook; // 8
    char mExternalFileRoot[256]; // C
    u32 mFileBlockOffset; // 10C
    nn::os::CriticalSection mFileLock; // 110
};
