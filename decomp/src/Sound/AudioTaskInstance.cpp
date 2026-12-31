#include "Sound/AudioTaskInstance.hpp"

#include "Sound/AudioTask.hpp"

void sead::AudioTask::setInstance()
{
    if (!sAudioTask) {
        sAudioTask = this;
        mIsInstance = true;
    }
}
