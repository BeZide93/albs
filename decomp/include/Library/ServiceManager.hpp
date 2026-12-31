#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_001048D8;

// 0x4 bytes, as far as is known
struct S_001048D8
{
    s32 unk0; // 0
};

namespace nn { namespace ndm { void overrideDefaultDaemons(s32 mask); } } // 001047C4
namespace nn { namespace ndm { s32 cmdOverrideDefaultDaemons(s32 mask); } } // 001047C8
namespace nn { namespace srv { s32 initialize(); } } // 00104800
namespace nn { namespace srv { s32 getServiceHandle(s32* session, const char* name, s32 nameLength, s32 flags); } } // 00104868
namespace nn { namespace srv { s32 cmdRegisterClient(); } } // 0010489C
namespace nn { namespace srv { s32 cmdReceiveNotification(s32* message); } } // 001048D8

extern s32 sSrvUserCount;
extern s32 sSrvSession;
