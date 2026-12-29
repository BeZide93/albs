#include "Resource/GameResourceMgrArchive.hpp"

#include "Resource/ArchiveResource.hpp"
#include "Sound/SndObjState.hpp"
#include "Types.hpp"

void SndObj::setVolume(s32 frames, f32 volume)
{
    s32 v = frames;
    if (mIsStarted || !(mVolume < volume)) {
        if (mUsesOtherHandle) {
            volume = mVolume * volume;
        } else {
            mVolume = volume;
        }
        mAppliedVolume = volume;
        if (mHandle->isAttachedSound()) {
            if (v < 0) v = 0;
            mHandle->setVolume(v, mAppliedVolume);
        }
    }
}

ArchiveResource* GameResourceMgr::exchangeArchive(s32 index, ArchiveResource* archive)
{
    ArchiveResource* archives = mArchives[index];
    mArchives[index] = archive;
    return archives;
}
