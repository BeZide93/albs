#pragma once

#include "Types.hpp"

// The next node is the one to look at when this one is out of view or was drawn whole; the last node names itself.
// 0x8 bytes, as far as is known
class H3dCullingNode
{
public:
    u8 mFirstChild; // 0
    u8 mSecondChild; // 1
    u8 mNext; // 2
    u8 mRun; // 3
    u8 mRunNum; // 4
    u8 unk5[0x3];
};
