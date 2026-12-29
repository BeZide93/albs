#include "Library/SndSequenceTrackParam.hpp"

#include "Raw.hpp"
#include "Sound/SequenceSoundPlayer.hpp"
#include "Sound/SequenceTrack.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackParam(u32 trackFlags, s32 setterFunction, s32 setterThisAdjustment, f32 value)
{
    u32 flags = trackFlags;
    s32 i = 0;
    while ((s32)flags != 0) {
        if ((s32)(flags & 1) != 0 && i <= 0xF) {
            nw::snd::internal::driver::SequenceTrack* track = mTracks[i];
            if (track) {
                s32 object = (s32)((u8*)track + (setterThisAdjustment >> 1));
                ((void (*)(s32, f32))((setterThisAdjustment & 1) != 0 ? field<s32>(field<s32>(object, 0x0), setterFunction) : setterFunction))(object, value);
            }
        }
        i++;
        flags >>= 1;
        if (i >= 16) break;
    }
}

void nw::snd::internal::MoveValue::setTarget(s32 frames, f32 target)
{
    s32 counter = mCounter;
    s32 oldFrames = mFrames;
    f32 value = mTarget;
    if (counter < oldFrames) {
        f32 origin = mOrigin;
        value = (value - origin) * (f32)counter / (f32)oldFrames + origin;
    }
    mOrigin = value;
    mTarget = target;
    mFrames = frames;
    mCounter = 0;
}

nw::snd::internal::MoveValue::MoveValue()
{
    mOrigin = 0.0f;
    mTarget = 0.0f;
    mFrames = 0;
    mCounter = 0;
}
