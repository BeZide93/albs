#pragma once

#include "Raw.hpp"
#include "Types.hpp"

class NameTree;
class NameTreeNode;

// Finds the number of a name: each node says which bit of the name decides the way.
// 0x8 bytes, as far as is known
class NameTree
{
public:
    s32 find(const char* name, s32 length); // 00564ABC

    s32 mNum; // 0
    NameTreeNode* mNodes; // 4
};

// 0xc bytes, as far as is known
class NameTreeNode
{
public:
    u32 mBit; // 0
    u16 mLeft; // 4
    u16 mRight; // 6
    const char* mName; // 8
};
