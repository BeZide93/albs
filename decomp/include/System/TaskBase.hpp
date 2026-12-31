#pragma once

#include "System/Container.hpp"
#include "System/DelegateThread.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0049F9B0;
struct S_0049F9B0_5C;
struct S_0049F9B0_5C_20;
struct S_0049F9B0_5C_20_20;
struct S_0049F9B0_5C_20_20_0;
namespace sead { class Framework; }
namespace sead { class MethodTreeMgr; }
namespace sead { class MethodTreeNode; }
namespace sead { class TaskBase; }
namespace sead { class TaskConstructArg; }
namespace sead { class TaskCreateArg; }
namespace sead { class TaskMgr; }
namespace sead { class TreeNode; }

// 0x60 bytes, as far as is known
struct S_0049F9B0
{
    u8 unk0[0x5c];
    S_0049F9B0_5C* unk5C; // 5C
};

// 0x24 bytes, as far as is known
struct S_0049F9B0_5C
{
    u8 unk0[0x20];
    S_0049F9B0_5C_20* unk20; // 20
};

// 0x24 bytes, as far as is known
struct S_0049F9B0_5C_20
{
    u8 unk0[0x20];
    S_0049F9B0_5C_20_20* unk20; // 20
};

// 0x14 bytes, as far as is known
struct S_0049F9B0_5C_20_20_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_0049F9B0_5C_20_20
{
    S_0049F9B0_5C_20_20_0* unk0; // 0
};

// Nintendo's sead::TaskBase: a part of the program that the task manager prepares, runs and destroys.
// 0x6c bytes, as far as is known
class sead::TaskBase : public sead::IDisposer
{
public:
    TaskBase(sead::TaskConstructArg* a1, const char* a2); // 00109868
    ~TaskBase(); // 0049FAD8
    SEAD_RTTI_BASE(sead::TaskBase);
    virtual void pauseCalc(bool isPaused) = 0; // v10
    virtual void pauseDraw(bool isPaused) = 0; // v14
    virtual void pauseCalcRec(bool isPaused) = 0; // v18
    virtual s32 vf1C() = 0; // v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    virtual void prepare(); // 0049FA74 v28
    virtual void enterCommon(); // 0049F7D4 v2C
    virtual void enter(); // 0049FA6C v30
    virtual void exit(); // 0049FA68 v34
    virtual void onEvent(); // 0049FA70 v38
    virtual void attachCalcImpl() = 0; // v3C
    virtual void attachDrawImpl() = 0; // v40
    virtual void detachCalcImpl() = 0; // v44
    virtual void detachDrawImpl() = 0; // v48
    virtual s32 vf4C() = 0; // v4C
    virtual sead::MethodTreeNode* getMethodTreeNode(s32 methodType) = 0; // v50
    void attachMethod(s32 methodType, sead::MethodTreeNode* node); // 0049F9B0
    sead::MethodTreeMgr* getMethodTreeMgr(); // 00580850
    sead::Framework* getFramework(); // 00580844
    bool requestChange(sead::TaskCreateArg* arg); // 0049F8F0
    void adjustHeapAll(); // 0049F838
    void adjustHeap(s32 index); // 0049F734
    void adjustHeapImpl(s32 index, s32 margin); // 0049F9C8
    sead::TaskBase* createSiblingTask(sead::TaskCreateArg* arg); // 0049D4A0

    sead::TreeNode* mParentNode; // 10
    sead::TreeNode* mChildNode; // 14
    sead::TreeNode* mNextNode; // 18
    sead::TreeNode* mPrevNode; // 1C
    sead::TaskBase* mNodeObject; // 20
    sead::SafeString mName; // 24
    s32 mParameter; // 2C
    u8 unk30[0x4];
    sead::ListNode mListNode; // 34
    sead::TaskBase* mListObject; // 3C
    sead::ListImpl* mList; // 40
    sead::HeapArray mHeapArray; // 44
    sead::TaskMgr* mTaskMgr; // 5C
    u8 mState; // 60
    u8 mTag; // 61
    u8 unk62[0x2];
    u8 unk64; // 64
    u8 unk65[0x3];
    s32 unk68; // 68
};
