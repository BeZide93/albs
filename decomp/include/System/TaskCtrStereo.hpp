#pragma once

#include "Raw.hpp"
#include "System/MethodTreeNode.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/TaskCtr.hpp"
#include "Types.hpp"

struct S_C_006F793C_1A4;
namespace sead { class TaskConstructArg; }
namespace sead { class TaskCtrStereo; }

// 0x4 bytes, as far as is known
struct S_C_006F793C_1A4
{
    s32* unk0; // 0
};

// A task that draws the upper screen for each eye by itself.
// 0x1ac bytes, as far as is known
class sead::TaskCtrStereo : public sead::TaskCtr
{
public:
    SEAD_RTTI_OVERRIDE(sead::TaskCtrStereo, sead::TaskCtr);
    TaskCtrStereo(sead::TaskConstructArg* arg, const char* name); // 0049FE74
    ~TaskCtrStereo(); // 0049FF98
    virtual void pauseDraw(bool isPaused); // 0049FE00 v14
    virtual void attachDrawImpl(); // 0049FD40 v40
    virtual void detachDrawImpl(); // 0049FDD4 v48
    virtual sead::MethodTreeNode* getMethodTreeNode(s32 methodType); // 0048FDC8 v50
    virtual void drawTop(); // 0049FDEC v5C
    virtual void drawTopLeft(); // 0049FDF8 v64
    virtual void drawTopRight(s32 a1, s32 a2, s32 a3); // 0049FDFC v68

    sead::MethodTreeNode mRightDrawNode; // 15C
};
