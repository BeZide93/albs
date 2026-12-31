#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

struct S_C_006F5784_14;

// A fader in a tree, whose value can be put together with those of its parent and children.
// 0x38 bytes, as far as is known
class VolumeNode
{
public:
    VolumeNode(u8 kind, f32 value); // 0010B7D8
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void update(); // 0048F288 v08
    f32 getValue(s32 operation); // 0057E558
    void addChild(VolumeNode* child); // 0010B7A4

    f32 mValue; // 4
    f32 mTarget; // 8
    f32 mStep; // C
    s32 mFrames; // 10
    S_C_006F5784_14* unk14; // 14
    u8 mKind; // 18
    u8 unk19[0x3];
    VolumeNode* mParent; // 1C
    sead::ListImpl mChildren; // 20
    s32 mChildrenOffset; // 2C
    sead::ListNode mListNode; // 30
};
