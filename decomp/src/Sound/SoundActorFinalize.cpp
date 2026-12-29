#include "Sound/SoundActor.hpp"
#include "Types.hpp"

void nw::snd::SoundActor::finalize()
{
    if (!mIsFinalized) {
        for (s32 i = 0; i < 4; i++) {
            mActorPlayers[i].finalize(this);
        }
        mIsFinalized = true;
        mIsActive = false;
        mSoundArchivePlayer = NULL;
        mPitch = 1.0f;
        mPan = 0.0f;
        mVolume = 1.0f;
    }
}
