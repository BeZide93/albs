#pragma once

#include "System/Framework.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0048C18C;
namespace sead { class IDisposer; }
namespace sead { class GameFramework; }
namespace sead { class TaskBase; }

// 0x5c bytes, as far as is known
struct S_0048C18C
{
    u8 unk0[0x44];
    s32 unk44; // 44
    u8 unk48[0x10];
    s32 unk58; // 58
};

// 0x50 bytes, as far as is known
class sead::GameFramework : public sead::Framework
{
public:
    SEAD_RTTI_OVERRIDE(sead::GameFramework, sead::Framework);
    GameFramework(); // 0010CA4C
    virtual void createSystemTasks(sead::TaskBase* rootTask, s32* arg); // 0048E670 v14
    virtual s32 createControllerMgr(sead::TaskBase* rootTask); // 0048E718 v38
    virtual void vf3C(); // 0048E668 v3C
    virtual sead::IDisposer* vf40(S_0048C18C* a1); // 0048C18C v40
    virtual void vf44(); // 0048E66C v44
    virtual void vf48(); // 0048E7E0 v48
    virtual s32 vf4C() = 0; // v4C
    virtual s32 vf50() { return 0; } // never called: not in the game, v50
    virtual s32 vf54() { return 0; } // never called: not in the game, v54
    virtual void waitForStartDisplayLoop(); // 0048E7E4 v58

    u8 mDisplayState; // 28
    u8 unk29[0x3];
    sead::SafeString unk2C; // 2C
    sead::SafeString unk34; // 34
    sead::SafeString unk3C; // 3C
    s32 unk44; // 44
    void* mDrawLockCallback; // 48
    s32 unk4C; // 4C
};
