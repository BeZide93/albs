#pragma once

#include "Actor/Enemy/BlockedDirections.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerObject;
class PlayerStateArg;
class PlayerStateChange;
class PlayerStateMgr;
class PlayerStateRS;

// 0x8 bytes, as far as is known
class PlayerStateArg
{
public:
    PlayerObject* mPlayer; // 0
    PlayerStateMgr* mStateMgr; // 4
};

// The player bats in Octoball Derby.
// 0x80 bytes, as far as is known
class PlayerStateRS : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStateRS, PlayerState);
    PlayerStateRS(PlayerStateArg* arg); // 002567B0
    ~PlayerStateRS(); // 002567E4
    virtual void enter(PlayerStateChange* change); // 00255E6C v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 00256034 v14
    virtual s32 getCameraTarget(sead::Vector3f* outPosition); // 00537C98 v24

    u8 unk64[0xc];
    s32 mAngleOffset; // 70
    s32 unk74; // 74
    SpringAngle mChestAngle; // 78
};

extern s32 sMiniGameRSObjAnglePerFrame;
extern s32 sMiniGameRSObjBaseAngle;
extern s32 sMiniGameRSObjFastAnglePerFrame;
