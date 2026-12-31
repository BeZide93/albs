#pragma once

#include "Raw.hpp"
#include "System/MethodTreeNode.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/TaskBase.hpp"
#include "Types.hpp"

struct S_C_006F5814_104;
struct S_C_006F5814_154;
struct S_C_006F5814_B4;
namespace sead { class TaskConstructArg; }
namespace sead { class TaskCtr; }

// 0x4 bytes, as far as is known
struct S_C_006F5814_B4
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F5814_104
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F5814_154
{
    s32* unk0; // 0
};

// A task that draws on both of the console's screens.
// 0x15c bytes, as far as is known
class sead::TaskCtr : public sead::TaskBase
{
public:
    SEAD_RTTI_OVERRIDE(sead::TaskCtr, sead::TaskBase);
    TaskCtr(sead::TaskConstructArg* arg, const char* name); // 004900D0
    ~TaskCtr(); // 00490298
    virtual void pauseCalc(bool isPaused); // 0048FF84 v10
    virtual void pauseDraw(bool isPaused); // 0048FFEC v14
    virtual void pauseCalcRec(bool isPaused); // 0048FBE0 v18
    virtual void attachCalcImpl(); // 0048FC48 v3C
    virtual void attachDrawImpl(); // 0048FCD4 v40
    virtual void detachCalcImpl(); // 0048FDA4 v44
    virtual void detachDrawImpl(); // 0048FDAC v48
    virtual sead::MethodTreeNode* getMethodTreeNode(s32 methodType); // 0048FE08 v50
    virtual s32 vf54() { return 0; } // never called: not in the game, v54
    virtual void calc(); // 0048FF78 v58
    virtual void drawTop(); // 0048FF80 v5C
    virtual void drawBottom(); // 0048FF7C v60
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf4C() { return 0; } // never called: not in the game, v4C

    sead::MethodTreeNode mCalcNode; // 6C
    sead::MethodTreeNode mTopDrawNode; // BC
    sead::MethodTreeNode mBottomDrawNode; // 10C
};

inline sead::TaskCtr::~TaskCtr()
{

}
