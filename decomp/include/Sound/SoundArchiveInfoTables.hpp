#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class FileInfoRecord; } } }
namespace nw { namespace snd { namespace internal { class GroupInfoRecord; } } }
namespace nw { namespace snd { namespace internal { class InfoTable; } } }
namespace nw { namespace snd { namespace internal { class PlayerInfoRecord; } } }
namespace nw { namespace snd { namespace internal { class SoundArchiveInfoBlock; } } }
namespace nw { namespace snd { namespace internal { class SoundInfoRecord; } } }

// 0x40 bytes, as far as is known
class nw::snd::internal::SoundArchiveInfoBlock
{
public:
    void* getWaveArchiveInfo(u32 waveArchiveId); // 0056B41C
    void* getSoundArchivePlayerInfo(); // 0056B464
    nw::snd::internal::SoundInfoRecord* getSoundInfo(u32 soundId); // 0056AF9C
    void* getSoundGroupInfo(u32 groupId); // 0056B3E0
    void* getBankInfo(u32 bankId); // 0056AEF8
    void* getSoundGroupInfoTable(); // 0056B488
    nw::snd::internal::FileInfoRecord* getFileInfo(u32 fileId); // 0056AF34
    nw::snd::internal::GroupInfoRecord* getGroupInfo(u32 groupId); // 0056AF60
    u32 getItemFileId(u32 itemId); // 0056AFD8
    nw::snd::internal::InfoTable* getGroupInfoTable(); // 0056B470
    nw::snd::internal::PlayerInfoRecord* getPlayerInfo(u32 playerId); // 0056B164
    s32 getItemStringId(u32 itemId); // 0056B1A0
    nw::snd::internal::InfoTable* getFileInfoTable(); // 0056B458
    nw::snd::internal::InfoTable* getPlayerInfoTable(); // 0056B47C
    nw::snd::internal::InfoTable* getWaveArchiveInfoTable(); // 0056B494

    u8 unk0[0x4];
    u32 mSoundInfoTableOffset; // 4
    u8 unk8[0x4];
    u32 mSoundGroupInfoTableOffset; // C
    u8 unk10[0x4];
    u32 mBankInfoTableOffset; // 14
    u8 unk18[0x4];
    u32 mWaveArchiveInfoTableOffset; // 1C
    u8 unk20[0x4];
    u32 mGroupInfoTableOffset; // 24
    u8 unk28[0x4];
    u32 mPlayerInfoTableOffset; // 2C
    u8 unk30[0x4];
    u32 mFileInfoTableOffset; // 34
    u8 unk38[0x4];
    u32 mSoundArchivePlayerInfoOffset; // 3C
};
