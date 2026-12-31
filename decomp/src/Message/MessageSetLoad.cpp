#include "Message/MessageSetLoad.hpp"

#include "Actor/Npc/NpcFortuneBase.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/DeleteArray.hpp"
#include "Heap/Heap.hpp"
#include "Library/MessageStudio.hpp"
#include "Library/TreeNodeDetachAll.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/MethodTreeMgrCtrStereo.hpp"
#include "System/MethodTreeNode.hpp"
#include "System/TaskBase.hpp"
#include "Types.hpp"

extern sead::Heap* sMessageSetHeap;

void freeMessageProjectMemory(void* memory)
{
    deleteArray(memory);
}

void* allocateMessageProjectMemory(s32 size)
{
    return operator new[](size, sMessageProjectHeap, 4);
}

bool MessageSet::load(void* data, sead::Heap* heap)
{
    sMessageSetHeap = heap;
    LMS_SetMemFuncs((void*)&allocateMessageSetMemory, (void*)&freeMessageSetMemory);
    LMS_Message* lMS_Message = LMS_InitMessage(data);
    mMessage = lMS_Message;
    s32 textNum = LMS_GetTextNum(lMS_Message);
    if (textNum >= 0) {
        mTextNum = textNum;
    } else {
        LMS_CloseMessage(mMessage);
        mMessage = NULL;
        mTextNum = 0;
    }
    LMS_SetMemFuncs(NULL, NULL);
    sMessageSetHeap = NULL;
    return (textNum >> 0x1F) + 1;
}

void freeMessageSetMemory(void* memory)
{
    deleteArray(memory);
}

void* allocateMessageSetMemory(s32 size)
{
    return operator new[](size, sMessageSetHeap, 4);
}

void sead::MethodTreeNode::pushBackChild(sead::MethodTreeNode* child)
{
    sead::CriticalSection* criticalSection = mCriticalSection;
    if (criticalSection) criticalSection->lock();
    ((sead::TreeNode*)((u8*)child + 0x10))->detachSubTree();
    child->mCriticalSection = mCriticalSection;
    sead::TreeNode* childNode = child->mChildNode;
    if (childNode) {
        sead::TaskBase* object = childNode->mObject;
        if (object) {
            sead::CriticalSection* criticalSection2 = mCriticalSection;
            object->mListObject = (sead::TaskBase*)criticalSection2;
            sead::TreeNode* childNode2 = object->mChildNode;
            if (childNode2) {
                sead::TaskBase* object2 = childNode2->mObject;
                if (object2) ((sead::MethodTreeNode*)object2)->setCriticalSectionRec(criticalSection2);
            }
            sead::TreeNode* nextNode = object->mNextNode;
            if (nextNode) {
                sead::TaskBase* object3 = nextNode->mObject;
                if (object3) ((sead::MethodTreeNode*)object3)->setCriticalSectionRec(criticalSection2);
            }
        }
    }
    ((sead::TreeNode*)((u8*)this + 0x10))->pushBackChild(child ? (sead::TreeNode*)((u8*)child + 0x10) : NULL);
    sead::CriticalSection* criticalSection3 = mCriticalSection;
    if (!criticalSection3) return;
    criticalSection3->unlock();
}

void sead::MethodTreeNode::pushFrontChild(sead::MethodTreeNode* child)
{
    sead::CriticalSection* criticalSection = mCriticalSection;
    if (criticalSection) criticalSection->lock();
    ((sead::TreeNode*)((u8*)child + 0x10))->detachSubTree();
    child->mCriticalSection = mCriticalSection;
    sead::TreeNode* childNode = child->mChildNode;
    if (childNode) {
        sead::TaskBase* object = childNode->mObject;
        if (object) {
            sead::CriticalSection* criticalSection2 = mCriticalSection;
            object->mListObject = (sead::TaskBase*)criticalSection2;
            sead::TreeNode* childNode2 = object->mChildNode;
            if (childNode2) {
                sead::TaskBase* object2 = childNode2->mObject;
                if (object2) ((sead::MethodTreeNode*)object2)->setCriticalSectionRec(criticalSection2);
            }
            sead::TreeNode* nextNode = object->mNextNode;
            if (nextNode) {
                sead::TaskBase* object3 = nextNode->mObject;
                if (object3) ((sead::MethodTreeNode*)object3)->setCriticalSectionRec(criticalSection2);
            }
        }
    }
    ((sead::TreeNode*)((u8*)this + 0x10))->pushFrontChild(child ? (sead::TreeNode*)((u8*)child + 0x10) : NULL);
    sead::CriticalSection* criticalSection3 = mCriticalSection;
    if (!criticalSection3) return;
    criticalSection3->unlock();
}

void sead::MethodTreeMgrCtrStereo::drawRight()
{
    mRightRootDrawNode.call();
}

void sead::MethodTreeNode::call()
{
    sead::CriticalSection* criticalSection = mCriticalSection;
    if (criticalSection) criticalSection->lock();
    if ((mPauseFlag & 1) == 0) mDelegate.invoke();
    sead::TreeNode* childNode = mChildNode;
    if (childNode) {
        s32 pauseFlag = mPauseFlag;
        if (pauseFlag << 0x1E >= 0) {
            do {
                ((sead::MethodTreeNode*)childNode->mObject)->callRec();
                childNode = childNode->mObject->mNextNode;
            } while (childNode);
        }
    }
    sead::CriticalSection* criticalSection2 = mCriticalSection;
    if (!criticalSection2) return;
    criticalSection2->unlock();
}

void sead::MethodTreeNode::callRec()
{
    if ((mPauseFlag & 1) == 0) mDelegate.invoke();
    sead::TreeNode* childNode = mChildNode;
    if (childNode) {
        s32 pauseFlag = mPauseFlag;
        if (pauseFlag << 0x1E >= 0) {
            do {
                ((sead::MethodTreeNode*)childNode->mObject)->callRec();
                childNode = childNode->mObject->mNextNode;
            } while (childNode);
        }
    }
}
