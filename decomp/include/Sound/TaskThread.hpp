#pragma once

#include "Library/OsConfigDsp.hpp"
#include "Resource/ResourceMgrCreate.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class TaskThread; } } }
namespace nw { namespace snd { namespace internal { class ThreadStack; } } }

// 0x18 bytes, as far as is known
class nw::snd::internal::TaskThread
{
public:
    static nw::snd::internal::TaskThread* getInstance(); // 0040E8EC
    void create(s32 priority, nw::snd::internal::ThreadStack* stack); // 0040E968
    void destroy(); // 0040EA34
    void run(); // 0040E860
    nw::snd::internal::TaskThread* destruct(); // 0040EAA4

    nn::os::Thread mThread; // 0
    nn::os::CriticalSection mLock; // 8
    bool mIsFinishing; // 14
    bool mIsCreated; // 15
    u8 unk16[0x2];
};
