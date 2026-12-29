#pragma once

#include "Gfx/VramBank.hpp"
#include "Library/RomArchive.hpp"
#include "Types.hpp"

struct S_0010A9FC;
struct S_0010AFF8;
struct S_0010B128;
class VramHeap;
class VramHeapPair;
namespace nn { namespace err { class FatalErrorInfo; } }
namespace nn { namespace fnd { class ExpHeapHead; } }
namespace nn { namespace fnd { class List; } }
namespace nn { namespace gxlow { class Command; } }
namespace nn { namespace gxlow { class CommandQueue; } }
namespace nn { namespace gxlow { class InterruptMgr; } }
namespace nn { namespace gxlow { class InterruptQueue; } }
namespace nn { namespace os { class LightEvent; } }

// 0x4 bytes, as far as is known
struct S_0010AFF8
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
class VramHeapPair
{
public:
    VramHeapPair(); // 0010A714

    VramHeap* mHeapA; // 0
    VramHeap* mHeapB; // 4
    s32 unk8; // 8
    u8 unkC; // C
    u8 unkD; // D
    u8 unkE[0x2];
};

// 0x4 bytes, as far as is known
struct S_0010A9FC
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
class nn::gxlow::CommandQueue
{
public:
    void initialize(s32 address); // 003E3380
    void finalize(); // 0010AD90
    s32 push(nn::gxlow::Command* command); // 003E33E0

    s32 mAddress; // 0
};

// 0x8 bytes, as far as is known
class nn::gxlow::InterruptQueue
{
public:
    void setVBlankSkipped(bool isSkipped); // 0010AE00

    s32 mEvent; // 0
    s32 mAddress; // 4
};

// A stretch of video memory, taken from front to back.
// 0x14 bytes, as far as is known
class VramHeap
{
public:
    s32 mStart; // 0
    s32 mSize; // 4
    s32 mPosition; // 8
    s32 mMark; // C
    VramBank mBank; // 10
    u8 unk11[0x3];
};

// 0xc bytes, as far as is known
class nn::fnd::List
{
public:
    void initialize(u16 nodeOffset); // 0010AD78
    void append(void* item); // 0010AD10
    nn::fnd::ExpHeapHead* findContainingHeap(void* address); // 0010ACB8
    void remove(void* item); // 003D31F4

    s32 mHead; // 0
    s32 mTail; // 4
    u16 mCount; // 8
    u16 mOffset; // A
};

// 0x4 bytes, as far as is known
struct S_0010B128
{
    s32 unk0; // 0
};

// 0x3c bytes, as far as is known
class nn::fnd::ExpHeapHead
{
public:
    void initialize(s32 signature, void* start, void* end, s32 options); // 001087BC
    void finalize(); // 003D3258

    s32 mSignature; // 0
    u8 unk4[0x8];
    nn::fnd::List mChildren; // C
    s32 mStart; // 18
    s32 mEnd; // 1C
    s32 mFlags; // 20
    nn::fnd::ExpHeapBlockLists mBlocks; // 24
};

namespace nn { namespace os { void unlockSimpleLock(s32* lock); } } // 0010A938
namespace nn { namespace err { void handleFailure(s32 result); } } // 0010A98C
namespace nn { namespace cfg { s32 closeSession(s32* session, s32 a1, s32 a2); } } // 0010A9FC
namespace nn { namespace cfg { s32 openSession(s32* session, const char* service); } } // 0010AA40
namespace nn { namespace dsp { bool isComponentLoaded(); } } // 0010AA9C
namespace nn { namespace dsp { s32 cmdLoadComponent(s32* session, void* component, s32 size, u16 programMask, s32 dataMask, bool* outIsLoaded); } } // 0010AAAC
namespace nn { namespace dsp { void sleep(); } } // 0010AB0C
namespace nn { namespace dsp { void wakeUp(); } } // 0010AB74
namespace nn { namespace err { s32 throwFatalErr(s32 result, s32 address); } } // 0010AC24
namespace nn { namespace gxlow { bool isInitialized(); } } // 0010ADF0
namespace nn { namespace gxlow { s32 cmdAcquireRight(s32* session, s32 process, bool a2); } } // 0010AE3C
namespace nn { namespace gxlow { s32 cmdReleaseRight(s32* session); } } // 0010AE80
namespace nn { namespace gxlow { s32 cmdRestoreVramSysArea(s32* session); } } // 0010AEA8
namespace nn { namespace gxlow { s32 cmdUnregisterInterruptRelayQueue(s32* session); } } // 0010AED0
namespace nn { namespace gxlow { bool isVramShared(); } } // 0010AEF8
namespace nn { namespace gxlow { nn::gxlow::InterruptMgr* getInterruptMgr(); } } // 0010AF08
namespace nn { namespace gxlow { s32* getSession(); } } // 0010AF18
namespace nn { namespace applet { s32 getWakeUpCommand(); } } // 0010AF24
namespace nn { namespace applet { void clearParameterEvent(); } } // 0010AF34
namespace nn { namespace applet { void waitForParameterEvent(); } } // 0010AF40
namespace nn { namespace applet { s32 stopNotificationThread(); } } // 0010AF4C
namespace nn { namespace applet { bool tryWaitForParameterEvent(); } } // 0010AFEC
namespace nn { namespace applet { s32 cmdAppletUtility(s32 id, s32 in, s32 inSize, s32 out, s32 outSize, s32 outResult); } } // 0010AFF8
namespace nn { namespace applet { s32 cmdSendParameter(s32 sender, s32 receiver, s32 command, s32 parameter, s32 parameterSize, s32 handle); } } // 0010B074
namespace nn { namespace applet { s32 cmdCancelParameter(u8 isSenderChecked, s32 sender, u8 isReceiverChecked, s32 receiver, u8* outIsCanceled); } } // 0010B0CC
namespace nn { namespace applet { s32 cmdGlanceParameter(s32* outSender, s32 id, s32* outCommand, void* buffer, s32 bufferSize, s32* outReadSize, s32* outHandle); } } // 0010B128
namespace nn { namespace applet { s32 cmdReceiveParameter(s32* outSender, s32 id, s32* outCommand, void* buffer, s32 bufferSize, s32* outReadSize, s32* outHandle); } } // 0010B1B4
namespace nn { namespace applet { s32 cmdReplySleepNotificationComplete(s32 id); } } // 0010B240

extern s32 sWakeUpCommand;
extern nn::os::LightEvent sAppletParameterEvent;
extern bool sIsVramShared;
extern u8 data_00716118;
extern s32 sAddressArbiter;
extern nn::err::FatalErrorInfo sFatalErrorInfo;
