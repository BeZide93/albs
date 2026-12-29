#pragma once

#include "Field/Course.hpp"
#include "Gfx/GraphicsContext.hpp"
#include "Scene/FaderBase.hpp"
#include "Types.hpp"

class FaderDrawInfo;
class LayoutWindow;
namespace sead { class TaskConstructArg; }

// The fader with the loading window over black.
// 0x2e4 bytes
class LoadingFader : public FaderBase
{
public:
    LoadingFader(sead::TaskConstructArg* a1); // 00323C94
    ~LoadingFader(); // 00323D3C
    virtual void onFadeChange(s32* change); // 0012C6C4 v5C
    virtual void startFade(); // 00323BF0 v68
    virtual void drawFade(FaderDrawInfo* info); // 00323BFC v6C
    void setCourse(Course course); // 0043BC3C
    void setFrames(s32 fadeOut, s32 wait, s32 fadeIn); // 00323BCC
    void resetFrames(); // 00323BD8

    LayoutWindow* mWindow; // 1EC
    sead::GraphicsContext mGraphicsContext; // 1F0
    s32 mFadeOutFrames; // 2D8
    s32 mWaitFrames; // 2DC
    s32 mFadeInFrames; // 2E0
};
