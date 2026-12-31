bool nw::snd::internal::SoundArchiveFileReader::readSequenceSoundInfo(u32 soundId, nw::snd::SequenceSoundInfo* info)
{
    nw::snd::internal::SoundInfoRecord* soundInfo = mInfoBlock->getSoundInfo(soundId);
    if (!soundInfo) return false;
    if (soundInfo->getSoundType() != 1) return false;

    nw::snd::internal::SequenceSoundInfoRecord* sequenceInfo = soundInfo->getSequenceSoundInfo();
    info->mStartOffset = sequenceInfo->getStartOffset();
    info->mAllocTrackFlags = sequenceInfo->mAllocTrackFlags;
    info->mChannelPriority = sequenceInfo->getChannelPriority();
    info->mIsReleasePriorityFix = sequenceInfo->isReleasePriorityFix();
    sequenceInfo->getBankIds(info->mBankIds);
    return true;
}
