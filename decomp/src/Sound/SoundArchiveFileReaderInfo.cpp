#include "Sound/SoundArchiveFileReaderInfo.hpp"

#include "Raw.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundArchiveFileBlocks.hpp"
#include "Sound/SoundArchiveInfoTables.hpp"
#include "Sound/SoundArchiveSoundInfo.hpp"
#include "Sound/SoundInfoRecord.hpp"
#include "Sound/SoundMemoryAllocatable.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

bool nw::snd::internal::SoundArchiveFileReader::readSoundInfo(u32 soundId, nw::snd::SoundInfo* info)
{
    s32 soundInfo = (s32)mInfoBlock->getSoundInfo(soundId);
    nw::snd::internal::SoundInfoRecord* soundInfoRecord = (nw::snd::internal::SoundInfoRecord*)soundInfo;
    if (soundInfoRecord) {
        info->mFileId = soundInfoRecord->mFileId;
        info->mPlayerId = soundInfoRecord->mPlayerId;
        info->mVolume = soundInfoRecord->mVolume;
        info->mPanMode = soundInfoRecord->getPanMode();
        info->mPanCurve = soundInfoRecord->getPanCurve();
        info->mPlayerPriority = soundInfoRecord->getPlayerPriority();
        info->mActorPlayerId = soundInfoRecord->getActorPlayerId();
        info->mIsFrontBypass = soundInfoRecord->isFrontBypass();
        soundInfo = 1;
    }
    return soundInfo;
}

u32 nw::snd::SoundArchive::getPlayerCount()
{
    return mFileReader->getPlayerCount();
}

u32 nw::snd::internal::SoundArchiveFileReader::getPlayerCount()
{
    nw::snd::internal::InfoTable* playerInfoTable = mInfoBlock->getPlayerInfoTable();
    return playerInfoTable->mCount;
}

bool nw::snd::internal::SoundArchiveFileReader::readPlayerInfo(u32 playerId, nw::snd::PlayerInfo* info)
{
    s32 playerInfo = (s32)mInfoBlock->getPlayerInfo(playerId);
    if (playerInfo != 0) {
        info->mPlayableSoundCount = field<s32>(playerInfo, 0x0);
        info->mHeapSize = ((nw::snd::internal::PlayerInfoRecord*)playerInfo)->getHeapSize();
        playerInfo = 1;
    }
    return playerInfo;
}

bool nw::snd::internal::SoundArchiveFileReader::readSound3DInfo(u32 soundId, nw::snd::Sound3DInfo* info)
{
    s32 sound3DInfo = (s32)mInfoBlock->getSoundInfo(soundId);
    if (sound3DInfo != 0) {
        sound3DInfo = (s32)((nw::snd::internal::SoundInfoRecord*)sound3DInfo)->getSound3DInfo();
        if (sound3DInfo != 0) {
            info->mFlags = field<s32>(sound3DInfo, 0x0);
            info->mDecayRatio = field<f32>(sound3DInfo, 0x4);
            info->mDecayCurve = field<u8>(sound3DInfo, 0x8);
            info->mDopplerFactor = field<u8>(sound3DInfo, 0x9);
            sound3DInfo = 1;
        }
    }
    return sound3DInfo;
}

u32 nw::snd::internal::SoundArchiveFileReader::getSoundUserParam(u32 soundId)
{
    nw::snd::internal::SoundInfoRecord* soundInfo = mInfoBlock->getSoundInfo(soundId);
    if (!soundInfo) return (s32)soundInfo;
    return soundInfo->getUserParam();
}
