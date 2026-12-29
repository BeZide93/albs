#pragma once

#include "System/MethodTreeNode.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/TaskBase.hpp"
#include "Types.hpp"

struct S_C_006F7488_104;
struct S_C_006F7488_B4;
namespace sead { class Task; }
namespace sead { class TaskConstructArg; }

// 0x4 bytes, as far as is known
struct S_C_006F7488_B4
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F7488_104
{
    s32* unk0; // 0
};

// Nintendo's sead::Task: a task that is calculated and drawn every frame.
// 0x110 bytes
class sead::Task : public sead::TaskBase
{
public:
    SEAD_RTTI_OVERRIDE(sead::Task, sead::TaskBase);
    Task(sead::TaskConstructArg* a1, const char* a2); // 00105C7C
    ~Task(); // 0049BA3C
    virtual void pauseCalc(bool isPaused); // 0049B968 v10
    virtual void pauseDraw(bool isPaused); // 0049B9D0 v14
    virtual void pauseCalcRec(bool isPaused); // 0049B798 v18
    virtual void attachCalcImpl(); // 0049B800 v3C
    virtual void attachDrawImpl(); // 0049B88C v40
    virtual void detachCalcImpl(); // 0049B918 v44
    virtual void detachDrawImpl(); // 0049B920 v48
    virtual sead::MethodTreeNode* getMethodTreeNode(s32 methodType); // 0049B928 v50
    virtual s32 vf54() { return 0; } // never called: not in the game, v54
    virtual void calc(); // 0049B960 v58
    virtual void draw(); // 0049B964 v5C
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf4C() { return 0; } // never called: not in the game, v4C

    sead::MethodTreeNode mCalcNode; // 6C
    sead::MethodTreeNode mDrawNode; // BC
    u8 unk10C; // 10C
    u8 unk10D[0x3];
};
