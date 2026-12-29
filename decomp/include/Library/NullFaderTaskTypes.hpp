#pragma once

#include "Library/FaderTaskBaseTypes.hpp"
#include "Types.hpp"

namespace sead { class MethodTreeNode; }
namespace sead { class TaskConstructArg; }

// The fader for a change of tasks that shows nothing.
// 0x1ec bytes
class NullFaderTask : public sead::FaderTaskBase
{
public:
    NullFaderTask(sead::TaskConstructArg* arg); // 0048E8DC
    ~NullFaderTask(); // 0048E918
    virtual void pauseDraw(bool isPaused); // 0048E8D8 v14
    virtual void attachDrawImpl(); // 0048E8C8 v40
    virtual void detachDrawImpl(); // 0048E8CC v48
    virtual sead::MethodTreeNode* getMethodTreeNode(s32 methodType); // 0048E8D0 v50
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf4C() { return 0; } // never called: not in the game, v4C

};
