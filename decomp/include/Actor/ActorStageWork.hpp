#pragma once

#include "Types.hpp"

// What actors of one stage share or keep for each other while the stage lasts.
// 0x18 bytes, as far as is known
class ActorStageWork
{
public:
    s32 mDegTailLife; // 0
    u32 mDeadRockNumMax; // 4
    s32 mMeganeLavaId; // 8
    s32 mMagicDarkId; // C
    s32 mEatingLikeLikeId; // 10
    bool mMovesNextGoroIwa; // 14
    u8 unk15[0x3];
};
