#pragma once

#include "Library/Color4fConstructor.hpp"
#include "Raw.hpp"
#include "Scene/FaderBase.hpp"
#include "Types.hpp"

class FaderDrawInfo;
namespace sead { class TaskConstructArg; }

// Fades to one color and back.
// 0x208 bytes
class SimpleFader : public FaderBase
{
public:
    SimpleFader(sead::TaskConstructArg* arg, const char* name); // 003C21F4
    ~SimpleFader(); // 003C2278
    virtual void startFade(); // 003C2178 v68
    virtual void drawFade(FaderDrawInfo* info); // 003C2184 v6C
    void setFrames(s32 fadeOut, s32 wait, s32 fadeIn); // 003C2154
    void resetFrames(); // 003C2160

    sead::Color4f mColor; // 1EC
    s32 mFadeOutFrames; // 1FC
    s32 mWaitFrames; // 200
    s32 mFadeInFrames; // 204
};
