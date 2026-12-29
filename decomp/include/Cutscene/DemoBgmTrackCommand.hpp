#pragma once

#include "Types.hpp"

class DemoMgr;

// Fades one track of the music at its frame of a cutscene.
// 0x18 bytes, as far as is known
class DemoBgmTrackCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 005608B0 v00

    s32 mFrame; // 4
    s32 mKind; // 8
    s32 mTrack; // C
    f32 mVolume; // 10
    s32 mFadeFrames; // 14
};
