#pragma once

#include "Types.hpp"

class Animator;
class H3dMaterialState;
class H3dMaterialStates;
struct S_004D1C40_540;

// The state of all materials of a model: its own, or one that models share.
// 0x8 bytes, as far as is known
class H3dMaterialStates
{
public:
    H3dMaterialStates(); // 0016DAC0

    H3dMaterialState* mStates; // 0
    s32 mNum; // 4
};

// 0x4 bytes, as far as is known
struct S_004D1C40_540
{
    Animator* unk0; // 0
};
