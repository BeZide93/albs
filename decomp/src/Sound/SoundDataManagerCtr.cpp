#include "Heap/DeleteArray.hpp"
#include "Raw.hpp"
#include "Sound/AudioArchive.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/DriverCommandId.hpp"
#include "Sound/SoundDataManager.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

extern u8 data_006F6CB4[];

sead::AudioDataMgr::AudioDataMgr()
{
    mArchive = NULL;
    field<s32>(this, 0xC) = (s32)data_006F6CB4;
    mBuffer = NULL;
    mDataHeap = NULL;
    mIsInitialized = false;
}

void nw::snd::SoundDataManager::finalize()
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    nw::snd::internal::Command* command = instance->allocCommand(5);
    command->mEndIndex = instance->mWriteIndex;
    command->mId = cDriverCommandId_UnregisterDisposeCallback;
    field<s32>(command, 0x10) = (s32)this;
    instance->pushCommand(command);
    instance->waitCommandReply(instance->flushCommand(true));
    mFileManager = NULL;
    mFileTable = NULL;
}

sead::AudioDataMgr::~AudioDataMgr()
{
    field<s32>(this, 0xC) = (s32)data_006F6CB4;
    if (mIsInitialized) {
        finalize();
        mIsInitialized = false;
    }
    sead::AudioArchive* archive = mArchive;
    if (archive) {
        vcall<void>(archive, 0xC);
        mArchive = NULL;
    }
    void* buffer = mBuffer;
    if (buffer) {
        deleteArray(buffer);
        mBuffer = NULL;
    }
}
