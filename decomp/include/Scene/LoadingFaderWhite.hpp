#pragma once

#include "Gfx/GraphicsContext.hpp"
#include "Scene/FaderBase.hpp"

class FaderDrawInfo;
class LayoutWindow;
namespace sead { class TaskConstructArg; }

// The fader with a loading window over a color that is almost white.
// 0x2d8 bytes
class LoadingFaderWhite : public FaderBase
{
public:
    LoadingFaderWhite(sead::TaskConstructArg* arg); // 003A0528
    ~LoadingFaderWhite(); // 003A05BC
    virtual void startFade(); // 003A0454 v68
    virtual void drawFade(FaderDrawInfo* info); // 003A0464 v6C

    LayoutWindow* mWindow; // 1EC
    sead::GraphicsContext mGraphicsContext; // 1F0
};
