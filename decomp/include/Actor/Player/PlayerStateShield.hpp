#pragma once

#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerStateArg;
class PlayerStateChange;

// The player holds the shield up and can only turn to eight directions at its start.
// 0x64 bytes, as far as is known
class PlayerStateShield : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStateShield, PlayerState);
    PlayerStateShield(PlayerStateArg* arg); // 0034B1C0
    ~PlayerStateShield(); // 0034B1D8
    virtual void enter(PlayerStateChange* change); // 0034AFD0 v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 0034AFD4 v14
    virtual s32 getCameraTarget(sead::Vector3f* outPosition); // 005538D4 v24

};
