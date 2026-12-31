bool nw::snd::internal::SoundArchiveFileReader::readStreamSoundInfo2(u32 soundId, nw::snd::StreamSoundInfo2* info)
{
    // Where newer archives have the loop
    struct Extension {
        u32 mFlags;
        u32 mLoopStartFrame;
        u32 mLoopEndFrame;
    };

    nw::snd::internal::SoundInfoRecord* soundInfo = mInfoBlock->getSoundInfo(soundId);
    if (!soundInfo) return false;
    if (soundInfo->getSoundType() != 2) return false;

    if (mVersion < 0x02030100) {
        nw::snd::internal::OldStreamSoundInfoRecord* streamInfo = soundInfo->getOldStreamSoundInfo();
        info->mIsLoop = streamInfo->isLoop();
        info->mLoopStartFrame = streamInfo->getLoopStartFrame();
        info->mLoopEndFrame = streamInfo->getLoopEndFrame();
    } else {
        const Extension* extension = (const Extension*)soundInfo->getStreamSoundInfo()->getExtension();
        if (!extension) return false;
        info->mIsLoop = (extension->mFlags >> 8 & 0xFF) == 1;
        info->mLoopStartFrame = extension->mLoopStartFrame;
        info->mLoopEndFrame = extension->mLoopEndFrame;
    }
    return true;
}
