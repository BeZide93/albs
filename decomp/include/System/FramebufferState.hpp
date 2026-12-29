#pragma once

#include "Actor/Enemy/EnemyDamage.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/S_001150CC.hpp"
#include "Library/AppletCommand.hpp"
#include "Library/AppletPosition.hpp"
#include "Library/AppletSleepState.hpp"
#include "Library/AppletWakeUpState.hpp"
#include "Library/CmdlistParameter.hpp"
#include "Library/GxDisplay.hpp"
#include "Library/GxMemoryArea.hpp"
#include "Library/OsConfigDsp.hpp"
#include "Library/OsLightEvent.hpp"
#include "Raw.hpp"
#include "Resource/ResourceMgrCreate.hpp"
#include "Scene/FaderKind.hpp"
#include "System/Container.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

class AppFramework;
class FaderDrawInfo;
class FaderMgr;
class LightSet;
class LightTransition;
class RenderViewport;
struct S_00102070;
struct S_001053A8;
struct S_001053A8____18;
struct S_001053A8____50;
struct S_001053A8____8;
struct S_001053A8____84;
struct S_001053A8____98;
struct S_001053A8____9C;
struct S_001053A8____C;
struct S_001053A8____F3C;
struct S_001053A8____F98;
struct S_001053A8____F98_14;
struct S_001053A8____F98_8;
struct S_00105960;
struct S_00105960_;
struct S_00105960__;
struct S_00108CDC;
struct S_00115EDC;
struct S_002C2FFC_14;
struct S_002C2FFC_14_8;
struct S_002C2FFC_14_8_0;
struct S_00322CF4;
struct S_00322CF4_;
struct S_00323158_11C;
struct S_00323158_11C_0;
struct S_003E49E4;
struct S_003E49E4_;
struct S_003E4A54;
struct S_003E4A54_;
struct S_003E4CB8;
struct S_003E4CB8_;
struct S_003E4CB8__;
struct S_003E5130;
struct S_003E597C;
struct S_003E597C_;
struct S_004966A4_0;
struct S_00592354;
struct S_005FEBD8;
struct S_00600148;
struct S_006003B4;
struct S_006003B4_;
struct S_006006B0;
class TaskRender;
namespace nn { namespace applet { class CaptureBufferInfo; } }
namespace nn { namespace applet { class DisplayCaptureInfo; } }
namespace nn { namespace applet { class SleepAcceptedCallback; } }
namespace nn { namespace gxlow { class InterruptMgr; } }
namespace nn { namespace swkbd { class Config; } }
namespace nngx { class Cmdlist; }
namespace nngx { class Command; }
namespace nngx { class DirtyState; }
namespace nngx { class Framebuffer; }
namespace nngx { class FramebufferState; }
namespace nngx { class GlState; }
namespace nngx { class ProgramState; }
namespace nngx { class Renderbuffer; }
namespace nngx { class Request; }
namespace nngx { class Texture2D; }
namespace nngx { class TextureCubeMap; }
namespace nngx { class TextureState; }
namespace nngx { class VertexAttribute; }
namespace nngx { class VertexBufferState; }
namespace sead { class DefaultGfxMemoryMgrCtr; }
namespace sead { class FaderTaskBase; }
namespace sead { class Heap; }
namespace sead { class RenderBuffer; }
namespace sead { class TaskMgr; }

// 0x194 bytes, as far as is known
struct S_00102070
{
    u8 unk0[0x188];
    u8 unk188; // 188
    u8 unk189; // 189
    u8 unk18A; // 18A
    u8 unk18B; // 18B
    s32 unk18C; // 18C
    u8 unk190; // 190
    u8 unk191[0x3];
};

// 0x10 bytes, as far as is known
class nngx::FramebufferState
{
public:
    nngx::Framebuffer* mDefaultFramebuffer; // 0
    nngx::Renderbuffer* mRenderbuffers; // 4
    nngx::Framebuffer* mFramebuffer; // 8
    s32 unkC; // C
};

// 0xc bytes, as far as is known
struct S_001053A8
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// Receives the graphics chip's interrupts on a thread of its own and calls the handlers set for them.
// 0x1078 bytes, as far as is known
class nn::gxlow::InterruptMgr
{
public:
    void initialize(); // 003E376C
    void run(); // 003E395C
    void waitForInterrupt(); // 003E3AB4
    void finalize(); // 00108990

    nn::os::CriticalSection mLock; // 0
    u8 unkC[0x4];
    void* mHandlers[7]; // 10
    s32 mEvent; // 2C
    nn::gxlow::InterruptQueue mQueue; // 30
    nn::os::SharedMemoryBlock mSharedMemory; // 38
    u8 unk54[0x4];
    nn::gxlow::CommandQueue mCommandQueue; // 58
    s32 mFrameBufferInfos[2]; // 5C
    nn::os::LightEvent mInterruptEvent; // 64
    nn::os::Thread mThread; // 6C
    u8 mThreadIndex; // 74
    bool mIsFirstInitialization; // 75
    u8 mWaitState; // 76
    bool mIsEnding; // 77
    u8 unk78[0x1000];
};

// 0x4 bytes, as far as is known
struct S_00105960_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00105960
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00108CDC
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00115EDC
{
    s32 unk0; // 0
};

// 0x103c bytes, as far as is known
struct S_001053A8____C
{
    s32 unk0; // 0
    s32 unk4; // 4
    S_00115108 unk8; // 8
    u8 unk4C[0x4];
    s32 unk50; // 50
    s32 unk54; // 54
    S_001150CC unk58; // 58
    u8 unk8C[0x4];
    LightMgr unk90; // 90
};

// Holds one task for every kind of fade between scenes, and the plain color fades.
// 0x60 bytes, as far as is known
class FaderMgr
{
public:
    void startFrame(); // 0014A310
    void createFaders(TaskRender* parent, sead::TaskMgr* taskMgr); // 0014A168
    static FaderMgr* createInstance(sead::Heap* heap); // 0014A250
    void draw(FaderDrawInfo* info); // 0014A40C
    static void updateOverlayWindows(); // 0014A5B8
    void setupDraw(RenderViewport* viewport); // 0014A5D4
    bool isCovering(); // 00520A8C
    bool isFading(); // 00520B48
    sead::FaderTaskBase* startFader(FaderKind kind); // 0014A354
    void pauseFaders(bool isPaused); // 0014A204

    s32 unk0; // 0
    u8 unk4[0xc];
    sead::FaderTaskBase* mFaders[15]; // 10
    sead::ListImpl mColorFades; // 4C
    s32 mColorFadesOffset; // 58
    u8 unk5C; // 5C
    u8 unk5D[0x3];
};

// 0x4 bytes, as far as is known
struct S_001053A8____84
{
    LightSet* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001053A8____98
{
    LightTransition* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_002C2FFC_14_8_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x8 bytes, as far as is known
struct S_00322CF4
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00322CF4_
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// 0x18 bytes, as far as is known
struct S_00323158_11C_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// A format of -1 stands for a screen that shows nothing.
// 0x20 bytes, as far as is known
class nn::applet::DisplayCaptureInfo
{
public:
    s32 mUpperLeftAddress; // 0
    s32 mUpperRightAddress; // 4
    s32 mUpperFormat; // 8
    s32 mUpperStride; // C
    s32 mLowerLeftAddress; // 10
    s32 mLowerRightAddress; // 14
    s32 mLowerFormat; // 18
    s32 mLowerStride; // 1C
};

// 0x4 bytes, as far as is known
struct S_003E49E4_
{
    s32 unk0; // 0
};

// 0x20 bytes, as far as is known
struct S_003E49E4
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_003E4A54_
{
    s32 unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_003E4A54
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_003E4CB8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003E4CB8_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003E4CB8__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003E5130
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003E597C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003E597C_
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_004966A4_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_00592354
{
    s32 unk0; // 0
};

// 0x28 bytes, as far as is known
class nngx::Framebuffer
{
public:
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    nngx::Framebuffer* mNext; // 24
};

// 0x18 bytes, as far as is known
class nngx::VertexAttribute
{
public:
    s32 mPointer; // 0
    s32 mSize; // 4
    s32 mType; // 8
    s32 mStride; // C
    s32 mBufferId; // 10
    bool mIsNormalized; // 14
    bool mIsArrayEnabled; // 15
    u8 unk16[0x2];
};

// 0x4 bytes, as far as is known
struct S_00600148
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_006003B4
{
    S_006006B0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_006003B4_
{
    nngx::Renderbuffer* unk0; // 0
};

// 0x48 bytes, as far as is known
class nngx::Renderbuffer
{
public:
    s32 mAddress; // 0
    u8 unk4[0x20];
    nngx::Renderbuffer* unk24; // 24
    u8 unk28[0x14];
    s32 mArea; // 3C
    s32 mId; // 40
    nngx::Renderbuffer* mNext; // 44
};

// 0x14 bytes, as far as is known
class nn::applet::SleepAcceptedCallback
{
public:
    nn::applet::SleepAcceptedCallback* mPrev; // 0
    nn::applet::SleepAcceptedCallback* mNext; // 4
    void* mFunction; // 8
    s32 mArg; // C
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_00105960__
{
    s32 unk0; // 0
};

// 0x103c bytes, as far as is known
struct S_001053A8____8
{
    s32 unk0; // 0
    s32 unk4; // 4
    S_00115108 unk8; // 8
    u8 unk4C[0x4];
    s32 unk50; // 50
    s32 unk54; // 54
    S_001150CC unk58; // 58
    u8 unk8C[0x4];
    LightMgr unk90; // 90
};

// 0x6c bytes, as far as is known
struct S_001053A8____50
{
    u8 unk0; // 0
    u8 unk1; // 1
    u8 unk2[0x2];
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
    s32 unk48; // 48
    s32 unk4C; // 4C
    s32 unk50; // 50
    s32 unk54; // 54
    s32 unk58; // 58
    s32 unk5C; // 5C
    s32 unk60; // 60
    s32 unk64; // 64
    s32 unk68; // 68
};

// 0x18 bytes, as far as is known
struct S_001053A8____F98
{
    u8 unk0[0x8];
    S_001053A8____F98_8* unk8; // 8
    u8 unkC[0x8];
    S_001053A8____F98_14* unk14; // 14
};

// 0x8 bytes, as far as is known
struct S_001053A8____F98_14
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_001053A8____F98_8
{
    u8 unk0[0x4];
    S_001053A8____F98_8* unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001053A8____9C
{
    LightTransition* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_001053A8____F3C
{
    u8 unk0[0x4];
    S_001053A8____F3C* unk4; // 4
};

// 0xc bytes, as far as is known
struct S_002C2FFC_14
{
    u8 unk0[0x4];
    S_002C2FFC_14* unk4; // 4
    S_002C2FFC_14_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_002C2FFC_14_8
{
    S_002C2FFC_14_8_0* unk0; // 0
};

// 0x4c bytes, as far as is known
struct S_001053A8____18
{
    u8 unk0; // 0
    u8 unk1; // 1
    u8 unk2[0x6];
    EnemyDamage unk8; // 8
};

// 0x20 bytes, as far as is known
struct S_00323158_11C
{
    S_00323158_11C_0* unk0; // 0
    u8 unk4[0x18];
    s32 unk1C; // 1C
};

// 0x1c bytes, as far as is known
struct S_006006B0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    S_006006B0* unk18; // 18
};

// 0x44 bytes, as far as is known
struct S_005FEBD8
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

// Bits for the parts of the state that have to be written to the graphics chip before the next draw.
// 0x10 bytes, as far as is known
class nngx::DirtyState
{
public:
    s32 mTexture; // 0
    s32 mFramebuffer; // 4
    s32 mVertexBuffer; // 8
    s32 mProgram; // C
};

// Where the pictures of both screens lie in the memory that is shared with the other applet.
// 0x20 bytes, as far as is known
class nn::applet::CaptureBufferInfo
{
public:
    void calculateOffsets(); // 003E5228

    s32 mSize; // 0
    bool mIs3D; // 4
    u8 unk5[0x3];
    s32 mUpperLeftOffset; // 8
    s32 mUpperRightOffset; // C
    s32 mUpperFormat; // 10
    s32 mLowerLeftOffset; // 14
    s32 mLowerRightOffset; // 18
    s32 mLowerFormat; // 1C
};

namespace nn { namespace os { void sleepThread(s32 nanosecondsLow, s32 nanosecondsHigh); } } // 00104338
namespace nn { namespace dsp { void callCancelCallbacks(); } } // 00104518
void nngxStartLcdDisplay(); // 00104914
namespace nn { namespace applet { AppletPosition getPosition(); } } // 001049A8
namespace nn { namespace applet { bool isSystemApplet(); } } // 001049BC
namespace nn { namespace applet { void replySleepQuery(u8 reply); } } // 00104A2C
namespace nn { namespace applet { s32 getState(); } } // 00104A70
namespace nn { namespace applet { bool isCanceled(); } } // 00104A80
namespace nn { namespace applet { void setSleepState(AppletSleepState state); } } // 00104A90
namespace nn { namespace applet { bool handleNotification(); } } // 00104AA0
namespace nn { namespace applet { void setOrderedToJumpHome(bool isOrdered); } } // 00104F58
namespace nn { namespace applet { bool isSleepReplyPending(); } } // 00104F68
namespace nn { namespace applet { void setCanceled(); } } // 00104F7C
namespace nn { namespace applet { void runNotificationThread(); } } // 00104F90
namespace nn { namespace applet { void setInactive(); } } // 001052E8
namespace nn { namespace applet { void assignGpuRight(bool isAssigned); } } // 001052FC
namespace nn { namespace applet { void lockTransition(s32 transition, bool a1); } } // 00105374
namespace nn { namespace applet { AppletWakeUpState waitForStarting(s32* outSender, void* buffer, s32 bufferSize, s32* outReadSize, s32* outHandle, s32 unused, s32 timeoutLow, s32 timeoutHigh); } } // 001053A8
namespace nn { namespace applet { s32 unlockTransition(s32 transition); } } // 001057A0
namespace nn { namespace applet { s32 restoreVramSysArea(); } } // 001057CC
namespace nn { namespace applet { void setNotificationCallback(void* callback, s32 arg); } } // 001057F4
namespace nn { namespace applet { void clearHomeButtonState(); } } // 00105804
namespace nn { namespace applet { void sleepIfShellClosed(); } } // 00105820
namespace nn { namespace applet { void setPowerButtonClicked(bool isClicked); } } // 0010584C
namespace nn { namespace applet { bool isOrderedToClose(); } } // 0010585C
namespace nn { namespace applet { void setOrderedToClose(bool isOrdered); } } // 0010586C
namespace nn { namespace applet { void sendSleepReply(u8 reply); } } // 0010587C
namespace nn { namespace applet { s32 cmdIsRegistered(s32 id, u8* outIsRegistered); } } // 001058A8
namespace nn { namespace applet { s32 receiveParameter(s32* outSender, AppletCommand* outCommand, void* buffer, s32 bufferSize, s32* outReadSize, s32* outHandle, s32 timeoutLow, s32 timeoutHigh); } } // 00105960
namespace nn { namespace applet { void setActive(); } } // 00105C24
namespace nn { namespace gxlow { s32 acquireRight(); } } // 001088D4
namespace nn { namespace gxlow { s32 releaseRight(); } } // 0010893C
namespace nn { namespace gxlow { s32 restoreVramSysArea(); } } // 00108A7C
namespace nn { namespace applet { s32 callUtility(s32 id, void* in, s32 inSize, void* out, s32 outSize, s32* outResult); } } // 00108CDC
namespace nn { namespace applet { void notifyToWait(); } } // 00108F28
namespace nn { namespace applet { void closeSession(); } } // 00108F4C
namespace nn { namespace applet { s32 cmdNotifyToWait(s32 id); } } // 00109240
namespace nn { namespace applet { s32 cmdReplySleepQuery(s32 id, u8 reply); } } // 00109278
namespace nn { namespace applet { void restoreCameras(bool isRestored); } } // 001093AC
namespace nn { namespace applet { void stopCameras(); } } // 001093C0
namespace nn { namespace applet { void restartCameras(); } } // 00109430
namespace nn { namespace camera { s32 cmdGetSleepCamera(u8* outCameras); } } // 0010B278
namespace nn { namespace camera { s32 cmdGetActivatedCamera(u8* outCameras); } } // 0010B2F0
namespace nn { namespace svc { s32 createMemoryBlock(S_00115EDC* outHandle, s32 address, s32 size, s32 permission, s32 otherPermission); } } // 00115EDC
namespace nn { namespace svc { s64 getSystemTick(); } } // 00115F28
void closeGame(); // 0014AD6C
void clearFrameBuffer(AppFramework* framework, s32 flags, s32 a2); // 00323158
namespace nn { namespace gxlow { void initialize(s32 a0); } } // 003E31E4
namespace nn { namespace gxlow { void waitForInterrupt(); } } // 003E336C
namespace nn { namespace gxlow { namespace CTR { void setFrameBufferInfo(s32 screen, s32 buffer, s32 leftAddress, s32 rightAddress, s32 stride, s32 format, s32 select); } } } // 003E34D8
namespace nn { namespace gxlow { s32 saveVramSysArea(); } } // 003E3744
namespace nn { namespace gxlow { namespace CTR { void requestDisplayTransfer(s32 in, s32 inWidth, s32 inHeight, s32 out, s32 outWidth, s32 outHeight, s32 flags); } } } // 003E3AFC
namespace nn { namespace gxlow { void writeHwRegsWithMask(s32 address, void* data, void* mask, s32 size); } } // 003E3B68
namespace nn { namespace gxlow { namespace CTR { void writeHwRegsWithMask(s32 address, void* data, void* mask, s32 size); } } } // 003E3B6C
namespace nn { namespace gxlow { bool isFirstInitialization(s32 a0); } } // 003E3B9C
namespace nn { namespace gxlow { namespace CTR { bool isFirstInitialization(); } } } // 003E3BA0
namespace nn { namespace gxlow { s32 getDisplayCaptureInfo(nn::applet::DisplayCaptureInfo* out); } } // 003E3BB4
namespace nn { namespace gxlow { void setInterruptHandler(void* handler, s32 interrupt); } } // 003E3C28
namespace nn { namespace gxlow { namespace CTR { void* setInterruptHandler(void* handler, s32 interrupt); } } } // 003E3C2C
namespace nn { namespace gxlow { s32 getMaxCommandsInFlight(s32 a0); } } // 003E3C74
namespace nn { namespace gxlow { namespace CTR { s32 readHwRegs(s32 address, void* out, s32 size); } } } // 003E3C88
namespace nn { namespace gxlow { namespace CTR { void writeHwRegs(s32 address, void* data, s32 size); } } } // 003E3D04
namespace nn { namespace gxlow { s32 cmdSaveVramSysArea(s32* session); } } // 003E3DB0
namespace nn { namespace gxlow { void enableInterrupts(); } } // 003E3F10
namespace nn { namespace swkbd { bool setUpConfig(nn::swkbd::Config* config, s32 buffer, s32 bufferSize, s32 initialText, s32 dictionary, s32 initialStatus, s32 initialLearningData); } } // 003E3F30
namespace nn { namespace swkbd { bool start(u8* outWakeUpState, nn::swkbd::Config* config, s32 buffer, s32 bufferSize, s32 initialText, s32 dictionary, s32 initialStatus, s32 initialLearningData, s32 textCheckCallback); } } // 003E426C
namespace nn { namespace swkbd { void onMessage(s32 a0, s32 sender, nn::swkbd::Config* config, s32 size); } } // 003E43B0
namespace nn { namespace applet { bool isSleepEnabled(); } } // 003E4470
void func_003E4480(); // 003E4480
void func_003E4484(); // 003E4484
namespace nn { namespace applet { bool processPowerButton(); } } // 003E4488
namespace nn { namespace applet { void setMessageCallback(void* callback, s32 arg); } } // 003E452C
namespace nn { namespace applet { bool isOrderedToJumpHome(); } } // 003E4540
namespace nn { namespace applet { void removeSleepAcceptedCallback(nn::applet::SleepAcceptedCallback* callback); } } // 003E4550
namespace nn { namespace applet { bool isExpectedToProcessHomeButton(); } } // 003E46A4
namespace nn { namespace applet { void sendMessage(s32 receiver, void* message, s32 messageSize, s32 handle, s32 timeoutLow, s32 timeoutHigh); } } // 003E46C8
namespace nn { namespace applet { s32 sendScreensToLibraryApplet(s32 id); } } // 003E4700
namespace nn { namespace applet { void getDisplayCaptureInfo(nn::applet::DisplayCaptureInfo* out); } } // 003E4838
namespace nn { namespace applet { s32 jumpToHomeMenu(s32 parameter, s32 parameterSize, s32 handle); } } // 003E489C
namespace nn { namespace applet { S_003E49E4* copyBlock16Bit(s32 out, s32 in, s32 stride, S_003E49E4_* pixelOffsets); } } // 003E49E4
namespace nn { namespace applet { S_003E4A54* copyBlock24Bit(s32 out, s32 in, s32 stride, S_003E4A54_* pixelOffsets); } } // 003E4A54
namespace nn { namespace applet { bool waitForRegistration(s32 id, s32 unused, s32 timeoutLow, s32 timeoutHigh); } } // 003E4B34
namespace nn { namespace applet { void getAppletManInfo(u8 position, u8* outPosition, s32* outRequestedId, s32* outHomeMenuId, s32* outActiveId); } } // 003E4CB8
namespace nn { namespace applet { bool processHomeButton(); } } // 003E4D3C
namespace nn { namespace applet { s32 startSystemApplet(s32 id, s32 parameter, s32 parameterSize, s32 handle); } } // 003E4DDC
namespace nn { namespace applet { s32 startLibraryApplet(s32 id, void* parameter, s32 parameterSize, s32 handle); } } // 003E4FBC
namespace nn { namespace applet { bool isPowerButtonClicked(); } } // 003E5120
namespace nn { namespace applet { s32 waitForResponse(s32 sender, s32* outHandle); } } // 003E5130
namespace nn { namespace applet { s32 sendCaptureBufferInfo(nn::applet::CaptureBufferInfo* info, s32 size); } } // 003E535C
namespace nn { namespace applet { void prepareToJumpToHomeMenu(); } } // 003E5388
namespace nn { namespace applet { void copyScreens(s32 out, nn::applet::DisplayCaptureInfo* capture, nn::applet::CaptureBufferInfo* info); } } // 003E5414
namespace nn { namespace applet { void copyScreen(s32 out, s32 capture, s32 screen, bool isRightEye); } } // 003E54A8
namespace nn { namespace applet { void attachSharedMemory(nn::os::SharedMemoryBlock* block, s32 handle, s32 size, s32 otherPermission); } } // 003E564C
namespace nn { namespace applet { s32 prepareToStartSystemApplet(s32 id); } } // 003E5660
namespace nn { namespace applet { s32 prepareToStartLibraryApplet(s32 id); } } // 003E576C
namespace nn { namespace applet { s32 sendScreensToSystemApplet(s32 id); } } // 003E5858
namespace nn { namespace applet { s32 cmdJumpToHomeMenu(s32 parameter, s32 parameterSize, s32 handle); } } // 003E5928
namespace nn { namespace applet { s32 cmdGetAppletManInfo(s32 position, u8* outPosition, s32* outRequestedId, s32* outHomeMenuId, s32* outActiveId); } } // 003E597C
namespace nn { namespace applet { s32 cmdStartSystemApplet(s32 id, s32 parameter, s32 parameterSize, s32 handle); } } // 003E59EC
namespace nn { namespace applet { s32 cmdStartLibraryApplet(s32 id, void* parameter, s32 parameterSize, s32 handle); } } // 003E5A3C
namespace nn { namespace applet { s32 cmdSendCaptureBufferInfo(nn::applet::CaptureBufferInfo* info, s32 size); } } // 003E5A8C
namespace nn { namespace applet { s32 cmdPrepareToJumpToHomeMenu(); } } // 003E5AD8
namespace nn { namespace applet { s32 cmdPrepareToStartSystemApplet(s32 id); } } // 003E5B08
namespace nn { namespace applet { s32 cmdPrepareToStartLibraryApplet(s32 id); } } // 003E5B40
s32 createCmdlist(s32 bufferSize, s32 maxRequests); // 00496204
bool setGraphicsMemoryMgr(sead::DefaultGfxMemoryMgrCtr* mgr); // 004966A4
namespace nngx { s32 initializeFramebuffers(nngx::FramebufferState* state); } // 00590520
namespace nngx { void markFramebufferDirty(s32* dirtyFlags); } // 00590564
namespace nngx { s32 initializePrograms(nngx::ProgramState* state); } // 00591B0C
namespace nngx { void initializeRegisters(s32* dirtyFlags); } // 00592354
namespace nngx { void writeInitialRegisters(); } // 00592430
namespace nngx { s32 initializeState(nngx::GlState* state); } // 00592D0C
namespace nngx { s32 initializeTextures(nngx::TextureState* state); } // 005FE8B4
namespace nngx { void initializeTextureRegisters(s32* dirtyFlags); } // 005FEA68
namespace nngx { s32 initializeBuffers(nngx::VertexBufferState* state); } // 005FEB58
namespace nngx { void initializeVertexSources(s32* dirtyFlags); } // 005FEBCC
namespace nngx { s32 updateVertexSources(); } // 005FEBD8
namespace nngx { s32 initializeHardwareState(nngx::DirtyState* dirtyState); } // 005FEDF4
namespace nngx { nngx::Framebuffer* createFramebuffer(); } // 005FEEAC
s32 glGetError(); // 005FEF14
void nngxActiveDisplay(GxDisplay display); // 005FEF2C
void nngxCmdlistStorage(s32 bufferSize, s32 maxRequests); // 005FF850
namespace nngx { void initializeCmdlist(nngx::Cmdlist* cmdlist, s32 bufferSize, s32 buffer, s32 maxRequests, nngx::Request* requests); } // 005FF938
void nngxDeleteCmdlists(s32 count, s32* ids); // 005FF9AC
void nngxDisplaybufferStorage(s32 format, s32 width, s32 height, GxMemoryArea area); // 005FFAF0
void nngxEnableCmdlistCallback(s32 request); // 005FFBDC
void nngxFlush3DCommand(); // 005FFC18
void nngxFlush3DCommandNoCacheFlush(); // 005FFDC0
void nngxFlush3DCommandPartially(s32 size); // 005FFF7C
void nngxGenCmdlists(s32 count, s32* ids); // 00600148
void nngxGenDisplaybuffers(s32 count, s32* ids); // 0060027C
void nngxGetAllocator(void** allocator, void** deallocator); // 006003B4
void nngxGetCmdlistParameteri(CmdlistParameter parameter, s32* out); // 006003D8
bool nngxInitialize(void* allocator, void* deallocator); // 006006B0
void nngxRunCmdlist(); // 00601390
namespace nngx { void runCmdlist(nngx::Cmdlist* cmdlist); } // 006013F0
void nngxSetCmdlistCallback(void* callback); // 00601450
void nngxSplitDrawCmdlist(); // 00601468
void nngxStopCmdlist(); // 00601600
void nngxSwapBuffers(GxDisplay display); // 00601658
void nngxWaitCmdlistDone(); // 006017F0
namespace nn { namespace gxlow { s32 readHwRegs(s32 address, void* out, s32 size); } } // 0060191C
namespace nn { namespace gxlow { void requestDma(s32 in, s32 out, s32 size, bool isCacheFlushed); } } // 00601920
namespace nn { namespace gxlow { void setFrameBufferInfo(s32 screen, s32 buffer, s32 leftAddress, s32 rightAddress, s32 stride, s32 format, s32 select); } } // 00601934
namespace nn { namespace gxlow { void requestDisplayTransfer(s32 in, s32 inWidth, s32 inHeight, s32 out, s32 outWidth, s32 outHeight, s32 flags); } } // 00601954
namespace nn { namespace gxlow { void requestMemoryFill(s32 start0, s32 end0, s32 value0, u16 control0, s32 start1, s32 end1, s32 value1, u16 control1); } } // 00601974
namespace nn { namespace gxlow { void requestTextureCopy(s32 in, s32 out, s32 size, s32 inWidth, s32 inGap, s32 outWidth, s32 outGap, s32 flags); } } // 00601994
namespace nn { namespace gxlow { void writeHwRegs(s32 address, void* data, s32 size); } } // 006019B4
namespace nngx { nngx::TextureCubeMap* createTextureCubeMap(s32 id); } // 006024D0
namespace nngx { nngx::Texture2D* createTexture2D(s32 id); } // 00602598
namespace nngx { void* createVertexState(); } // 00602630

extern u8 data_00700000[];
extern s32 sWakeUpTimeoutLow;
extern s32 sWakeUpTimeoutHigh;
extern void* sAllocator;
extern void* sDeallocator;
extern bool sIsDspStoppedForApplet;
extern s32 sNoHandle;
extern s32 sInfiniteTimeoutLow;
extern s32 sInfiniteTimeoutHigh;
extern s32 sZeroTimeoutLow;
extern s32 sZeroTimeoutHigh;
extern bool sIsAppletActive;
extern s32 sAppletState;
extern AppletSleepState sAppletSleepState;
extern bool sIsSleepEnabled;
extern nn::applet::SleepAcceptedCallback* sFirstSleepAcceptedCallback;
extern nn::applet::SleepAcceptedCallback* sLastSleepAcceptedCallback;
extern void* sHomeButtonCallback;
extern void* sRequestCallback;
extern void* sMessageCallback;
extern void* sDspSleepCallback;
extern void* sDspWakeUpCallback;
extern void* sSleepQueryCallback;
extern void* sSleepCanceledCallback;
extern void* sSleepAcceptedCallback;
extern void* sAwakeCallback;
extern void* sShutdownCallback;
extern void* sPowerButtonCallback;
extern s32 sJumpHomeCallback;
extern void* sOrderToCloseCallback;
extern void* sReceiveFilterCallback;
extern s32 sHomeButtonCallbackArg;
extern s32 sRequestCallbackArg;
extern s32 sMessageCallbackArg;
extern s32 sDspSleepCallbackArg;
extern s32 sDspWakeUpCallbackArg;
extern s32 sSleepQueryCallbackArg;
extern s32 sSleepCanceledCallbackArg;
extern s32 sSleepAcceptedCallbackArg;
extern s32 sAwakeCallbackArg;
extern s32 sShutdownCallbackArg;
extern s32 sPowerButtonCallbackArg;
extern s32 sJumpHomeCallbackArg;
extern s32 sOrderToCloseCallbackArg;
extern s32 sReceiveFilterCallbackArg;
extern s32 sRequestTimeoutLow;
extern s32 sRequestTimeoutHigh;
extern s32 sKeyboardTimeoutLow;
extern s32 sKeyboardTimeoutHigh;
extern sead::DefaultGfxMemoryMgrCtr* sGraphicsMemoryMgr;
extern nngx::Command* sCurrentCommand;
extern nngx::Command* sCommandBufferEnd;
extern nngx::ProgramState* sProgramState;
extern nngx::VertexBufferState* sVertexBufferState;
extern bool sIsNotificationThreadEnding;
extern s32 sAptSession;
extern nn::gxlow::InterruptMgr* sInterruptMgr;
extern s32 sCameraSession;
extern u8 data_0079CAB8[];
extern s32 sNngxTopScreenWidth;
extern bool sIsCmdlistRunning;
extern bool sIsRunRequested;
extern nngx::Cmdlist* sCmdlists[32];
extern nngx::Cmdlist* sBoundCmdlist;
extern nngx::Cmdlist* sRunningCmdlist;
extern s32 sActiveDisplay;
extern s32 sDisplayMode;
extern nn::os::CriticalSection sSleepAcceptedCallbackLock;
extern nn::os::SharedMemoryBlock sKeyboardMemory;
extern sead::RenderBuffer sCurrentRenderBuffer;
