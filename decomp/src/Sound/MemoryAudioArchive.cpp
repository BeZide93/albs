#include "Sound/MemoryAudioArchive.hpp"

#include "Sound/MemorySoundArchive.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundArchiveFileReaderInfo.hpp"
#include "Types.hpp"

void nw::snd::SoundArchive::initialize(nw::snd::internal::SoundArchiveFileReader* fileReader)
{
    mFileReader = fileReader;
    mFileBlockOffset = fileReader->getFileBlockOffset();
    mFileLock.initialize();
}

void nw::snd::MemorySoundArchive::finalize()
{
    mData = NULL;
    mReader.finalize();
    nw::snd::SoundArchive::finalize();
}

bool nw::snd::MemorySoundArchive::initialize(void* data)
{
    mReader.initialize(data);
    nw::snd::SoundArchive::initialize(&mReader);
    s32 infoBlockOffset_ = mReader.getInfoBlockOffset();
    mReader.getInfoBlockSize();
    mReader.setInfoBlock((u8*)data + infoBlockOffset_);
    s32 stringBlockOffset_ = mReader.getStringBlockOffset();
    s32 stringBlockSize = mReader.getStringBlockSize();
    if (stringBlockOffset_ != -1 && stringBlockSize != -1) mReader.setStringBlock((u8*)data + stringBlockOffset_);
    mData = data;
    return true;
}

bool sead::MemoryAudioArchive::open(const char* path)
{
    ((nw::snd::MemorySoundArchive&)*this).initialize((void*)path);
    return true;
}

sead::MemoryAudioArchive::~MemoryAudioArchive()
{
    if (((nw::snd::SoundArchive*)&((nw::snd::MemorySoundArchive&)*this))->isAvailable()) ((nw::snd::MemorySoundArchive&)*this).finalize();
}
