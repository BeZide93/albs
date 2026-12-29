#include "System/GameFramework.hpp"

#include "Gfx/Graphics.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/Arena.hpp"
#include "Heap/Heap.hpp"
#include "Library/EmptySingleton.hpp"
#include "Library/FaderTaskBase.hpp"
#include "Raw.hpp"
#include "Scene/TaskCreators.hpp"
#include "Sound/ExternalSoundPlayer.hpp"
#include "Sound/SoundLink.hpp"
#include "System/GameFrameworkCtr.hpp"
#include "System/Heap.hpp"
#include "System/MethodTreeMgr.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/SystemMgrTaskArg.hpp"
#include "System/TaskBase.hpp"
#include "System/TaskClassId.hpp"
#include "System/TaskMgr.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void func_0048D1EC();
extern u8 data_006A8AFC[];
extern u8 data_006F66EC[];
extern s32 data_007275F0;
extern s32 data_007275F4;

sead::GameFramework::GameFramework()
{
    mDisplayState = 0;
    unk2C.mStringTop = (const char*)data_006A8AFC;
    unk34.mStringTop = (const char*)data_006A8AFC;
    unk3C.mStringTop = (const char*)data_006A8AFC;
    unk44 = 0;
    mDrawLockCallback = (void*)&lockGraphics;
    unk4C = 0;
}

// Makes the object behind 00716638 in the root task's heap.
sead::IDisposer* sead::GameFramework::vf40(S_0048C18C* a1)
{
    return func_0048C19C((sead::Heap*)field<s32>(a1, a1->unk58 * 4 + 0x44));
}

void sead::GameFramework::vf3C()
{

}

void sead::GameFramework::vf44()
{

}

void sead::GameFramework::createSystemTasks(sead::TaskBase* rootTask, s32* arg)
{
    createControllerMgr(rootTask);
    vf40((S_0048C18C*)rootTask);
    vcall<void>(this, 0x44, (s32)rootTask);
    vcall<void>(this, 0x3C, (s32)rootTask, arg[0]);
    vcall<void>(this, 0x48, (s32)rootTask, (s32)arg + 8);
}

s32 sead::GameFramework::createControllerMgr(sead::TaskBase* rootTask)
{
    s32 taskName[32];
    s32 createArg[32];
    sead::TaskClassId classId;
    classId.mFactory = (s32)&createTaskControllerMgr;
    classId.mType = 2;
    new (((sead::TaskCreateArg*)taskName)) sead::SystemMgrTaskArg(&classId);
    ((sead::TaskCreateArg*)taskName)->mParent = rootTask;
    sead::TaskMgr* taskMgr = mTaskMgr;
    memcpy(((sead::TaskCreateArg*)createArg), ((sead::TaskCreateArg*)taskName), 128);
    ((sead::TaskCreateArg*)createArg)->mConstructCallback = (s32)&func_0048D1EC;
    sead::TaskBase* taskBase = taskMgr->createTaskSync(((sead::TaskCreateArg*)createArg));
    s32 v4 = data_007275F0;
    if ((v4 & 1) == 0) {
        v4 = __cxa_guard_acquire((s32*)&data_007275F0);
        if (v4 != 0) {
            data_007275F4 = (s32)data_006F66EC;
            v4 = (s32)&data_007275F0;
        }
    }
    if (taskBase) v4 = taskBase->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_007275F4);
    return v4;
}

void sead::GameFramework::vf48()
{

}

// Does the frame's work without showing anything until the root task exists.
void sead::GameFramework::waitForStartDisplayLoop()
{
    s32 ticksPerSecond = (s32&)sTicksPerSecond;
    s32 waitHigh = data_0071545C * 0xA + (ticksPerSecond * 0 + (s32)(((s64)((u64)(u32)0xA * (u32)ticksPerSecond)) >> 32));
    for (;;) {
        sGraphics->lockDrawContext();
        mTaskMgr->beforeCalc();
        mTaskMgr->afterCalc();
        sGraphics->unlockDrawContext();
        if (mTaskMgr->mRootTask || mDisplayState != 0) break;
        s32 waitLow = (s32)((s64)((u64)(u32)0xA * (u32)ticksPerSecond));
        sead::Thread::sleep((s32)(join(waitLow, waitHigh) / join(0x3E8, 0)), (s32)((join(waitLow, waitHigh) / join(0x3E8, 0)) >> 32));
    }
    sead::MethodTreeMgr* methodTreeMgr = mMethodTreeMgr;
    methodTreeMgr->pauseAll(false);
    if (mDisplayState == 0) mDisplayState = 1;
}
