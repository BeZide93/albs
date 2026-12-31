#include "Raw.hpp"
#include "Sound/SoundArchiveFileBlocks.hpp"
#include "Sound/SoundArchiveInfoTables.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

nw::snd::internal::PlayerInfoRecord* nw::snd::internal::SoundArchiveInfoBlock::getPlayerInfo(u32 playerId)
{
    if (4 == (s32)(playerId >> 0x18)) {
        s32 table = (s32)((u8*)this + mPlayerInfoTableOffset);
        if ((u32)field<s32>(table, 0x0) > (playerId & 0xFFFFFF)) return (nw::snd::internal::PlayerInfoRecord*)(table + field<s32>(table, (playerId & 0xFFFFFF) * 8 + 0x8));
    }
    return NULL;
}

// The number of the name in the string block; every kind of item has it as option 0.
s32 nw::snd::internal::SoundArchiveInfoBlock::getItemStringId(u32 itemId)
{
    u32 option;
    s32 groupTable;
    s32 groupOffset;
    s32 playerTable;
    s32 playerOffset;
    s32 soundTable;
    s32 soundOffset;
    s32 bankTable;
    s32 bankOffset;
    s32 waveArchiveTable;
    s32 waveArchiveOffset;
    s32 soundGroupTable;
    s32 soundGroupOffset;
    s32 stringId = -1;
    switch (itemId >> 0x18) {
    case 1:
        if (1 != (s32)(itemId >> 0x18)) return stringId;
        soundTable = (s32)((u8*)this + mSoundInfoTableOffset);
        if ((u32)field<s32>(soundTable, 0x0) <= (itemId & 0xFFFFFF)) return stringId;
        soundOffset = field<s32>(soundTable, (itemId & 0xFFFFFF) * 8 + 0x8);
        if (soundTable + soundOffset == 0) return stringId;
        if (((nw::snd::internal::BitFlag*)(soundTable + soundOffset + 0x14))->getValue(&option, 0)) goto L8B;
        break;
    case 2:
        if (2 != (s32)(itemId >> 0x18)) return stringId;
        soundGroupTable = (s32)((u8*)this + mSoundGroupInfoTableOffset);
        if ((u32)field<s32>(soundGroupTable, 0x0) <= (itemId & 0xFFFFFF)) return stringId;
        soundGroupOffset = field<s32>(soundGroupTable, (itemId & 0xFFFFFF) * 8 + 0x8);
        if (soundGroupTable + soundGroupOffset == 0) return stringId;
        if (((nw::snd::internal::BitFlag*)(soundGroupTable + soundGroupOffset + 0x18))->getValue(&option, 0)) goto L8B;
        break;
    case 3:
        if (3 != (s32)(itemId >> 0x18)) return stringId;
        bankTable = (s32)((u8*)this + mBankInfoTableOffset);
        if ((u32)field<s32>(bankTable, 0x0) <= (itemId & 0xFFFFFF)) return stringId;
        bankOffset = field<s32>(bankTable, (itemId & 0xFFFFFF) * 8 + 0x8);
        if (bankTable + bankOffset == 0) return stringId;
        if (((nw::snd::internal::BitFlag*)(bankTable + bankOffset + 0xC))->getValue(&option, 0)) goto L8B;
        break;
    case 4:
        if (4 != (s32)(itemId >> 0x18)) return stringId;
        playerTable = (s32)((u8*)this + mPlayerInfoTableOffset);
        if ((u32)field<s32>(playerTable, 0x0) <= (itemId & 0xFFFFFF)) return stringId;
        playerOffset = field<s32>(playerTable, (itemId & 0xFFFFFF) * 8 + 0x8);
        if (playerTable + playerOffset == 0) return stringId;
        if (((nw::snd::internal::BitFlag*)(playerTable + playerOffset + 4))->getValue(&option, 0)) goto L8B;
        break;
    case 5:
        if (5 != (s32)(itemId >> 0x18)) return stringId;
        waveArchiveTable = (s32)((u8*)this + mWaveArchiveInfoTableOffset);
        if ((u32)field<s32>(waveArchiveTable, 0x0) <= (itemId & 0xFFFFFF)) return stringId;
        waveArchiveOffset = field<s32>(waveArchiveTable, (itemId & 0xFFFFFF) * 8 + 0x8);
        if (waveArchiveTable + waveArchiveOffset == 0) return stringId;
        if (((nw::snd::internal::BitFlag*)(waveArchiveTable + waveArchiveOffset + 8))->getValue(&option, 0)) goto L8B;
        break;
    case 6:
        if (6 != (s32)(itemId >> 0x18)) return stringId;
        groupTable = (s32)((u8*)this + mGroupInfoTableOffset);
        if ((u32)field<s32>(groupTable, 0x0) <= (itemId & 0xFFFFFF)) return stringId;
        groupOffset = field<s32>(groupTable, (itemId & 0xFFFFFF) * 8 + 0x8);
        if (groupTable + groupOffset == 0) return stringId;
        if (((nw::snd::internal::BitFlag*)(groupTable + groupOffset + 4))->getValue(&option, 0)) goto L8B;
        break;
    case 0: default:
        return stringId;
    }
    stringId = -1;
    return stringId;
L8B:;
    stringId = option;
    return stringId;
}
