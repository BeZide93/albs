#pragma once

#include "Library/AppletCommand.hpp"
#include "Types.hpp"

struct S_00109300;
struct S_00109300_;
struct S_00109300__;

// 0x4 bytes, as far as is known
struct S_00109300_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00109300
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00109300__
{
    s32 unk0; // 0
};

namespace nn { namespace applet { s32 cmdInquireNotification(s32 id, u8* outNotification); } } // 001092BC
namespace nn { namespace applet { s32 glanceParameter(s32* outSender, AppletCommand* outCommand, void* buffer, s32 bufferSize, s32* outReadSize, s32* outHandle); } } // 00109300
namespace nn { namespace applet { bool isActive(); } } // 0010939C
