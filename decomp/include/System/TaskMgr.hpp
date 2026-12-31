#pragma once

#include "Library/FaderTaskBase.hpp"
#include "System/Container.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/DelegateThread.hpp"
#include "System/MethodTreeNode.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/TaskMgrInitializeArg.hpp"
#include "Types.hpp"

struct S_0048B7E4_20;
struct S_0048BAF4__0;
struct S_0049D0D8_4;
struct S_0049D0D8_8;
struct S_0049DC40_1C;
struct S_0049E254;
namespace sead { class FaderTaskBase; }
namespace sead { class Framework; }
namespace sead { class Resource; }
namespace sead { class ResourceMgr; }
namespace sead { class TaskBase; }
namespace sead { class TaskClassId; }
namespace sead { class TaskCreateContextList; }
namespace sead { class TaskDelegateSlot; }
namespace sead { class TaskMgr; }
namespace sead { class Thread; }

// 0x4 bytes, as far as is known
struct S_0049D0D8_8
{
    u8 unk0[0x4];
};

// 0x14 bytes, as far as is known
struct S_0048BAF4__0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0xc bytes, as far as is known
struct S_0048B7E4_20
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0049D0D8_4
{
    u8 unk0[0x4];
    S_0049D0D8_4* unk4; // 4
    sead::TaskBase* unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0049DC40_1C
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x6c bytes, as far as is known
struct S_0049E254
{
    u8 unk0[0x60];
    u8 unk60; // 60
    u8 unk61[0x3];
    u8 unk64; // 64
    u8 unk65[0x3];
    const char* unk68; // 68
};

// Nintendo's sead::Resource.
// 0xc bytes, as far as is known
class sead::Resource
{
public:
    SEAD_RTTI_BASE(sead::Resource);
    void postCreate(); // 0049F6F4

    sead::ListNode mListNode; // 4
};

// Nintendo's sead::TaskMgr: makes the tasks, prepares them in a thread of its own, runs them and takes them away.
// 0x180 bytes
class sead::TaskMgr
{
public:
    virtual void vf00();
    TaskMgr(sead::TaskMgrInitializeArg* arg); // 0049E510
    void appendToList(sead::ListImpl* list, sead::TaskBase* task); // 0049D0D8
    bool changeTaskState(sead::TaskBase* task, s32 state); // 0049DA04
    void prepareTask(sead::Thread* thread, s32 message); // 0049E3C8
    void doDestroyTask(sead::TaskBase* task); // 0049D774
    void destroyTaskSync(sead::TaskBase* task); // 0049D83C
    static sead::TaskMgr* createInstance(sead::TaskMgrInitializeArg* arg); // 0049CE98
    void destroyAllAndCreateRoot(); // 0049DE34
    sead::TaskBase* findTask(const sead::TaskClassId& id); // 0049E254
    bool requestChange(const sead::TaskCreateArg& arg); // 0049D884
    bool requestCreate(const sead::TaskCreateArg& arg); // 0049DBDC
    sead::TaskBase* createTaskSync(sead::TaskCreateArg* arg); // 0049D4A8
    void initialize(); // 0049E064
    void calcCreation(); // 0049D1EC
    bool isDestroyable(sead::TaskBase* task); // 0049D060
    bool pushCreateRequest(sead::TaskCreateArg* arg, sead::TaskDelegateSlot* slot); // 0049DC40
    void createHeap(sead::HeapArray* out, sead::TaskCreateArg* arg); // 0049CEC8
    void beforeCalc(); // 0049D1E8
    sead::TaskBase* doCreateTask(sead::TaskCreateArg* arg, sead::HeapArray* heaps); // 0049D3D8
    void afterCalc(); // 0049D8E0
    void calcDestruction(); // 0049D8E4

    sead::CriticalSection mCriticalSection; // 4
    u8 unk18[0x8];
    sead::Framework* mFramework; // 20
    sead::DelegateThread* mPrepareThread; // 24
    sead::FaderTaskBase* mDefaultFader; // 28
    sead::ListImpl mPrepareList; // 2C
    sead::ListImpl mPrepareDoneList; // 38
    sead::ListImpl mActiveList; // 44
    u8 unk50[0x4];
    s32 unk54; // 54
    s32 unk58; // 58
    u8 unk5C[0xc];
    sead::ListImpl mDestroyableList; // 68
    sead::HeapArray mHeapArray; // 74
    sead::TaskCreateContextList* mCreateContexts; // 8C
    s32 mMaxCreateNum; // 90
    sead::TaskBase* mRootTask; // 94
    sead::TaskCreateArg mRootTaskArg; // 98
    sead::TaskMgrInitializeArg mInitializeArg; // 118
    sead::MethodTreeNode mCalcNode; // 130
};

extern sead::ResourceMgr* sResourceMgr;
