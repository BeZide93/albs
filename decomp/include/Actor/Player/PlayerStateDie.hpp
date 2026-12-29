#pragma once

#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Math/Spring.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class PlayerStateArg;
class PlayerStateChange;
class PlayerStateDie;
struct S_002D41D4_4;

// 0x168 bytes, as far as is known
struct S_002D41D4_4
{
    u8 unk0[0x164];
    s32 unk164; // 164
};

// Link out of life: the darkness closes in on them, then a fairy brings them back or the game is over.
// 0xa0 bytes, as far as is known
class PlayerStateDie : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStateDie, PlayerState);
    PlayerStateDie(PlayerStateArg* arg); // 002DBAF4
    ~PlayerStateDie(); // 002DBB9C
    virtual void enter(PlayerStateChange* change); // 002DAE08 v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 002DB3E0 v14

    u8 unk64[0xc];
    u8 unk70; // 70
    u8 unk71; // 71
    u8 unk72[0x2];
    ActorModel* mStencilSphere; // 74
    ActorModel* mStencilPlane; // 78
    f32 mSphereScale; // 7C
    Timer mTimer; // 80
    Spring mAngleSpring; // 8C
    f32 mGoalAngle; // 94
    f32 mStartAngle; // 98
    s32 mStep; // 9C
};

f32 getPlayerDownFadeFrames(); // 00540A64

extern const char* sBgmNameGameOver;
