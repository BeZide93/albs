#include "Raw.hpp"
#include "Sound/Fader.hpp"
#include "Sound/FaderCallback.hpp"
#include "Types.hpp"

Fader::Fader(f32 value)
{
    mStep = 0.0f;
    mFrames = 0;
    mCallback = NULL;
    mValue = value;
    mTarget = value;
}

void Fader::update()
{
    s32 frames = mFrames;
    if (frames != 0) {
        mFrames = frames - 1;
        if (frames == 1) {
            mValue = mTarget;
            mStep = 0.0f;
        } else {
            mValue -= mStep;
        }
        FaderCallback* callback = mCallback;
        if (callback) vcall<void>(callback, 0x0, (s32)callback, mValue);
    }
}
