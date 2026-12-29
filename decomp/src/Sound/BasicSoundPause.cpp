#include "Sound/BasicSound.hpp"
#include "Sound/EnvGenerator.hpp"
#include "Sound/EnvStatus.hpp"
#include "Types.hpp"

bool nw::snd::internal::BasicSound::isPause()
{
    u8 pauseState = mPauseState;
    return pauseState == 1 || pauseState == 2 ? 1 : 0;
}

f32 nw::snd::internal::BasicSound::getMoveVolume()
{
    return mExtMoveVolume.getValue();
}

// In decibels.
f32 nw::snd::internal::EnvGenerator::getValue()
{
    f32 value;
    if (mStatus == cEnvStatus_Attack) {
        value = 0.0f;
        if (mAttack == value) return value;
    }
    value = mValue * 0.1f;
    return value;
}
