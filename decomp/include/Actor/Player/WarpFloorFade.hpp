#pragma once

#include "Scene/ColorFade.hpp"
#include "Types.hpp"

class PlayerStateMgr;
class StageEntrance;

// Moves the player to the other warp tile when the screen is covered.
// 0x40 bytes, as far as is known
class WarpFloorFade : public ColorFade
{
public:
    WarpFloorFade(s32 nullOption) : ColorFade(nullOption) {}
    ~WarpFloorFade(); // 00367468
    virtual void onCovered(); // 0038F194 v0C

    PlayerStateMgr* mStateMgr; // 38
    StageEntrance* mDestination; // 3C
};
