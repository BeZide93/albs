#pragma once

#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Actor/Player/RailWalkAnim.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerStateArg;
class PlayerStateChange;
class RailWalker;

// What the player does while a talk runs: turns to the partner, plays the animations of the flowchart and walks along its rails (states 0x91 to 0x97).
// 0xac bytes, as far as is known
class PlayerStateTalk : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStateTalk, PlayerState);
    PlayerStateTalk(PlayerStateArg* arg); // 002DE8E4
    ~PlayerStateTalk(); // 002DE970
    virtual void enter(PlayerStateChange* change); // 002DD5B0 v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 002DDEFC v14
    void playAnim(PlayerAnimId anim); // 002DD4B0
    void updateLookAt(); // 002DD8F8
    void updateIdle(); // 002DDBA0
    void playRailAnim(f32 speed); // 002DDCE0
    void endTalk(); // 002DDB94
    void startRailAnims(PlayerAnimId anim, PlayerAnimId nextAnim); // 002DDEE8
    void keepItemOut(); // 002919CC

    u8 unk64[0xc];
    RailWalker* mRailWalker; // 70
    s32 mTargetId; // 74
    s32 mLookFrames; // 78
    sead::Vector3f mLookPosition; // 7C
    bool mIsTalkEnded; // 88
    bool mIsAfterGetDemo; // 89
    bool mIsFirstAnim; // 8A
    bool mPutsItemAway; // 8B
    PlayerAnimId mAnim; // 8C
    PlayerAnimId mNextAnim; // 8E
    s16 mReturnState; // 90
    u8 unk92[0x2];
    f32 mSpeed; // 94
    RailWalkAnim mRailWalkAnim; // 98
    u8 unk99[0x3];
    s32 mRailAnimStep; // 9C
    f32 mGivenSpeed; // A0
    f32 mRailHeight; // A4
    bool mFollowsRailHeight; // A8
    u8 unkA9[0x3];
};
