#pragma once

#include "Math/Vector.hpp"
#include "System/CalculateTaskTypes.hpp"
#include "System/Container.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class BackgroundThread;
class BackgroundThreadMgr;
class DemoMgr;
class H3dCamera;
struct S_00122DC0_28_C4_30_48;
struct S_00122DC0_28_C4_30_90;
struct S_001E252C_18;
struct S_0048A16C;
struct S_0048A16C_0;
struct S_0049F79C_0;
class TaskStage;
namespace sead { class Heap; }
namespace sead { class TaskConstructArg; }

// Threads that do long work a piece per frame wait here for the main thread's next calculation.
// 0x4c bytes, as far as is known
class BackgroundThreadMgr
{
public:
    static void createInstance(sead::Heap* heap); // 00101ED4
    void waitForFrame(BackgroundThread* thread); // 001E2664
    void remove(BackgroundThread* thread); // 001E26CC
    void signalFrame(); // 001E2720
    static void sleep(s32 milliseconds, bool isFrameSignaled); // 001E256C
    void quitAll(); // 001E252C

    s32 unk0; // 0
    u8 unk4[0xc];
    sead::ListImpl mWaitingThreads; // 10
    s32 mWaitingOffset; // 1C
    sead::ListImpl unk20; // 20
    s32 mThreadsOffset; // 2C
    sead::CriticalSection mCriticalSection; // 30
    u8 unk44[0x8];
};

// 0x4 bytes, as far as is known
struct S_00122DC0_28_C4_30_48
{
    H3dCamera* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00122DC0_28_C4_30_90
{
    s32 unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_0049F79C_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_001E252C_18
{
    u8 unk0[0x4];
};

// 0x4c bytes, as far as is known
struct S_0048A16C_0
{
    u8 unk0[0x48];
    s32 unk48; // 48
};

// A camera of a bch file.
// 0x38 bytes, as far as is known
class H3dCamera
{
public:
    u8 unk0[0x1c];
    sead::Vector3f mPosition; // 1C
    u8 mViewType; // 28
    u8 unk29[0x7];
    void* mView; // 30
    void* mProjection; // 34
};

// 0x50 bytes, as far as is known
struct S_0048A16C
{
    S_0048A16C_0* unk0; // 0
    u8 unk4[0x48];
    u8 unk4C; // 4C
    u8 unk4D[0x3];
};

// 0xbc bytes
class TaskStage : public sead::CalculateTask
{
public:
    TaskStage(sead::TaskConstructArg* a1); // 00518CCC
    ~TaskStage(); // 00518D04
    virtual void prepare(); // 00518C54 v28
    virtual void enter(); // 00518C2C v30
    virtual void exit(); // 00518BCC v34
    virtual void calc(); // 00518BBC v58
    bool requestChange(TaskStage** outTask, s32 fader); // 00518B3C

};

extern DemoMgr* sDemoMgr;
extern sead::IDisposer* sDemoMgrDisposer;
extern const char* sBgmStaffCreditName;
