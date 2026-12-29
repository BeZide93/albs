#include "Sound/SoundArchiveLoader.hpp"
#include "Types.hpp"

nw::snd::internal::SoundArchiveLoader::SoundArchiveLoader()
{
    mSoundArchive = NULL;
    mLoadingCount = 0;
    mIsCanceling = false;
}

nw::snd::internal::SoundArchiveLoader::~SoundArchiveLoader()
{
    mSoundArchive = NULL;
}
