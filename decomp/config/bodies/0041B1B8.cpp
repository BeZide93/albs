nw::snd::internal::driver::StreamSoundPlayer::StreamSoundPlayer() : mChannelCount(0), mTrackCount(0)
{
    mPlayerCallbackLink.mNext = NULL;
    mPlayerCallbackLink.mPrev = NULL;
}
