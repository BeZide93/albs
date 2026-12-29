#pragma once

#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerPart;
class PlayerStateArg;
class PlayerStateChange;

// The states of the player with the hookshot: aiming, shooting, flying along the chain, hitting the wall, and pulling a switch.
// 0x84 bytes, as far as is known
class PlayerStateHookShot : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStateHookShot, PlayerState);
    PlayerStateHookShot(PlayerStateArg* arg); // 003782D4
    ~PlayerStateHookShot(); // 00378318
    virtual void enter(PlayerStateChange* change); // 003773F8 v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 003778BC v14
    virtual void onDamage(); // 0037823C v20
    virtual s32 getCameraTarget(sead::Vector3f* outPosition); // 00559304 v24
    void onHookShotEnd(sead::Vector3f* position, s32 material, s32 code); // 003776F8
    void moveByHookShot(sead::Vector3f* move); // 00377820
    bool isLettingGo(); // 00559328
    bool isPullDone(); // 005593E4
    s32 getHeldActorId(); // 00559268
    bool isPullStarting(); // 005593EC

    u8 unk64[0xc];
    PlayerPart* mHookShot; // 70
    s32 mSwitchId; // 74
    s32 mPullFrames; // 78
    bool mIsLettingGo; // 7C
    bool mIsPullDone; // 7D
    bool mHasHookShotEnded; // 7E
    bool mSwitchMoves; // 7F
    s32 mHookShotId; // 80
};
