#pragma once

#include "Collision/WallTracerCompare.hpp"
#include "Types.hpp"

// The polygons that touch the point where a step along the wall leaves the last one.
// 0x214 bytes, as far as is known
class WallCandidateArray
{
public:
    WallCandidateArray(); // 00688AB0

    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    WallCandidate* mFreeCandidates; // C
    WallCandidate* mWork; // 10
    WallCandidate mCandidates[32]; // 14
    void* mPtrWork[32]; // 194
};
