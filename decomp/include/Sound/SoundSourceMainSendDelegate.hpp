#pragma once

#include "Types.hpp"

class SoundSourceMainSendSetter;

// Gets the value of a Fader whenever it changes.
// 0x10 bytes, as far as is known
class SoundSourceMainSendDelegate
{
public:
    SoundSourceMainSendDelegate() {}
    SoundSourceMainSendDelegate(SoundSourceMainSendSetter* owner, void (SoundSourceMainSendSetter::*function)(f32)) : mOwner(owner) { (void (SoundSourceMainSendSetter::*&)(f32))mFunction = function; }
    virtual void invoke(f32 value); // 0068BA84 v00

    SoundSourceMainSendSetter* mOwner; // 4
    s32 mFunction[2]; // 8
};
