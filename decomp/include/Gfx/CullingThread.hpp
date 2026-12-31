#pragma once

#include "System/Thread.hpp"
#include "Types.hpp"

// Works through the buffer of CullingMgr that is not in use, over and over.
// 0x90 bytes
class CullingThread : public sead::Thread
{
public:
    CullingThread(); // 0025EDD0
    ~CullingThread(); // 0049C004
    virtual void calc(s32 message); // 0025ED4C v3C

    bool mIsEnabled; // 8C
    u8 unk8D[0x3];
};
