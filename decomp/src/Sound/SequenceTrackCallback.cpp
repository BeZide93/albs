#include "Sound/SequenceTrackCallback.hpp"

#include "Sound/Channel.hpp"
#include "Sound/SequenceSoundPlayer.hpp"
#include "Sound/SequenceTrack.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::SequenceTrack::channelCallback(nw::snd::internal::driver::Channel* dropChannel, s32 status, nw::snd::internal::driver::SequenceTrack* track)
{
    s32 v = 0;
    if (status != v) v = 2;
    if (status == v) nw::snd::internal::driver::Channel::detachCallback(dropChannel);
    nw::snd::internal::driver::SequenceSoundPlayer* player = track->mPlayer;
    if (player) player->channelCallback(dropChannel);
    nw::snd::internal::driver::Channel* channel = track->mChannelList;
    if (channel != dropChannel) {
        if (channel->mNext) {
            for (;;) {
                nw::snd::internal::driver::Channel* next = channel->mNext;
                if (next == dropChannel) break;
                channel = next;
                if (!next->mNext) return;
            }
            channel->mNext = dropChannel->mNext;
        }
    } else {
        channel = dropChannel->mNext;
        track->mChannelList = channel;
    }
}
