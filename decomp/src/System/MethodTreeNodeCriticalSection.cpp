#include "Library/TreeNodeDetachAll.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/MethodTreeNode.hpp"
#include "System/TaskBase.hpp"

void sead::MethodTreeNode::setCriticalSectionRec(sead::CriticalSection* criticalSection)
{
    sead::MethodTreeNode* self = this;
    for (;;) {
        sead::MethodTreeNode* methodTreeNode = self;
        self->mCriticalSection = criticalSection;
        sead::TreeNode* childNode = self->mChildNode;
        sead::CriticalSection* criticalSection2 = criticalSection;
        if (childNode) {
            sead::TaskBase* object = childNode->mObject;
            if (object) ((sead::MethodTreeNode*)object)->setCriticalSectionRec(criticalSection2);
        }
        sead::TreeNode* nextNode = methodTreeNode->mNextNode;
        if (!nextNode) break;
        self = (sead::MethodTreeNode*)nextNode->mObject;
        if (!self) break;
        criticalSection = criticalSection2;
    }
}
