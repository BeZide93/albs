#include "Sound/PlayerHeapDataManager.hpp"

#include "Library/Sound/PlayerHeapFileAddress.hpp"
#include "Raw.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundArchiveLoader.hpp"
#include "Types.hpp"

extern u8 data_006F06F4[];

void nw::snd::internal::SoundArchiveLoader::setSoundArchive(nw::snd::SoundArchive* soundArchive)
{
    mSoundArchive = soundArchive;
}

void nw::snd::internal::PlayerHeapDataManager::invalidateData(void* start, void* end)
{
    s32 i = 0;
    s32 j = 9;
    s32 v = i;
    do {
        nw::snd::internal::PlayerHeapFileAddress* playerHeapFileAddress = &mFileAddresses[i];
        j--;
        playerHeapFileAddress->mFileId = -1;
        playerHeapFileAddress->mAddress = (void*)v;
        i++;
    } while (j != 0);
}

void nw::snd::internal::PlayerHeapDataManager::finalize()
{
    if (mIsFinalized) return;
    mIsInitialized = false;
    mIsFinalized = true;
    mSoundArchiveLoader.setSoundArchive(NULL);
}

nw::snd::internal::PlayerHeapDataManager::PlayerHeapDataManager()
{
    unk4 = 0;
    unk8 = 0;
    field<s32>(this, 0xC) = (s32)data_006F06F4;
    mIsInitialized = false;
    mIsFinalized = true;
}

nw::snd::internal::PlayerHeapDataManager::~PlayerHeapDataManager()
{
    field<s32>(this, 0xC) = (s32)data_006F06F4;
    if (!mIsFinalized) {
        mIsInitialized = false;
        mIsFinalized = true;
        mSoundArchiveLoader.mSoundArchive = NULL;
    }
}

void* nw::snd::internal::PlayerHeapDataManager::getFileAddressFromTable(u32 fileId)
{
    void* address;
    if ((s32)mFileAddresses[0].mFileId != (s32)fileId) {
        s32 index = 1;
        for (;;) {
            s32 v2 = (s32)((u8*)this + index * 8);
            if (field<s32>(v2, 0x218) == (s32)fileId) {
                address = mFileAddresses[index].mAddress;
                return address;
            }
            if (field<s32>(v2, 0x220) == (s32)fileId) break;
            index += 2;
            if (index >= 9) return NULL;
        }
        return mFileAddresses[index + 1].mAddress;
    }
    address = mFileAddresses[0].mAddress;
    return address;
}
