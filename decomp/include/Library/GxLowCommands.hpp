#pragma once

#include "Types.hpp"

struct S_003E3EB0;
struct S_003E3EB0_;
namespace nn { namespace applet { class DisplayCaptureInfo; } }

// 0x4 bytes, as far as is known
struct S_003E3EB0_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003E3EB0
{
    s32 unk0; // 0
};

namespace nn { namespace gxlow { s32 cmdTriggerCmdReqQueue(s32* session); } } // 003E3DD8
namespace nn { namespace gxlow { s32 cmdWriteHwRegsWithMask(s32* session, s32 address, void* data, void* mask, s32 size); } } // 003E3E00
namespace nn { namespace gxlow { s32 cmdImportDisplayCaptureInfo(s32* session, nn::applet::DisplayCaptureInfo* out); } } // 003E3E60
namespace nn { namespace gxlow { s32 cmdRegisterInterruptRelayQueue(s32* session, s32 event, s32 flags, s32* outSharedMemory, s32* outThreadIndex); } } // 003E3EB0
namespace nn { namespace gxlow { void disableInterrupts(); } } // 003E3F00
namespace nn { namespace gxlow { namespace CTR { void disableInterrupts(); } } } // 003E3F04
