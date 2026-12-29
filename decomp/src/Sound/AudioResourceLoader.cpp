#include "Sound/AudioPlayerSetupArg.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/Heap.hpp"
#include "Library/AudioDataHeap.hpp"
#include "Raw.hpp"
#include "Sound/AudioArchive.hpp"
#include "Sound/AudioArchiveKind.hpp"
#include "Sound/AudioPlayer.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/AudioResourceLoader.hpp"
#include "Sound/AudioStopperCtr.hpp"
#include "Sound/DriverCommandId.hpp"
#include "Sound/ErrorTolerantSoundArchive.hpp"
#include "Sound/FileAddressTable.hpp"
#include "Sound/MemoryLoadedAudioArchive.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/RomAudioArchive.hpp"
#include "Sound/RomSoundArchive.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundArchivePlayer.hpp"
#include "Sound/SoundDataManager.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Sound/SoundPlayer.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_006F7024[];
extern u8 data_006F7044[];
extern u8 data_006F7100[];
extern u8 data_006F7120[];
extern u8 data_006F7200[];
extern u8 data_006F7220[];
extern u8 data_006F7240[];

sead::AudioResourceLoader::AudioResourceLoader()
{
    mArchiveKind = (AudioArchiveKind)0;
    mHeap = NULL;
    mDataHeapSize = 0;
    mExtraStreamBufferSize = 0;
    mStreamBufferScale = 1.0f;
    mStreamCacheSizePerSound = 0;
    mUserParamSizePerSound = 0;
    mArchiveData = NULL;
    mPath.mStringTop = (const char*)data_006C57E0;
    mSystem = NULL;
}

bool nw::snd::SoundDataManager::initialize(nw::snd::SoundArchive* soundArchive, void* buffer, u32 size)
{
    s32 v;
    u32 fileCount = soundArchive->getFileCount();
    if ((s32)(((s32)((u8*)buffer + fileCount * 4 + 0x7) & ~3) - (s32)((u8*)buffer + size)) > 0) {
        v = 0;
    } else {
        mFileTable = (nw::snd::internal::FileAddressTable*)buffer;
        u32 fileCount3 = soundArchive->getFileCount();
        mFileTable->mCount = fileCount3;
        nw::snd::internal::FileAddressTable* fileTable = mFileTable;
        if ((s32)fileCount3 != 0) {
            s32 v2 = fileCount3 & 1;
            s32 v3 = v2;
            if (v3 == 1) fileTable->mAddresses[0] = NULL;
            nw::snd::internal::FileAddressTable* fileTable2 = mFileTable;
            s32 v4 = v3 == 1 ? 1 : 0;
            if (fileTable2->mCount > (u32)v2) {
                do {
                    v2 += 2;
                    mFileTable->mAddresses[v4] = NULL;
                    s32 v5 = (v4 + 1) * 4 + 4;
                    v4 += 2;
                    field<s32>(mFileTable, v5) = 0;
                } while (mFileTable->mCount > (u32)v2);
            }
        }
        mSoundArchiveLoader.mSoundArchive = soundArchive;
        nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
        nw::snd::internal::Command* command = instance->allocCommand(5);
        command->mEndIndex = instance->mWriteIndex;
        command->mId = cDriverCommandId_RegisterDisposeCallback;
        field<s32>(command, 0x10) = (s32)this;
        instance->pushCommand(command);
        v = 1;
    }
    return v;
}

void sead::AudioPlayer::setUp(sead::AudioPlayerSetupArg* arg)
{
    nw::snd::SoundArchive* archive = mDataMgr->getArchive();
    u32 requiredStreamBufferSize = ((nw::snd::SoundArchivePlayer&)*this).getRequiredStreamBufferSize(archive);
    u32 v = requiredStreamBufferSize;
    mRequiredStreamBufferSize = requiredStreamBufferSize;
    if ((s32)v != 0) v = toUInt((f32)(u32)requiredStreamBufferSize * arg->mStreamBufferScale);
    setUp(archive, v, arg->mStreamCacheSizePerSound, arg->mUserParamSizePerSound, arg->mHeap);
}

void sead::AudioPlayer::setUp(s32 extraStreamBufferSize, s32 streamCacheSizePerSound, s32 userParamSizePerSound, sead::Heap* heap)
{
    nw::snd::SoundArchive* archive = mDataMgr->getArchive();
    u32 requiredStreamBufferSize = ((nw::snd::SoundArchivePlayer&)*this).getRequiredStreamBufferSize(archive);
    mRequiredStreamBufferSize = requiredStreamBufferSize;
    u32 v = requiredStreamBufferSize;
    if ((s32)v != 0) v = requiredStreamBufferSize + extraStreamBufferSize;
    setUp(archive, v, streamCacheSizePerSound, userParamSizePerSound, heap);
}

void sead::AudioPlayer::createDataHeap(s32 size, sead::Heap* heap)
{
    sead::AudioDataHeap* p = new (heap, 32) sead::AudioDataHeap(size, heap);
    mDataHeap = p;
    mDataMgr->setDataHeap(p);
}

void sead::AudioDataMgr::openMemoryLoadedArchive(const sead::SafeString& path, sead::Heap* heap, u8 a3)
{
    s32 v2;
    void* p = operator new(0x1AC, heap, 32);
    if (!p) {
        v2 = 0;
    } else {
        field<s32>(p, 0x0) = (s32)data_006F7200;
        field<u8>(p, 0x4) = 2;
        new ((u8*)p + 0x8) nw::snd::ErrorTolerantSoundArchive();
        field<s32>(p, 0x1A0) = 0;
        field<s32>(p, 0x19C) = (s32)heap;
        field<s32>(p, 0x1A4) = 0;
        field<u8>(p, 0x1A8) = 0;
        v2 = (s32)p;
        field<s32>(v2, 0x0) = (s32)data_006F7024;
        field<s32>(v2, 0x8) = (s32)data_006F7044;
    }
    mArchive = (sead::AudioArchive*)v2;
    if (!sead::IsDerivedFrom<sead::MemoryLoadedAudioArchive>((sead::AudioArchive*)v2)) v2 = 0;
    field<u8>(v2, 0x1A8) = a3;
    sead::AudioArchive* archive = mArchive;
    if (archive->open(path.cstr())) {
        u32 requiredMemSize = getRequiredMemSize(getArchive());
        mBuffer = operator new[](requiredMemSize, heap, 32);
        nw::snd::SoundArchive* archive7 = getArchive();
        initialize(archive7, mBuffer, requiredMemSize);
        mIsInitialized = true;
    }
}

void sead::AudioDataMgr::openRomArchive(const sead::SafeString& path, sead::Heap* heap, u8 a3)
{
    s32 v2;
    void* p = operator new(0x1AC, heap, 32);
    if (!p) {
        v2 = 0;
    } else {
        field<s32>(p, 0x0) = (s32)data_006F7200;
        field<u8>(p, 0x4) = 0;
        new ((u8*)p + 0x8) nw::snd::RomSoundArchive();
        field<s32>(p, 0x1A0) = 0;
        field<s32>(p, 0x19C) = (s32)heap;
        field<s32>(p, 0x1A4) = 0;
        v2 = (s32)p;
        field<u8>(p, 0x1A8) = 0;
        field<s32>(v2, 0x8) = (s32)data_006F7120;
        field<s32>(v2, 0x0) = (s32)data_006F7100;
    }
    mArchive = (sead::AudioArchive*)v2;
    if (!sead::IsDerivedFrom<sead::RomAudioArchive>((sead::AudioArchive*)v2)) v2 = 0;
    field<u8>(v2, 0x1A8) = a3;
    sead::AudioArchive* archive = mArchive;
    const char* p3 = path.cstr();
    archive->open(p3);
    u32 requiredMemSize = getRequiredMemSize(getArchive());
    mBuffer = operator new[](requiredMemSize, heap, 32);
    nw::snd::SoundArchive* archive7 = getArchive();
    initialize(archive7, mBuffer, requiredMemSize);
    mIsInitialized = true;
}

void sead::AudioDataMgr::openMemoryArchive(void* data, sead::Heap* heap)
{
    void* p = operator new(0x16C, heap, 32);
    if (p) {
        field<s32>(p, 0x0) = (s32)data_006F7200;
        field<u8>(p, 0x4) = 1;
        new ((u8*)p + 0x8) nw::snd::MemorySoundArchive();
        field<s32>(p, 0x8) = (s32)data_006F7240;
        field<s32>(p, 0x0) = (s32)data_006F7220;
    }
    mArchive = (sead::AudioArchive*)p;
    vcall<void>(p, 0x10, (s32)data);
    u32 requiredMemSize = getRequiredMemSize(getArchive());
    mBuffer = operator new[](requiredMemSize, heap, 32);
    nw::snd::SoundArchive* archive6 = getArchive();
    initialize(archive6, mBuffer, requiredMemSize);
    mIsInitialized = true;
}

void sead::AudioResourceLoader::load(sead::AudioSystem* system)
{
    mSystem = system;
    openArchive(mHeap);
}

void sead::AudioResourceLoader::openArchive(sead::Heap* heap)
{
    sead::Heap* heap2 = heap;
    sead::AudioPlayer* player = mSystem->mPlayer;
    sead::AudioPlayer* audioPlayer = sead::DynamicCast<sead::AudioPlayer>(player);
    if (!heap2) heap2 = sead::Heap::getCurrent();
    AudioArchiveKind archiveKind = mArchiveKind;
    if (archiveKind == cAudioArchiveKind_Rom) {
        audioPlayer->mDataMgr->openRomArchive(mPath, heap2, 1);
        return;
    }
    if (archiveKind == cAudioArchiveKind_Memory) {
        audioPlayer->mDataMgr->openMemoryArchive(mArchiveData, heap2);
        return;
    }
    if (archiveKind != cAudioArchiveKind_LoadedIntoMemory) return;
    audioPlayer->mDataMgr->openMemoryLoadedArchive(mPath, heap2, 1);
}

void sead::AudioResourceLoader::setUpPlayer()
{
    setUpPlayer(mHeap);
}

void sead::AudioResourceLoader::setUpPlayer(sead::Heap* heap)
{
    sead::AudioPlayerSetupArg audioPlayerSetupArg;
    sead::Heap* heap2 = heap;
    sead::AudioPlayer* player = mSystem->mPlayer;
    sead::AudioPlayer* audioPlayer = sead::DynamicCast<sead::AudioPlayer>(player);
    if (!heap2) heap2 = sead::Heap::getCurrent();
    s32 extraStreamBufferSize = mExtraStreamBufferSize;
    if (extraStreamBufferSize == 0) {
        audioPlayerSetupArg.mStreamCacheSizePerSound = 0;
        audioPlayerSetupArg.mUserParamSizePerSound = 0;
        audioPlayerSetupArg.mHeap = NULL;
        audioPlayerSetupArg.mStreamBufferScale = mStreamBufferScale;
        audioPlayerSetupArg.mStreamCacheSizePerSound = mStreamCacheSizePerSound;
        audioPlayerSetupArg.mUserParamSizePerSound = mUserParamSizePerSound;
        audioPlayerSetupArg.mHeap = heap2;
        audioPlayer->setUp(&audioPlayerSetupArg);
    } else {
        audioPlayer->setUp(extraStreamBufferSize, mStreamCacheSizePerSound, mUserParamSizePerSound, heap2);
    }
    audioPlayer->createDataHeap(mDataHeapSize, heap2);
}

void sead::AudioResourceLoader::vf18()
{

}

// 0xA000 bytes for each stream channel.
u32 nw::snd::SoundArchivePlayer::getRequiredStreamBufferSize(nw::snd::SoundArchive* archive)
{
    nw::snd::SoundArchivePlayerInfo soundArchivePlayerInfo;
    s32 streamChannelCount = 0;
    if (archive->readSoundArchivePlayerInfo(&soundArchivePlayerInfo)) streamChannelCount = soundArchivePlayerInfo.mStreamChannelCount;
    return streamChannelCount * 0xA000;
}
