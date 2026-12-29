#pragma once

#include "Library/Sound/BlockReference.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class FileInfo; } }
namespace nw { namespace snd { class GroupInfo; } }
namespace nw { namespace snd { class PlayerInfo; } }
namespace nw { namespace snd { class SequenceSoundInfo; } }
namespace nw { namespace snd { class Sound3DInfo; } }
namespace nw { namespace snd { class SoundArchivePlayerInfo; } }
namespace nw { namespace snd { class SoundInfo; } }
namespace nw { namespace snd { class StreamSoundInfo; } }
namespace nw { namespace snd { class StreamSoundInfo2; } }
namespace nw { namespace snd { class WaveArchiveInfo; } }
namespace nw { namespace snd { class WaveSoundInfo; } }
namespace nw { namespace snd { namespace internal { class SoundArchiveFileReader; } } }
namespace nw { namespace snd { namespace internal { class SoundArchiveInfoBlock; } } }
namespace nw { namespace snd { namespace internal { class SoundArchiveStringBlock; } } }

// 0x40 bytes, as far as is known
class nw::snd::internal::SoundArchiveFileReader
{
public:
    SoundArchiveFileReader(); // 00413648
    bool readSoundGroupInfo(u32 groupId, void* info); // 0056CE2C
    void* getWaveArchiveIdTable(u32 itemId); // 0056D228
    bool readSoundArchivePlayerInfo(nw::snd::SoundArchivePlayerInfo* info); // 0056D38C
    bool readWaveSoundInfo(u32 soundId, nw::snd::WaveSoundInfo* info); // 0056CDC0
    bool readStreamSoundInfo(u32 soundId, nw::snd::StreamSoundInfo* info); // 0056CEB4
    bool readWaveArchiveInfo(u32 waveArchiveId, nw::snd::WaveArchiveInfo* info); // 0056D128
    bool readStreamSoundInfo2(u32 soundId, nw::snd::StreamSoundInfo2* info); // 0056D164
    bool readSequenceSoundInfo(u32 soundId, nw::snd::SequenceSoundInfo* info); // 0056D31C
    u32 getWaveArchiveCount(); // 0056CEA0
    s32 getInfoBlockSize(); // 0056ADA8
    s32 getFileBlockOffset(); // 0056ADE8
    s32 getInfoBlockOffset(); // 0056AE28
    s32 getStringBlockSize(); // 0056AE68
    s32 getStringBlockOffset(); // 0056AEA0
    void setInfoBlock(void* block); // 0041361C
    void setStringBlock(void* block); // 00413628
    void initialize(void* header); // 004135B4
    void finalize(); // 00413634
    bool readFileInfo(u32 fileId, nw::snd::FileInfo* info); // 0056CB68
    u32 getGroupCount(); // 0056CBE4
    u32 getItemFileId(u32 itemId); // 0056CC00
    bool readGroupInfo(u32 groupId, nw::snd::GroupInfo* info); // 0056CC08
    u32 getFileCount(); // 0056CAC0
    const char* getItemLabel(u32 itemId); // 0056CADC
    s32 getSoundType(u32 soundId); // 0056CB20
    bool readBankInfo(u32 bankId, u32* outFileId); // 0056CB40
    bool readSoundInfo(u32 soundId, nw::snd::SoundInfo* info); // 0056CC94
    u32 getPlayerCount(); // 0056CD10
    bool readPlayerInfo(u32 playerId, nw::snd::PlayerInfo* info); // 0056CD24
    bool readSound3DInfo(u32 soundId, nw::snd::Sound3DInfo* info); // 0056CD54
    u32 getSoundUserParam(u32 soundId); // 0056CDA0
    bool readSoundUserParam(u32 soundId, s32 index, u32* out); // 0056CE68
    s32 getItemId(const char* name); // 0056D3EC

    u8 unk0[0x8];
    u32 mVersion; // 8
    u8 unkC[0x8];
    nw::snd::internal::BlockReference mBlocks[3]; // 14
    nw::snd::internal::SoundArchiveStringBlock* mStringBlock; // 38
    nw::snd::internal::SoundArchiveInfoBlock* mInfoBlock; // 3C
};
