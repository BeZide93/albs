#pragma once

#include "Net/CrossTask.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

class CrossMgr;
namespace sead { class Heap; }

// 0x94 bytes
class CrossThread : public sead::Thread
{
public:
    CrossThread(sead::Heap* heap, CrossMgr* mgr); // 00297A04
    ~CrossThread(); // 00297A7C
    virtual void calc(s32 message); // 00297974 v3C

    CrossMgr* mMgr; // 8C
    CrossTask mTask; // 90
    u8 unk91[0x3];
};
