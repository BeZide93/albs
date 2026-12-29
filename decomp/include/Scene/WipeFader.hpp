#pragma once

#include "Scene/FaderBase.hpp"

class FaderDrawInfo;
class Wipe;
namespace sead { class TaskConstructArg; }

// Fade to black with the round wipe of the menus' layouts, which closes around the player.
// 0x1f0 bytes
class WipeFader : public FaderBase
{
public:
    WipeFader(sead::TaskConstructArg* arg); // 003BCA74
    ~WipeFader(); // 003BCB04
    virtual void startFade(); // 003BC9A4 v68
    virtual void drawFade(FaderDrawInfo* info); // 003BC9B4 v6C

    Wipe* mWipe; // 1EC
};
