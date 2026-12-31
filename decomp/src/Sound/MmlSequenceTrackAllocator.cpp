#include "Raw.hpp"
#include "Sound/MmlSequenceTrack.hpp"
#include "Sound/MmlSequenceTrackAllocator.hpp"
#include "Sound/SequenceSoundPlayer.hpp"
#include "Sound/SequenceTrack.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

nw::snd::internal::driver::SequenceTrack* nw::snd::internal::driver::MmlSequenceTrackAllocator::allocTrack(nw::snd::internal::driver::SequenceSoundPlayer* player)
{
    void* track = mTrackPool.allocImpl();
    if (track) {
        new (track) nw::snd::internal::driver::MmlSequenceTrack();
        if (track) {
            field<s32>(track, 0x12C) = (s32)player;
            field<s32>(track, 0x134) = (s32)mParser;
        }
    }
    return (nw::snd::internal::driver::SequenceTrack*)track;
}

void nw::snd::internal::driver::MmlSequenceTrackAllocator::freeTrack(nw::snd::internal::driver::SequenceTrack* track)
{
    track->mPlayer = NULL;
    if (!track) return;
    vcall<void>(track, 0x0);
    mTrackPool.freeImpl(track);
}

s32 nw::snd::internal::driver::MmlSequenceTrackAllocator::getAllocatableTrackCount()
{
    return mTrackPool.countImpl();
}
