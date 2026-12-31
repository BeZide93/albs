#pragma once

#include "Library/LinkListConstructors.hpp"
#include "Library/OsConfigDsp.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class Task; } } }
namespace nw { namespace snd { namespace internal { class TaskManager; } } }

// Tasks in three lists by priority, which a thread of their own works through.
// 0x6c bytes, as far as is known
class nw::snd::internal::TaskManager
{
public:
    void initialize(); // 0011038C
    static nw::snd::internal::TaskManager* getInstance(); // 0040F2E4
    void cancelWait(); // 006765F8
    sead::BlockingQueue* finalize(); // 006766D8
    void waitForTask(); // 0040F484
    void executeTasks(); // 0040F21C
    nw::snd::internal::Task* getNextTask(s32 priority, bool isRemoved); // 0040F394
    void appendTask(nw::snd::internal::Task* task, s32 priority); // 0040F1C4
    void cancelTaskById(u32 id); // 0040F3F4
    void cancelTaskByIdImpl(u32 id); // 0040F3F8
    nw::snd::internal::TaskManager* destruct(); // 0040F508

    nw::ut::internal::LinkListImpl mLowList; // 0
    nw::ut::internal::LinkListImpl mMiddleList; // C
    nw::ut::internal::LinkListImpl mHighList; // 18
    nw::snd::internal::Task* mCurrentTask; // 24
    bool mIsWaitCanceled; // 28
    u8 unk29[0x3];
    nn::os::CriticalSection mLock; // 2C
    sead::BlockingQueue mQueue; // 38
};
