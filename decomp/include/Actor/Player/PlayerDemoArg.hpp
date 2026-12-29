#pragma once

#include "Actor/Player/PlayerAnimId.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class StageEntrance;

// What the demo states are asked with (PlayerStateDemo); each takes what it needs of it.
// 0x20 bytes, as far as is known
class PlayerDemoArg
{
public:
    PlayerAnimId mAnim; // 0
    u8 mRail; // 2
    bool mIsRailReversed; // 3
    bool mHoldsSword; // 4
    bool mWarpsInStage; // 5
    u8 unk6[0x2];
    s32 mActorId; // 8
    StageEntrance* mDestination; // C
    sead::Vector3f mTargetPosition; // 10
    s32 mTargetAngle; // 1C
};
