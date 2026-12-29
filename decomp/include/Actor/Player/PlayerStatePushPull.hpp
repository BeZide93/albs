#pragma once

#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerStateArg;
class PlayerStateChange;
class PullSwitchBase;
class PushPullActor;

// 0x88 bytes, as far as is known
class PlayerStatePushPull : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStatePushPull, PlayerState);
    PlayerStatePushPull(PlayerStateArg* arg); // 00379068
    ~PlayerStatePushPull(); // 0037909C
    virtual void enter(PlayerStateChange* change); // 003783F4 v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 003786B8 v14
    virtual void onDamage(); // 0037904C v20
    bool isPullStarting(); // 005594B8
    bool isPushStarting(); // 005594D0

    u8 unk64[0xc];
    s32 mActorId; // 70
    PushPullActor* mActor; // 74
    PullSwitchBase* mPullSwitch; // 78
    s32 mPushFrames; // 7C
    s32 mPullFrames; // 80
    bool mIsGrave; // 84
    u8 unk85[0x3];
};
