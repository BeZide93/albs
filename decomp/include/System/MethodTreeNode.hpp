#pragma once

#include "Library/DelegateBase.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class CriticalSection; }
namespace sead { class MethodTreeNode; }
namespace sead { class PauseEventDelegate; }
namespace sead { class TreeNode; }

// Nintendo's sead::MethodTreeNode: a function in the tree of what runs in a frame, with its children.
// 0x50 bytes, as far as is known
class sead::MethodTreeNode : public sead::IDisposer
{
public:
    MethodTreeNode() {}
    MethodTreeNode(sead::CriticalSection* criticalSection); // 001096AC
    ~MethodTreeNode(); // 00490CA8
    void detachAll(); // 00490C38
    void lock(); // 0010961C
    void unlock(); // 00109698
    void pushBackChild(sead::MethodTreeNode* child); // 00490A18
    void pushFrontChild(sead::MethodTreeNode* child); // 00490AB8
    void call(); // 00490B60
    void callRec(); // 00490BD8
    void setCriticalSectionRec(sead::CriticalSection* criticalSection); // 0057EA74

    u8 unk10[0x4];
    sead::TreeNode* mChildNode; // 14
    sead::TreeNode* mNextNode; // 18
    u8 unk1C[0x4];
    sead::MethodTreeNode* mNodeObject; // 20
    sead::SafeString mName; // 24
    sead::DelegateBase mDelegate; // 2C
    s32 mDelegateFunction[2]; // 34
    sead::CriticalSection* mCriticalSection; // 3C
    u8 unk40[0x4];
    s32 mPauseFlag; // 44
    sead::PauseEventDelegate* mPauseEventDelegate; // 48
    s32 unk4C; // 4C
};

inline sead::MethodTreeNode::~MethodTreeNode()
{
    detachAll();
}

extern u8 data_006F7830[];
