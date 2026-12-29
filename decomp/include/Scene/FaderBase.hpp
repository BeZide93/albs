#pragma once

#include "Library/FaderTaskBaseTypes.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class FaderDrawInfo;
namespace sead { class TaskConstructArg; }

// The base of all the game's own faders; what sead::DynamicCast asks for before a fader gets other times.
// 0x1ec bytes, as far as is known
class FaderBase : public sead::FaderTaskBase
{
public:
    FaderBase(sead::TaskConstructArg* arg, const char* name) : sead::FaderTaskBase(arg, name) {}
    SEAD_RTTI_OVERRIDE(FaderBase, sead::FaderTaskBase);
    virtual void pauseCalc(bool isPaused); // 0048E0AC v10
    virtual void pauseDraw(bool isPaused); // 0025D858 v14
    virtual void attachDrawImpl(); // 0025D84C v40
    virtual void detachDrawImpl(); // 0025D850 v48
    virtual bool isCovering(); // 00539404 v64
    virtual void startFade() {} // never called: not in the game, v68
    virtual void drawFade(FaderDrawInfo* info) {} // never called: not in the game, v6C
    virtual void startFrame(); // 0025D854 v70
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf4C() { return 0; } // never called: not in the game, v4C

};
