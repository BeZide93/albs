#pragma once

#include "Gfx/GraphicsContext.hpp"
#include "Scene/FaderBase.hpp"
#include "Types.hpp"

class FaderDrawInfo;
namespace sead { class TaskConstructArg; }

// The fader of the start: waits until the load icon has closed.
// 0x2d4 bytes
class BootLoadFader : public FaderBase
{
public:
    BootLoadFader(sead::TaskConstructArg* a1); // 0034B60C
    ~BootLoadFader(); // 0034B674
    virtual void updateFade(); // 0034B58C v58
    virtual void onFadeChange(s32* change); // 0034B4F0 v5C
    virtual void startFade(); // 0034B510 v68
    virtual void drawFade(FaderDrawInfo* info); // 0034B520 v6C

    sead::GraphicsContext mGraphicsContext; // 1EC
};
