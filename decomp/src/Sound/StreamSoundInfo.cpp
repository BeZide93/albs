#include "Sound/StreamSoundInfo.hpp"

#include "Sound/StreamSound.hpp"
#include "Types.hpp"

bool nw::snd::internal::StreamSound::readStreamDataInfo(nw::snd::StreamDataInfo* out)
{
    if (!mPlayerAvailableFlag) return false;
    return mPlayer.readStreamDataInfo(out);
}

s32 nw::snd::internal::StreamSound::getPlaySamplePosition()
{
    if (!mPlayerAvailableFlag) return 0;
    return mPlayer.getPlaySamplePosition();
}
