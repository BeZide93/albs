#include "Library/RomFsDirectory.hpp"

#include "Library/RomFsArchive.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nn::fs::RomFsDirectory::destroy()
{
    close();
    nn::fs::RomFsArchive* archive = mArchive;
    archive->mDirectoryHeap.mLock.enter();
    field<s32>(this, 0x0) = archive->mDirectoryHeap.mFreeUnits;
    archive->mDirectoryHeap.mFreeUnits = (s32)this;
    archive->mDirectoryHeap.mUsedNum--;
    archive->mDirectoryHeap.mLock.leave();
}

void nn::fs::RomFsDirectory::close()
{

}
