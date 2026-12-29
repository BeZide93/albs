#pragma once

#include "Gfx/CaptureRequest.hpp"
#include "System/BitFlag32.hpp"
#include "System/TaskCtrStereo.hpp"
#include "Types.hpp"

class FaderMgr;
class RenderViewport;
namespace sead { class Heap; }
namespace sead { class TaskConstructArg; }

// Calculates and draws everything in a frame: the world for each eye, effects, layouts and faders. Bits of the skip flags: 1 world, 2 layouts, 4 effects, 32 faders; the draw flags are for the left eye, the right eye and the bottom screen.
// 0x228 bytes
class TaskRender : public sead::TaskCtrStereo
{
public:
    TaskRender(sead::TaskConstructArg* arg); // 0014CEE4
    ~TaskRender(); // 0014CF70
    virtual void prepare(); // 0014BDE0 v28
    virtual void enter(); // 0014B768 v30
    virtual void attachDrawImpl(); // 0010EE50 v40
    virtual void calc(); // 0014B610 v58
    virtual void drawBottom(); // 0014B788 v60
    virtual void drawTopLeft(); // 0014C108 v64
    virtual void drawTopRight(s32 a1, s32 a2, s32 a3); // 0014C804 v68
    void drawSceneFade(); // 0014B258
    void drawColorFades(bool isTop); // 0014B3D8
    void startFrame(); // 0014B370
    void setInstance(); // 0014B1B0
    void setWorldHidden(bool isHidden, bool hidesEffects); // 0014B1D4
    void clearSkipFlags(); // 0014CEA4
    static void prepareScene(); // 0014B188

    bool mIsInstance; // 1AC
    u8 unk1AD[0x3];
    RenderViewport* mTopViewport; // 1B0
    RenderViewport* mBottomViewport; // 1B4
    RenderViewport* mViewport; // 1B8
    FaderMgr* mFaderMgr; // 1BC
    sead::Heap* mCaptureHeap; // 1C0
    CaptureRequest* mCaptures; // 1C4
    s32 mCaptureNumMax; // 1C8
    s32 mCaptureHead; // 1CC
    s32 mCaptureNum; // 1D0
    CaptureRequest mCaptureBuffer[3]; // 1D4
    bool mIsCovered; // 210
    bool mIsBottomLayoutHidden; // 211
    u8 unk212[0x2];
    s32 mCalcSkipFlags; // 214
    sead::BitFlag32 mDrawSkipFlags[3]; // 218
    s32 unk224; // 224
};
