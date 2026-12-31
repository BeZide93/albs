#pragma once

#include "System/Heap.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

namespace nn { namespace os { class Thread; } }
namespace sead { class Heap; }
namespace sead { class MainThread; }

// Nintendo's sead::MainThread: stands for the thread that the program starts with.
// 0x8c bytes, as far as is known
class sead::MainThread : public sead::Thread
{
public:
    MainThread(sead::Heap* a1, nn::os::Thread* a2, sead::IDisposer* a3) : sead::Thread(a1, a2, a3) {}
    ~MainThread(); // 0048A2A0
    virtual void quit(bool isJam); // 0048A294 v18
    virtual void waitDone(); // 0048A29C v1C
    virtual void quitAndDestroySingleThread(bool isJam); // 0048A290 v20
    virtual void calc(s32 message); // 0048A298 v3C

};
