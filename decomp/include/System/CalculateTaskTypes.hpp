#pragma once

#include "System/MethodTreeNode.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/TaskBase.hpp"
#include "Types.hpp"

struct S_C_006F52FC_B4;
struct S_C_006F52FC_E;
namespace sead { class CalculateTask; }
namespace sead { class TaskConstructArg; }

// 0x4 bytes, as far as is known
struct S_C_006F52FC_B4
{
    s32* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_006F52FC_E
{
    s32 unk0; // 0
    u8 unk4; // 4
    u8 unk5[0x3];
};

// Nintendo's sead::CalculateTask: a task that is calculated every frame but draws nothing itself.
// 0xbc bytes, as far as is known
class sead::CalculateTask : public sead::TaskBase
{
public:
    SEAD_RTTI_OVERRIDE(sead::CalculateTask, sead::TaskBase);
    CalculateTask(sead::TaskConstructArg* a1, const char* a2); // 0048D088
    ~CalculateTask(); // 0048D1B0
    virtual void pauseCalc(bool isPaused); // 0048D01C v10
    virtual void pauseDraw(bool isPaused); // 0048D084 v14
    virtual void pauseCalcRec(bool isPaused); // 00109630 v18
    virtual void attachCalcImpl(); // 0048CF74 v3C
    virtual void attachDrawImpl(); // 0048D000 v40
    virtual void detachCalcImpl(); // 00490C30 v44
    virtual void detachDrawImpl(); // 0048D004 v48
    virtual sead::MethodTreeNode* getMethodTreeNode(s32 methodType); // 0048D008 v50
    virtual s32 vf54() { return 0; } // never called: not in the game, v54
    virtual void calc(); // 0048D018 v58
    void attachCalc(); // 0049F790
    void reattachCalc(); // 0049F76C
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf4C() { return 0; } // never called: not in the game, v4C

    sead::MethodTreeNode mCalcNode; // 6C
};
