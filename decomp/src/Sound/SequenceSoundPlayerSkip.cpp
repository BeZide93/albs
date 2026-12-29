#include "Sound/SequenceSoundPlayer.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::SequenceSoundPlayer::skip(s32 offsetType, s32 offset)
{
    if (mIsActive) {
        if (offsetType == 0) {
            mSkipTickCounter += offset;
            return;
        }
        if (offsetType == 1) mSkipTimeCounter += (f32)offset;
    }
}
