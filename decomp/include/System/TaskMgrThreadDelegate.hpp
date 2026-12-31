#pragma once

#include "Types.hpp"

namespace sead { class TaskMgr; }
namespace sead { class TaskMgrThreadDelegate; }
namespace sead { class Thread; }

// Prepares tasks on a thread of their own.
// 0x10 bytes, as far as is known
class sead::TaskMgrThreadDelegate
{
public:
    virtual void invoke(sead::Thread* thread, s32 message); // 0068C464 v00

    sead::TaskMgr* mOwner; // 4
    s32 mFunction[2]; // 8
};
