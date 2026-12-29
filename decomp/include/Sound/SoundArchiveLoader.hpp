#pragma once

#include "Raw.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { class SoundMemoryAllocatable; } }
namespace nw { namespace snd { namespace internal { class SoundArchiveLoader; } } }
namespace nw { namespace ut { class BinaryFileHeader; } }

// Loads files of the sound archive. Load flags: 1 sequence, 2 wave sound, 4 bank, 8 waves.
// 0x20c bytes, as far as is known
class nw::snd::internal::SoundArchiveLoader
{
public:
    SoundArchiveLoader(); // 0010DECC
    virtual ~SoundArchiveLoader(); // 00412728 v00
    void* getFileAddressFromItem(u32 itemId); // 0056C424
    void setSoundArchive(nw::snd::SoundArchive* soundArchive); // 0041134C
    bool loadData(u32 itemId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlags, s32 loadBlockSize); // 004121F8
    bool loadSequenceSound(u32 soundId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlags, s32 loadBlockSize); // 00411354
    bool loadWaveSound(u32 soundId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlags, s32 loadBlockSize, u32 waveSoundSetId); // 00410FB8
    bool loadSoundGroup(u32 soundGroupId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlags, s32 loadBlockSize); // 0041114C
    bool loadBank(u32 bankId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlags, s32 loadBlockSize); // 00411FEC
    bool postProcessGroupFile(nw::ut::BinaryFileHeader* groupFile, nw::snd::SoundMemoryAllocatable* allocator, s32 loadBlockSize); // 004117F4
    nw::ut::BinaryFileHeader* loadFile(u32 fileId, nw::snd::SoundMemoryAllocatable* allocator, s32 loadBlockSize, bool needsDeviceMemory); // 00412404
    s32 readFile(u32 fileId, void* buffer, s32 size, s32 offset, s32 loadBlockSize); // 0041252C
    bool loadIndividualWave(u32 waveArchiveId, u32 waveIndex, nw::snd::SoundMemoryAllocatable* allocator, s32 loadBlockSize); // 00411438
    bool loadWaveArchive(u32 waveArchiveId, u32 waveIndex, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlags, s32 loadBlockSize); // 004115AC
    void* loadWaveArchiveTable(u32 waveArchiveId, nw::snd::SoundMemoryAllocatable* allocator, s32 loadBlockSize); // 0041166C
    bool loadWaveArchivesOfBank(void* bankFile, nw::snd::SoundMemoryAllocatable* allocator); // 00411D0C
    bool loadWaveArchiveOfWaveSound(void* waveSoundFile, s32 waveSoundIndex, nw::snd::SoundMemoryAllocatable* allocator); // 00411E2C
    void setWaveArchiveTableInEmbeddedGroup(u32 waveArchiveId, nw::snd::SoundMemoryAllocatable* allocator); // 00411EB4
    bool isAvailable(); // 0056BD08
    bool isDataLoaded(const char* name, u32 loadFlags); // 0056BD28
    bool isDataLoaded(u32 itemId, u32 loadFlags); // 0056BD50
    bool isBankDataLoaded(u32 bankId, u32 loadFlags); // 0056BE60
    bool isWaveSoundDataLoaded(u32 soundId, u32 loadFlags); // 0056BF30
    bool isSoundGroupDataLoaded(u32 groupId, u32 loadFlags); // 0056C018
    bool isWaveArchiveDataLoaded(u32 waveArchiveId, s32 waveIndex); // 0056C1B4
    bool isSequenceSoundDataLoaded(u32 soundId, u32 loadFlags); // 0056C2B8
    void* getFileAddressInArchive(u32 fileId); // 0056C508

    nw::snd::SoundArchive* mSoundArchive; // 4
    u8 mStreamArea[512]; // 8
    u16 mLoadingCount; // 208
    bool mIsCanceling; // 20A
    u8 unk20B[0x1];
};
