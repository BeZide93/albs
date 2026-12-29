#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

struct S_001020C4;
struct S_001020F0;
struct S_001023E8_0;
struct S_00102588_54;
struct S_001025B0_34;
struct S_001029DC;
struct S_00102FB4;
struct S_001031B4_;
namespace nn { namespace os { class AutoStackManager; } }
namespace nngx { class DirtyState; }
namespace nngx { class FramebufferState; }
namespace nngx { class GlState; }
namespace nngx { class TextureState; }
namespace sead { class Arena; }
namespace sead { class FrameworkRunArg; }
namespace sead { class SystemInitializeArg; }

// 0x8 bytes, as far as is known
class sead::FrameworkRunArg
{
public:
    FrameworkRunArg(); // 00103220

    s32 mStackSize; // 0
    s32 mPriority; // 4
};

// 0x4 bytes, as far as is known
struct S_001020F0
{
    S_001020C4* unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_001029DC
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0xc];
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0xc bytes, as far as is known
struct S_00102FB4
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x20 bytes, as far as is known
struct S_001031B4_
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x10 bytes, as far as is known
struct S_001023E8_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_00102588_54
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_001020C4
{
    S_001020C4* unk0; // 0
    s32 unk4; // 4
};

// 0x238 bytes, as far as is known
struct S_001025B0_34
{
    u8 unk0[0x238];
};

// 0x8 bytes, as far as is known
class sead::SystemInitializeArg
{
public:
    SystemInitializeArg(); // 00103210

    u32 mHeapSize; // 0
    sead::Arena* mArena; // 4
};

namespace nn { namespace fs { s32 initializeSession(s32 session); } } // 001020C4
namespace nn { namespace fs { s32 cmdSetPriority(s32* session, s32 priority); } } // 001020F0
void func_00102120(s32 a0); // 00102120
namespace nn { namespace fs { s32 unmount(const char* archiveName); } } // 00102130
namespace nn { namespace os { s32 getAppMemorySize(); } } // 00102290
namespace nn { namespace os { s32 getUsingMemorySize(); } } // 001022A0
namespace nn { namespace os { s32 getDeviceMemorySize(); } } // 001022F4
namespace nn { namespace os { s32 setDeviceMemorySize(s32 size); } } // 00102304
namespace nn { namespace os { void invokeThreadFunction(s32 function); } } // 001023E4
namespace nn { namespace os { void setAutoStackManager(nn::os::AutoStackManager* manager); } } // 001023E8
namespace nn { namespace cfg { bool isDebugMode(); } } // 001023F8
namespace nn { namespace cfg { s32 getFsLatencyEmulationParam(); } } // 00102470
namespace nn { namespace cfg { void finalize(s32 a0); } } // 001024E0
namespace nn { namespace err { void throwFatalError(s32 result, u8 type, s32 address); } } // 00102550
namespace nn { namespace ndm { s32 initialize(); } } // 00102794
namespace nn { namespace srv { void notificationThread(); } } // 00102820
namespace nn { namespace srv { s32 connect(s32 portName); } } // 0010293C
namespace nn { namespace srv { s32 cmdEnableNotification(s32* semaphore); } } // 001029DC
namespace nn { namespace gxlow { void setSharedVram(); } } // 00102A18
namespace nn { namespace applet { void enableSleep(bool isSleepChecked); } } // 00102A2C
namespace nn { namespace applet { s32 getAttribute(); } } // 00102A4C
namespace nn { namespace applet { bool isPosition6(); } } // 00102A5C
namespace nn { namespace applet { void setAttribute(s32 attribute); } } // 00102A7C
namespace nn { namespace applet { bool isApplication(); } } // 00102A8C
namespace nn { namespace applet { bool isInitialized(); } } // 00102AA8
namespace nn { namespace applet { void callCloseCallbacks(); } } // 00102AB8
namespace nn { namespace applet { void clearCallbacks(); } } // 00102AF0
namespace nn { namespace applet { void setState(u8 state); } } // 00102B84
namespace nn { namespace applet { void setAppletId(s32 id); } } // 00102B94
namespace nn { namespace applet { s32 disconnect(); } } // 00102BA4
namespace nn { namespace applet { void setLockHandle(s32 handle); } } // 00102BF0
namespace nn { namespace applet { void setStartParamSize(s32 size); } } // 00102C00
namespace nn { namespace applet { void markAsEnabled(); } } // 00102C10
namespace nn { namespace applet { s32 getStartParamBuffer(); } } // 00102C24
namespace nn { namespace applet { void setStartState(s32 state); } } // 00102C30
namespace nn { namespace applet { void startEventThread(s32 priority, s32 parameterEvent, s32 notificationEvent); } } // 00102C40
namespace nn { namespace applet { void setStartSenderId(s32 id); } } // 00102DF8
namespace nn { namespace applet { void setApplicationCpuTimeLimit(s32 limit); } } // 00102E08
namespace nn { namespace applet { s32 setApplicationCpuTimeLimit(s32 fixed, s32 percent); } } // 00102E14
namespace nn { namespace applet { s32 cancelLibraryApplet(bool isApplicationEnd, u8* wakeupState); } } // 00102E40
namespace nn { namespace applet { s32 cmdInitialize(s32 id, s32 attribute, s32* notificationEvent, s32* parameterEvent); } } // 00102FB4
namespace nn { namespace applet { s32 cmdGetLockHandle(s32* lock, s32 attribute, s32* newAttribute, s32* powerButtonState); } } // 00103004
namespace nn { namespace applet { s32 cmdCloseApplication(s32 parameter, s32 parameterSize, s32 handle); } } // 00103060
namespace nn { namespace applet { s32 cmdPrepareToCloseApplication(bool isPreloadCanceled); } } // 001030B4
namespace nn { namespace applet { s32 cmdEnable(s32 attribute); } } // 001030F0
namespace nn { namespace applet { s32 connect(); } } // 00103128
namespace nngx { void finalizeFramebuffers(); } // 00103294
namespace nngx { void finalizePrograms(); } // 001033DC
namespace nngx { s32 finalizeState(); } // 001036D8
namespace nngx { void finalizeTextures(s32 a0, s32 a1, s32 a2, s32 a3); } // 001036F4
namespace nngx { void finalizeBuffers(); } // 00103A3C
namespace nngx { void finalizeHardwareState(); } // 00103B70

extern s32 data_006B4764;
extern sead::IDisposer* sSoundMgrDisposer;
extern s32 sAppletId;
extern s32 sAppletAttribute;
extern s32 data_007149B8;
extern nngx::FramebufferState* sFramebufferState;
extern nngx::GlState* sGlState;
extern nngx::DirtyState* sDirtyState;
extern nngx::TextureState* sTextureState;
extern s32 sHidSession;
