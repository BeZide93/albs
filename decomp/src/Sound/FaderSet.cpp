#include "Sound/FaderSet.hpp"

#include "Raw.hpp"
#include "Sound/Fader.hpp"
#include "Sound/FaderCallback.hpp"
#include "Types.hpp"

void Fader::set(s32 frames, f32 target)
{
    f32 value = mValue;
    if (value == target) {
        mFrames = 0;
    } else {
        mTarget = target;
        mFrames = frames;
        if (frames == 0) {
            FaderCallback* callback = mCallback;
            mValue = target;
            mStep = 0.0f;
            if (callback) vcall<void>(callback, 0x0, (s32)callback);
        } else {
            mStep = (value - target) / (f32)(u32)frames;
        }
    }
}
