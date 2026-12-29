#include "Raw.hpp"
#include "Sound/VolumeNode.hpp"
#include "Sound/VolumeNodeTypes.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

VolumeNode::VolumeNode(u8 kind, f32 value)
{
    mValue = value;
    mTarget = value;
    mStep = 0.0f;
    mFrames = 0;
    unk14 = NULL;
    mKind = kind;
    mParent = NULL;
    mChildren.mStartEnd.mNext = &mChildren.mStartEnd;
    mChildren.mCount = 0;
    mChildren.mStartEnd.mPrev = &mChildren.mStartEnd;
    mListNode.mPrev = NULL;
    mChildrenOffset = 0x30;
    mListNode.mNext = NULL;
}

void VolumeNode::update()
{
    s32 frames = mFrames;
    if (frames != 0) {
        mFrames = frames - 1;
        if (frames == 1) {
            mValue = mTarget;
            mStep = 0.0f;
        } else {
            mValue -= mStep;
        }
        S_C_006F5784_14* s_C_006F5784_14 = unk14;
        if (s_C_006F5784_14) vcall<void>(s_C_006F5784_14, 0x0, mValue);
    }
    if (mChildren.mCount == 0) return;
    sead::ListNode* next = mChildren.mStartEnd.mNext;
    s32 childrenOffset = mChildrenOffset;
    for (;;) {
        VolumeNode* volumeNode = (VolumeNode*)((u8*)next + -childrenOffset);
        if ((u32)(s32)volumeNode == (u32)(s32)((u8*)this + -mChildrenOffset + 0x20)) break;
        volumeNode->VolumeNode::update();
        next = (sead::ListNode*)field<s32>(volumeNode, childrenOffset + 0x4);
    }
}
