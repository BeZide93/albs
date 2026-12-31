bool Bgm::isPlayingNameWith(const sead::SafeString& part)
{
    bool result = mHandle.isAttachedSound();
    if (result) {
        nw::snd::internal::BasicSound* sound = mHandle.mSound;
        sead::FixedSafeString<64> nameBuffer(sSoundMgr->getSoundName(sound ? sound->mSoundId : -1));
        result = containsText(nameBuffer, part);
    }
    return result;
}
