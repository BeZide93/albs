#include "Sound/RomAudioArchiveBase.hpp"

#include "Heap/DeleteArray.hpp"
#include "Types.hpp"

sead::RomAudioArchiveBase::~RomAudioArchiveBase()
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
