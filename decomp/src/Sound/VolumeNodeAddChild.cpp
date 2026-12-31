#include "Sound/VolumeNodeAddChild.hpp"

#include "Sound/VolumeNode.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void VolumeNode::addChild(VolumeNode* child)
{
    mChildren.mStartEnd.insertFront((sead::ListNode*)((u8*)child + mChildrenOffset));
    mChildren.mCount++;
    child->mParent = this;
}
