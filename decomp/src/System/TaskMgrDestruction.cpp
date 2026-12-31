#include "System/TaskMgrDestruction.hpp"

#include "Library/FaderTaskBase.hpp"
#include "Library/FaderTaskBaseTypes.hpp"
#include "Library/TreeNodeDetachAll.hpp"
#include "Raw.hpp"
#include "System/CalculateTaskTypes.hpp"
#include "System/Container.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/TaskBase.hpp"
#include "System/TaskMgr.hpp"
#include "Types.hpp"

bool sead::TaskMgr::requestChange(const sead::TaskCreateArg& arg)
{
    mCriticalSection.lock();
    sead::FaderTaskBase* fader = arg.mFader;
    sead::CalculateTask* calculateTask = (sead::CalculateTask*)field<s32>(&arg, 0x68);
    s32 v3 = field<s32>(calculateTask, 0x30);
    if (!fader) fader = mDefaultFader;
    if ((v3 & 1) != 0) {
        mCriticalSection.unlock();
        return false;
    }
    s32 v5 = fader->changeTask(calculateTask, (sead::TaskCreateArg*)&arg);
    mCriticalSection.unlock();
    return v5;
}

void sead::TaskMgr::afterCalc()
{
    calcDestruction();
}

void sead::TaskMgr::calcDestruction()
{
    mCalcNode.call();
    if (!mCriticalSection.tryLock()) return;
    sead::ListNode* next = mActiveList.mStartEnd.mNext;
    while ((s32)next != (s32)&mActiveList) {
        sead::TaskBase* taskBase = (sead::TaskBase*)field<s32>(next, 0x8);
        next = next->mNext;
        if ((field<s32>(taskBase, 0x30) & 2) != 0) {
            mCriticalSection.lock();
            s32 v6 = field<s32>(taskBase, 0x30);
            if ((v6 & 2) != 0 && (v6 & 4) != 0 && taskBase->mState == 4) {
                for (;;) {
                    sead::TreeNode* childNode = taskBase->mChildNode;
                    if (!childNode) break;
                    if (!isDestroyable(childNode->mObject)) goto L22;
                }
                mCriticalSection.unlock();
                changeTaskState(taskBase, 6);
                continue;
            }
        L22:;
            mCriticalSection.unlock();
        }
    }
    sead::ListNode* next2 = mDestroyableList.mStartEnd.mNext;
    while ((s32)next2 != (s32)&mDestroyableList) {
        sead::TaskBase* taskBase2 = (sead::TaskBase*)field<s32>(next2, 0x8);
        taskBase2->detachCalcImpl();
        taskBase2->detachDrawImpl();
        ((sead::TreeNode*)&taskBase2->mParentNode)->detachAll();
        doDestroyTask(taskBase2);
        next2 = mDestroyableList.mStartEnd.mNext;
    }
    mCriticalSection.unlock();
}
