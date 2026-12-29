#pragma once

#include "Types.hpp"

namespace sead { class HeapArray; }
namespace sead { class TaskBase; }
namespace sead { class TaskClassId; }
namespace sead { class TaskConstructArg; }
namespace sead { class TaskMgr; }

// Says which task to create; type 2 is a function that creates it.
// 0x8 bytes, as far as is known
class sead::TaskClassId
{
public:
    bool isEqual(const sead::TaskClassId& other); // 004A1688
    sead::TaskBase* create(sead::TaskConstructArg* arg); // 0057D87C

    u8 mType; // 0
    u8 unk1[0x3];
    s32 mFactory; // 4
};

// 0xc bytes, as far as is known
class sead::TaskConstructArg
{
public:
    sead::HeapArray* mHeapArray; // 0
    sead::TaskMgr* mTaskMgr; // 4
    s32 mParameter; // 8
};
