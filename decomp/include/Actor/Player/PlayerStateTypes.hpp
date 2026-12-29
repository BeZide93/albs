#pragma once

#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ContactDelegate;
class Event;
class PlayerColliders;
class PlayerInput;
class PlayerModel;
class PlayerMover;
class PlayerObject;
class PlayerPathCheck;
class PlayerState;
class PlayerStateArg;
class PlayerStateChange;
class PlayerStateMgr;
class PlayerWallInfo;
struct S_C_006DD6C0_14;
struct S_C_006DD6C0_28;
struct S_C_006DD6C0_38;
struct S_C_006DD6C0_44;

// 0x4 bytes, as far as is known
struct S_C_006DD6C0_44
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_C_006DD6C0_38
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xb0 bytes, as far as is known
struct S_C_006DD6C0_14
{
    u8 unk0[0x8c];
    s32 unk8C; // 8C
    u8 unk90[0xc];
    s32 unk9C; // 9C
    u8 unkA0[0xc];
    s32 unkAC; // AC
};

// 0x400 bytes, as far as is known
struct S_C_006DD6C0_28
{
    u8 unk0[0x3d0];
    sead::Matrix34f unk3D0; // 3D0
};

// mNextState is -2 while no other state is asked for; what the next one needs to know follows it.
// 0x64 bytes, as far as is known
class PlayerState
{
public:
    SEAD_RTTI_BASE(PlayerState);
    PlayerState(PlayerStateArg* arg); // 002D5C70
    virtual ~PlayerState(); // 002D5D3C v08
    virtual void enter(PlayerStateChange* change); // 002D531C v10
    virtual void execute(PlayerStateId state, bool isInEvent) = 0; // v14
    virtual void onEventCalc(Event* event); // 002D5A34 v18
    virtual void onModelUpdate(); // 002D57F8 v1C
    virtual void onDamage(); // 002D5AD8 v20
    virtual s32 getCameraTarget(sead::Vector3f* outPosition); // 005467C0 v24
    void playMoveAnim(bool isUpperBodyBusy, PlayerAnimId anim, f32 speed); // 002D5350
    s32* changeState(PlayerStateId state); // 002D55D0
    bool checkFall(); // 002D55E8
    void moveByStick(f32 rate); // 002D56A8
    void playFootstep(s32 anim, f32 volume); // 002D57FC
    bool checkDrop(); // 002D5A38
    void restoreModelScale(); // 002D5AB0
    s32 getCarriedCameraTarget(s32 carriedId); // 0054682C
    void clearNextState(); // 002D5320
    bool isPathBlocked(PlayerPathCheck* check, s32* angle, f32 distance, f32 depth); // 005465D0
    bool hasLandingAhead(s32* angle, f32 distance, f32 depth); // 0054668C
    bool checkWallAhead(ContactDelegate* onContact, f32 distance); // 005464DC
    bool isBoyoyon(); // 00556F8C

    s16 mNextState; // 4
    u8 unk6[0x2];
    s32 mNextArg[8]; // 8
    PlayerObject* mPlayer; // 28
    PlayerStateMgr* mStateMgr; // 2C
    sead::Vector3f* mPosition; // 30
    sead::Vector3f* mVelocity; // 34
    sead::Vector3f* mMoveInput; // 38
    s32* mAngle; // 3C
    PlayerWallInfo* mWallInfo; // 40
    s32* mCarriedId; // 44
    PlayerInput* mInput; // 48
    PlayerModel* mModel; // 4C
    PlayerMover* mMover; // 50
    PlayerColliders* mColliders; // 54
    s32 mTargetAngle; // 58
    s32 mStickAngle; // 5C
    f32 mExtraSpeed; // 60
};
