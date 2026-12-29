#pragma once

#include "Raw.hpp"
#include "Types.hpp"

namespace nn { namespace os { class ThreadStartInfo; } }

// 0x14 bytes, as far as is known
class nn::os::ThreadStartInfo
{
public:
    void* mDestructor; // 0
    void* mFunction; // 4
    s32 mArg; // 8
    s32 mObject; // C
    s32 mAutoStack; // 10
};

namespace nn { namespace os { void runThread(nn::os::ThreadStartInfo* info); } } // 0010994C
namespace nn { namespace svc { s32 exitThread(); } } // 0010998C
