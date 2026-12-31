#pragma once

#include "Library/FaderTaskBase.hpp"
#include "Raw.hpp"
#include "System/MethodTreeNode.hpp"
#include "System/TaskBase.hpp"
#include "System/TaskDelegateSlot.hpp"
#include "Types.hpp"

struct S_C_006F554C_114;
struct S_C_006F554C_17C;
namespace sead { class CalculateTask; }
namespace sead { class Color4f; }
namespace sead { class FaderTaskBase; }
namespace sead { class TaskConstructArg; }
namespace sead { class Viewport; }

// 0x4 bytes, as far as is known
struct S_C_006F554C_17C
{
    s32* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_C_006F554C_114
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// Changes from one task to the next behind a fade: out, wait until the next one is ready, in.
// 0x1ec bytes
class sead::FaderTaskBase : public sead::TaskBase
{
public:
    FaderTaskBase(sead::TaskConstructArg* arg, const char* name); // 0048E140
    ~FaderTaskBase(); // 0048E398
    virtual void pauseCalc(bool isPaused); // 0048E0B0 v10
    virtual void pauseCalcRec(bool isPaused); // 0048D8CC v18
    virtual void enter(); // 0048DCD0 v30
    virtual void attachCalcImpl(); // 0048D960 v3C
    virtual void detachCalcImpl(); // 0048D9C8 v44
    virtual sead::MethodTreeNode* getMethodTreeNode(s32 methodType); // 0048DB9C v50
    virtual s32 vf54() { return 0; } // never called: not in the game, v54
    virtual void updateFade(); // 0048DD04 v58
    virtual void onFadeChange(s32* change); // 0048D8C8 v5C
    virtual void calcFade(); // 0048DBB0 v60
    void onNextCreated(sead::CalculateTask* task); // 0048D934
    void setFadeFrames(s32 fadeOut, s32 wait, s32 fadeIn); // 0048E128
    void drawFill(sead::Viewport* viewport, sead::Color4f* color); // 00539418
    void calcCore_(); // 0048DD08
    bool createTask(sead::TaskCreateArg* arg); // 0048D9D0
    bool changeTask(sead::CalculateTask* prev, sead::TaskCreateArg* arg); // 0048DAB4

    u8 mRequest; // 6C
    u8 unk6D[0x3];
    sead::CalculateTask* mPrevTask; // 70
    sead::TaskCreateArg unk74; // 74
    sead::CalculateTask* mNextTask; // F4
    sead::TaskDelegateSlot mNextCreatedSlot; // F8
    sead::MethodTreeNode mCalcNode; // 134
    sead::MethodTreeNode mCalcCoreNode; // 184
    s32 mFrame; // 1D4
    s32 mFadeOutEnd; // 1D8
    s32 mWaitEnd; // 1DC
    s32 mFadeInEnd; // 1E0
    f32 mRate; // 1E4
    bool mIsNextReady; // 1E8
    u8 mFadeState; // 1E9
    u8 unk1EA[0x2];
};

inline sead::FaderTaskBase::~FaderTaskBase()
{
}
