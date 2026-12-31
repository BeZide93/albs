#pragma once

#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

namespace sead { class DelegateThread; }
namespace sead { class Heap; }
namespace sead { class HeapArray; }
namespace sead { class ThreadDelegate; }

// 0x18 bytes, as far as is known
class sead::HeapArray
{
public:
    sead::Heap* mHeaps[4]; // 0
    bool mIsAdjusted[4]; // 10
    s32 mPrimaryIndex; // 14
};

// 0x10 bytes, as far as is known
class sead::ThreadDelegate
{
public:
    s32* unk0; // 0
    void* mObject; // 4
    s32 mFunction[2]; // 8
};

// Nintendo's sead::DelegateThread: a thread that calls a function for each message that it gets.
// 0x90 bytes
class sead::DelegateThread : public sead::Thread
{
public:
    DelegateThread(const sead::SafeString& name, sead::ThreadDelegate* delegate, sead::Heap* heap, s32 priority, s32 blockType, s32 quitMessage, s32 stackSize, s32 messageQueueSize); // 0048FAB0
    ~DelegateThread(); // 0048FAF4
    virtual void calc(s32 message); // 0048FA94 v3C

    sead::ThreadDelegate* mDelegate; // 8C
};
