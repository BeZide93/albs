#pragma once

#include "Actor/Npc/NpcFollowerCaughtStep.hpp"
#include "Actor/Npc/NpcFollowerStateBase.hpp"
#include "Actor/Object/AreaChangeDelegate.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Collision/Collider.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActionInfo;
class Actor;
class ActorParam;
class CameraEvent;
class CollisionShape;
class ContactInfo;
class Event;
class GroundProbe;
class HitAttr;
class HitInfo;
class NpcAnimEntry;
class NpcFollower;
class NpcModelInfo;
class NpcParam;
class PlayerMgr;
struct S_00120A64;
struct S_001B53B8_;
struct S_00392B7C_4;
struct S_00392B7C_8;
struct S_003AAE2C_;
struct S_0042A124;
struct S_NpcFollower_98C;
struct S_NpcFollower_998;
struct S_NpcFollower_9B0;
struct S_NpcFollower_9BC;
struct S_NpcFollower_9C8;
struct S_NpcFollower_9D4;
struct S_NpcFollower_9E0;
struct S_NpcFollower_9EC;
struct S_NpcFollower_9F8;
struct S_NpcFollower_A04;
struct S_NpcFollower_AA0;

// 0xc bytes, as far as is known
struct S_00120A64
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// What the player's action needs to know about the thing it is done with.
// 0x18 bytes, as far as is known
class ActionInfo
{
public:
    s32 mItemId; // 0
    s32 mActorHandle; // 4
    sead::Vector3f mPosition; // 8
    s32 mIndex; // 14
};

// 0x4 bytes, as far as is known
struct S_NpcFollower_AA0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001B53B8_
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_00392B7C_8
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00392B7C_4
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_003AAE2C_
{
    s32 unk0; // 0
};

// 0x34 bytes, as far as is known
struct S_0042A124
{
    u8 unk0[0x4];
    sead::Matrix34f unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_NpcFollower_9EC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_NpcFollower_9C8
{
    u8 unk0[0x4];
};

// Looks for ground around a position.
// 0x14 bytes, as far as is known
class GroundProbe
{
public:
    bool hasGroundAt(sead::Vector3f* offset, bool* isFixed); // 0011F714

    sead::Vector3f mPosition; // 0
    u8 unkC[0x4];
    PlayerMgr* mPlayerMgr; // 10
};

// 0x4 bytes, as far as is known
struct S_NpcFollower_9D4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_NpcFollower_998
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_NpcFollower_9BC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_NpcFollower_9B0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_NpcFollower_98C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_NpcFollower_A04
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_NpcFollower_9F8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_NpcFollower_9E0
{
    u8 unk0[0x4];
};

// The one who walks after the player through a dungeon, and can be caught, fall, fly in the wind and hold down a switch.
// 0xbf8 bytes
class NpcFollower : public NpcFollowerStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_Follow = 5,
        cState_Down = 6,
        cState_Fear = 7,
        cState_RideWind = 8,
        cState_Fall = 9,
        cState_Watch = 10,
        cState_Release = 11,
        cState_StairIn = 12,
    };

    SEAD_RTTI_OVERRIDE(NpcFollower, NpcFollowerStateBase);
    NpcFollower(ActorParam* param); // 00181EF0
    ~NpcFollower(); // 00182B4C
    virtual bool preCalc(); // 0017ED08 v18
    virtual void onEventCalc(Event* event); // 001816E8 v28
    virtual s32 getAction(ActionInfo* info); // 00524E28 v4C
    virtual s32 startAction(ActionInfo* info); // 0017E91C v50
    virtual bool updateTalkAction(s32 action); // 0017E9DC v54
    virtual void onSpeakStart(); // 00181B34 v64
    virtual void onTalkJoin(); // 00181B1C v70
    virtual void onTalkEnd(); // 001804D4 v74
    virtual void updateNpc(); // 0017F844 v90
    virtual void onRailEnd(); // 001817CC vA4
    bool checkHit(sead::Vector3f* correction, CollisionShape* shape, ContactDelegate* onContact, s32 layerMask, ContactDelegate* filter, HitAttr* hitAttr); // 0014FEBC
    bool onHit(ContactInfo* contact); // 0017E820
    void executeWatch(); // 0017E9EC
    void updateHit(); // 0017EBCC
    void executeRelease(); // 001805DC
    void executeStairIn(); // 00180600
    void updateCollision(); // 00180B48
    void exitWatch(s32 next); // 001810F0
    bool onAreaChange(Actor* area, s32 a2, s32 a3); // 001812E8
    void enterRelease(); // 00181474
    void enterStairIn(); // 001814D0
    bool startCaughtScene(); // 00181538
    bool onMoveContact(ContactInfo* contact); // 001818F8
    bool updateWait(bool looksAtPlayer); // 0060F438
    void enterWait(); // 0060F78C
    void executeWait(); // 0060FD34
    void enterWalk(); // 0060F82C
    void executeWalk(); // 0060FD44
    void enterEvent(); // 0060F9B4
    void executeEvent(); // 0060F0B8
    void enterEventEnd(); // 0060FBC8
    void executeEventEnd(); // 0060F6D4
    void exitEventEnd(s32 next); // 0060FBC4
    void enterHide(); // 0060F740
    void executeHide(); // 0060FD30
    void exitHide(s32 next); // 0060F718
    void enterFollow(); // 0018115C
    void executeFollow(); // 0017F020
    void exitFollow(s32 next); // 00181144
    void enterDown(); // 0018073C
    void executeDown(); // 00181B4C
    void enterFear(); // 00180910
    void executeFear(); // 00181EDC
    void enterRideWind(); // 00181684
    void executeRideWind(); // 0018096C
    void exitRideWind(s32 next); // 00181648
    void enterFall(); // 00180864
    void executeFall(); // 00181D5C
    void exitFall(s32 next); // 001806DC
    void enterWatch(); // 001810F4
    bool checkNearWarp(); // 00180F98
    void updateFollowTurn(); // 0017FF90
    void startWinded(sead::Vector3f* velocity); // 00181AD0

    Timer mTurnTimer; // 98C
    Timer mAnimTimer; // 998
    Timer mStateTimer; // 9A4
    Timer mCatchUpTimer; // 9B0
    Timer mEnemyTargetTimer; // 9BC
    Timer mTalkWaitTimer; // 9C8
    Timer mRideWindWaitTimer; // 9D4
    Timer mSafePositionTimer; // 9E0
    Timer mHitWaitTimer; // 9EC
    Timer mPushTimer; // 9F8
    Timer mPushWaitTimer; // A04
    FallMotion mFallMotion; // A10
    s32 unkA24; // A24
    sead::Vector3f mContactNormal; // A28
    sead::Vector3f mConveyorVelocity; // A34
    sead::Vector3f mStairPosition; // A40
    sead::Vector3f mPlayerEventPosition; // A4C
    sead::Vector3f mFallScale; // A58
    sead::Vector3f mModelScale; // A64
    sead::Vector3f mSafePosition; // A70
    sead::Vector3f mWindVelocity; // A7C
    sead::Vector3f mWarpPosition; // A88
    sead::Vector3f mEventPosition; // A94
    s32 mWatchStep; // AA0
    f32 unkAA4; // AA4
    f32 unkAA8; // AA8
    f32 mColliderHeight; // AAC
    sead::Vector3f mPushOffset; // AB0
    f32 mFollowSpeed; // ABC
    f32 mFollowSpeedMax; // AC0
    f32 unkAC4; // AC4
    u8 unkAC8[0x8];
    Collider unkAD0; // AD0
    Collider mPushCollider; // B34
    HitInfo* mHit; // B98
    s32 mSwitchStepId; // B9C
    s32 mCatcherId; // BA0
    ContactDelegate mHitDelegate; // BA4
    ContactDelegate mMoveDelegate; // BB4
    sead::Quatf mDownRotation; // BC4
    AreaChangeDelegate mAreaChangeDelegate; // BD4
    CameraEvent* mCaughtEvent; // BE4
    NpcFollowerCaughtStep mCaughtStep; // BE8
    bool mIsFollowing; // BEC
    bool mReturnsToStart; // BED
    bool mFollowsAfterTalk; // BEE
    bool mIsOnSafeGround; // BEF
    bool mIsNearWarp; // BF0
    bool mKeepsSafePosition; // BF1
    bool mNeedsRegistration; // BF2
    bool mIsAreaTalkRequested; // BF3
    bool mCanWalkAhead; // BF4
    bool mIgnoresHoles; // BF5
    u8 unkBF6[0x2];
};

bool isLineBlocked(sead::Vector3f* from, sead::Vector3f* to); // 00120A64

extern s32 cActorId_MojBeltConveyor;
extern s32 cActorId_MojWindS;
extern s32 cActorId_MojWindL;
extern s32 cActorId_MapDungeon;
extern s32 cActorId_MapFixed;
extern s32 cActorId_MapPartsFixed;
extern s32 cActorId_AreaWarpHole;
extern s32 cActorId_AreaWarpTile;
extern s32 cActorId_EnemyZazakku;
extern s32 cActorId_EnemyZazakkuRed;
extern s32 sNpcFollowerTurnMax;
extern NpcAnimEntry sNpcFollowerAnimTable[11];
extern NpcParam sNpcFollowerParam;
extern NpcModelInfo sNpcFollowerModelInfo;
extern sead::Vector3f* data_007A9258;
extern sead::Vector3f* data_007A925C;
