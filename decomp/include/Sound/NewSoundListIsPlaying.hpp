#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

class SndObj;

// 0x10 bytes, as far as is known
class NewSoundList
{
public:
    NewSoundList(); // 0010B368
    void pushFront(SndObj* sound); // 00429A80
    bool isPlaying(s32 soundId); // 005704A4

    sead::ListImpl mList; // 0
    s32 mOffset; // C
};
