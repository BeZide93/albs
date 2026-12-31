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
