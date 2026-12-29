#pragma once

#include "Types.hpp"

class LightCommandBuffer;
class LightCommandRange;
class RecordedLight;

// One light of a set as the values of the light registers, in the view of the left and of the right eye.
// 0x20 bytes, as far as is known
class RecordedLight
{
public:
    RecordedLight(); // 003FA678

    u32 mLeftPositionXY; // 0
    u32 mRightPositionXY; // 4
    u16 mLeftPositionZ; // 8
    u16 mRightPositionZ; // A
    u32 mLeftSpotDirectionXY; // C
    u32 mRightSpotDirectionXY; // 10
    u32 mLeftSpotDirectionZ; // 14
    u32 mRightSpotDirectionZ; // 18
    bool mIsEnabled; // 1C
    bool mIsSpot; // 1D
    u8 unk1E[0x2];
};

// The recorded commands of all light sets, for both eyes, and where each set's commands lie.
// 0x20 bytes, as far as is known
class LightCommandBuffer
{
public:
    LightCommandBuffer(); // 003FA688

    LightCommandRange* mRanges; // 0
    s32 mRangeNum; // 4
    u32* mLeftCommands; // 8
    u32* mRightCommands; // C
    s32 mCommandSize; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    bool mIsRecorded; // 1C
    u8 unk1D[0x3];
};
