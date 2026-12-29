#pragma once

#include "System/Container.hpp"
#include "System/ThreadLocalStorage.hpp"
#include "Types.hpp"

namespace sead { class Heap; }
namespace sead { class Thread; }
namespace sead { class ThreadMgr; }

// Nintendo's sead::ThreadMgr.
// 0x28 bytes
class sead::ThreadMgr
{
public:
    ThreadMgr(); // 0010E250
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual ~ThreadMgr(); // 004A15B8 v04
    void init(sead::Heap* heap); // 0010E1C8
    void createMainThread(sead::Heap* heap); // 0010E1CC
    bool isMainThread(); // 00580FEC

    u8 unk4[0x10];
    sead::ListImpl mThreads; // 14
    sead::Thread* mMainThread; // 20
    sead::ThreadLocalStorage mCurrentThread; // 24
};
