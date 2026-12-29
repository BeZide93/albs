#pragma once

#include "Scene/FaderBase.hpp"

class FaderDrawInfo;
namespace sead { class TaskConstructArg; }

// Fade to black in which a circle closes around the player.
// 0x1ec bytes
class TaskCircleWipe : public FaderBase
{
public:
    TaskCircleWipe(sead::TaskConstructArg* arg); // 0037AD48
    ~TaskCircleWipe(); // 0037ADA8
    virtual void startFade(); // 0048E118 v68
    virtual void drawFade(FaderDrawInfo* info); // 0037A9E8 v6C

};
