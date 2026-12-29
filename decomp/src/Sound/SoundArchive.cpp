#include "Sound/SoundArchive.hpp"
#include "Types.hpp"

nw::snd::SoundArchive::SoundArchive()
{
    mFileReader = NULL;
    mParametersHook = NULL;
    mFileLock.mLock = 0;
    mFileLock.mOwner = 0;
    mFileLock.mLockCount = -1;
    mExternalFileRoot[0] = 0x2F;
    mExternalFileRoot[1] = 0;
}

nw::snd::SoundArchive::~SoundArchive()
{

}
