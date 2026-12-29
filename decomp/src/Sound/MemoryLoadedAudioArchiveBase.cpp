#include "Sound/MemoryLoadedAudioArchiveBase.hpp"

#include "Heap/DeleteArray.hpp"
#include "Types.hpp"

sead::MemoryLoadedAudioArchiveBase::~MemoryLoadedAudioArchiveBase()
{
    if (isAvailable()) close();
    if (mInfoBlock != NULL) {
        deleteArray(mInfoBlock);
        mInfoBlock = NULL;
    }
    if (mStringBlock != NULL) {
        deleteArray(mStringBlock);
        mStringBlock = NULL;
    }
}
