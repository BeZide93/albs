#include "System/MethodTreeNode.hpp"

#include "Library/TreeNodeDetachAll.hpp"
#include "Raw.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/TaskBase.hpp"
#include "Types.hpp"

extern u8 data_006A8AA8[];

sead::MethodTreeNode::MethodTreeNode(sead::CriticalSection* criticalSection)
{
    ((sead::TreeNode*)((u8*)this + 0x10))->clearLinks();
    mName.mStringTop = "";
    mNodeObject = this;
    mPauseFlag = 0;
    mCriticalSection = criticalSection;
    mPauseEventDelegate = NULL;
    unk4C = 0;
    if (&mDelegate) {
        mDelegate.mObject = NULL;
        copy<2>((void*)mDelegateFunction, (void*)data_006A8AA8);
        field<s32>(this, 0x2C) = (s32)data_006F7830;
    }
}

void sead::MethodTreeNode::detachAll()
{
    sead::CriticalSection* criticalSection = mCriticalSection;
    mCriticalSection = NULL;
    sead::TreeNode* childNode = mChildNode;
    if (childNode) {
        sead::TaskBase* object = childNode->mObject;
        if (object) ((sead::MethodTreeNode*)object)->setCriticalSectionRec(NULL);
    }
    sead::TreeNode* nextNode = mNextNode;
    sead::TreeNode* treeNode = nextNode;
    s32 v3 = 0;
    if ((u32)(s32)treeNode != (u32)v3) {
        sead::TaskBase* object2 = nextNode->mObject;
        treeNode = (sead::TreeNode*)object2;
        v3 = 0;
        if ((u32)(s32)treeNode != (u32)v3) ((sead::MethodTreeNode*)object2)->setCriticalSectionRec(NULL);
    }
    mCriticalSection = criticalSection;
    if (criticalSection) criticalSection->lock();
    ((sead::TreeNode*)((u8*)this + 0x10))->detachAll();
    sead::CriticalSection* criticalSection2 = mCriticalSection;
    if (criticalSection2) criticalSection2->unlock();
    mCriticalSection = NULL;
}
