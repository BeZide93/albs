#pragma once

#include "Types.hpp"

class SoundSourceFxSendSetter;

// Gets the value of a Fader whenever it changes.
// 0x10 bytes, as far as is known
class SoundSourceFxSendDelegate
{
public:
    SoundSourceFxSendDelegate() {}
    SoundSourceFxSendDelegate(SoundSourceFxSendSetter* owner, void (SoundSourceFxSendSetter::*function)(f32)) : mOwner(owner) { (void (SoundSourceFxSendSetter::*&)(f32))mFunction = function; }
    virtual void invoke(f32 value); // 0068BAD4 v00

    SoundSourceFxSendSetter* mOwner; // 4
    s32 mFunction[2]; // 8
};
