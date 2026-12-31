#pragma once

#include "Raw.hpp"
#include "Resource/ResourceMgrCreate.hpp"
#include "System/SafeString.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

namespace sead { class Heap; }

// 0xb0 bytes, as far as is known
class BackgroundThread : public sead::Thread
{
public:
    BackgroundThread(const sead::SafeString& name, sead::Heap* heap, s32 priority, s32 stackSize, s32 messageNum, s32 isBlocking); // 0025D640
    ~BackgroundThread(); // 0025D6E4
    virtual bool start(); // 0049BD40 v14
    virtual void calc(s32 message); // 0025D5C8 v3C
    virtual void wakeUp(); // 0025D624 v44
    virtual void execute() = 0; // v48
    void requestQuit(); // 0025D4F4

    bool mIsStarted; // 8C
    bool mIsQuitRequested; // 8D
    bool mIsAsleep; // 8E
    bool mIsSleepRequested; // 8F
    s32 unk90; // 90
    s32 unk94; // 94
    s32 unk98; // 98
    s32 unk9C; // 9C
    nn::os::LightEvent mFrameEvent; // A0
    nn::os::LightEvent mWakeUpEvent; // A8
};
