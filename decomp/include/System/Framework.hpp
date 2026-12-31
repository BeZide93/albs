#pragma once

#include "System/C_006F551C.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class FrameBuffer; }
namespace sead { class Framework; }
namespace sead { class Heap; }
namespace sead { class MethodTreeMgr; }
namespace sead { class TaskBase; }
namespace sead { class TaskMgr; }

// Nintendo's sead::Framework.
// 0x28 bytes, as far as is known
class sead::Framework
{
public:
    SEAD_RTTI_BASE(sead::Framework);
    Framework(); // 0010DA3C
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual void runWithHeap(sead::Heap* heap, sead::SafeString* rootTaskArg, void* arg); // 004A12E0 v10
    virtual void createSystemTasks(sead::TaskBase* rootTask, s32* arg) {} // never called: not in the game, v14
    virtual sead::FrameBuffer* getMethodFrameBuffer(s32 methodType) = 0; // v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    virtual void initRun(); // 004A13CC v28
    virtual void run(); // 004A13D0 v2C
    virtual sead::MethodTreeMgr* createMethodTreeMgr(sead::Heap* heap) = 0; // v30
    virtual void procReset(); // 004A1270 v34

    bool mIsResetReserved; // 4
    u8 unk5[0x3];
    s32 mResetParameter; // 8
    C_006F551C unkC; // C
    sead::ListImpl mResetSlots; // 10
    sead::TaskMgr* mTaskMgr; // 1C
    sead::MethodTreeMgr* mMethodTreeMgr; // 20
    sead::Heap* mMethodTreeMgrHeap; // 24
};
