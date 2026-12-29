#pragma once

#include "Input/ControllerBase.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

namespace sead { class Controller; }
namespace sead { class ControllerMgr; }

// Nintendo's sead::Controller: a controller with its addons (like the accelerometer) and the wrappers that read it.
// 0x15c bytes, as far as is known
class sead::Controller
{
public:
    Controller(sead::ControllerMgr* mgr); // 00489C30
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual void calc(); // 00489B3C v10
    virtual bool isConnected(); // 0057D214 v14
    virtual void calcImpl() = 0; // v18
    virtual bool isIdle(); // 0048F330 v1C

    sead::ControllerBase mBase; // 4
    u8 mId; // 134
    u8 unk135[0x3];
    sead::ControllerMgr* mMgr; // 138
    sead::ListImpl mAddons; // 13C
    s32 mAddonsOffset; // 148
    sead::ListImpl mWrappers; // 14C
    s32 mWrappersOffset; // 158
};
