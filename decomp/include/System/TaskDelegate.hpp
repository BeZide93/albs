#pragma once

#include "Types.hpp"

namespace sead { class Task; }
namespace sead { class TaskDelegate; }

// Calls the calc and the draw of a task from their nodes in the tree of what runs in a frame.
// 0x10 bytes, as far as is known
class sead::TaskDelegate
{
public:
    virtual void invoke(); // 0068AFD0 v00

    sead::Task* mOwner; // 4
    s32 mFunction[2]; // 8
};
