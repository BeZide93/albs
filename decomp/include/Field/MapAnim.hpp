#pragma once

#include "Types.hpp"

class ActorModel;
class AnimData;

// A material animation that several pieces of the map share, so that all of them show the same frame.
// 0x1c bytes, as far as is known
class MapAnim
{
public:
    MapAnim(); // 00371554
    void apply(ActorModel* model); // 006901E4

    AnimData* mAnim; // 0
    f32 mFrame; // 4
    f32 mPrevFrame; // 8
    f32 mSpeed; // C
    f32 mEndFrame; // 10
    s32 mLoopNum; // 14
    bool mIsLoop; // 18
    u8 unk19[0x3];
};
