#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyHipLoopDelegate.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/HipLoopMaskState.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;
class EnemyHipLoop;
class EnemyJointModel;
class HitInfo;
struct S_001A5458;
struct S_001A5458_;
struct S_001A634C;
struct S_001A6788;
struct S_005283C8;
struct S_C_006CE630_8BC;
struct S_C_006CE630_8EC;

// 0x950 bytes, as far as is known
struct S_001A5458
{
    u8 unk0[0x3d0];
    s32 unk3D0; // 3D0
    s32 unk3D4; // 3D4
    s32 unk3D8; // 3D8
    u8 unk3DC[0x570];
    u16 unk94C; // 94C
    u8 unk94E[0x2];
};

// 0xc bytes, as far as is known
struct S_001A5458_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_C_006CE630_8BC
{
    u8 unk0[0x4];
};

// 0x950 bytes, as far as is known
struct S_001A634C
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0xc];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x4d4];
    u8 unk8C0; // 8C0
    u8 unk8C1[0x5b];
    sead::Vector3f unk91C; // 91C
    u8 unk928[0x20];
    s32 unk948; // 948
    u8 unk94C[0x3];
    u8 unk94F; // 94F
};

// 0xc bytes, as far as is known
struct S_005283C8
{
    f32 unk0; // 0
    u8 unk4[0x4];
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_C_006CE630_8EC
{
    u8 unk0[0x4];
};

// 0x2c bytes, as far as is known
struct S_001A6788
{
    u8 unk0[0x2a];
    u16 unk2A; // 2A
};

// Hardhat-like masked beetle: guards with the mask on its nose, which the hookshot pulls off.
// 0x954 bytes
class EnemyHipLoop : public EnemyBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Move = 1,
        cState_Search = 2,
        cState_PersonaShock = 3,
        cState_Reaction = 4,
        cState_Die = 5,
    };

    SEAD_RTTI_OVERRIDE(EnemyHipLoop, EnemyBase);
    EnemyHipLoop(ActorParam* param); // 001A6788
    ~EnemyHipLoop(); // 001A6E18
    virtual void calc(); // 001A61DC v1C
    virtual void postCalc(s32 result); // 001A56A0 v20
    virtual f32 getDamageRate(HitInfo* hit); // 001A5884 v54
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 001A5F84 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 001A5F4C v60
    void updateMask(); // 001A59B8
    void dropMask(); // 001A5E58
    bool isMaskHit(sead::Vector3f* position); // 005283C8
    void enterWait(); // 001A57D8
    void executeWait(); // 001A6730
    void enterMove(); // 001A5738
    void executeMove(); // 001A65D8
    void enterSearch(); // 001A5C4C
    void executeSearch(); // 001A5534
    void enterPersonaShock(); // 001A5F24
    void executePersonaShock(); // 001A5EEC
    void exitPersonaShock(s32 next); // 001A5F14
    void enterReaction(); // 001A5EE8
    void executeReaction(); // 001A584C
    void enterDie(); // 001A56C0
    void executeDie(); // 001A633C
    void updateSpeed(f32 targetSpeed); // 001A56C8
    bool findPlayer(); // 001A5D24
    bool onCollide(ContactInfo* contact); // 001A634C
    bool isWayBlocked(sead::Vector3f* target); // 001A5458

    StateMachine<EnemyHipLoop> mStateMachine; // 8BC
    Timer mStateTimer; // 8E0
    Timer mSearchTimer; // 8EC
    f32 mSpeed; // 8F8
    f32 mMaskAlpha; // 8FC
    EnemyJointModel* mMask; // 900
    HipLoopMaskState mMaskState; // 904
    u8 unk905[0x3];
    s32 mMaskHookShotId; // 908
    EnemyHipLoopDelegate mOwnCollisionDelegate; // 90C
    sead::Vector3f mHomePosition; // 91C
    sead::Vector3f mMaskPosition; // 928
    sead::Vector3f mMaskVelocity; // 934
    s32 mMaskAngleY; // 940
    s32 mMaskAngleX; // 944
    s32 mTargetAngle; // 948
    u16 mBlockedTimer; // 94C
    bool mHasGuarded; // 94E
    bool mHasTouchedWall; // 94F
    bool mAlwaysFindsPlayer; // 950
    u8 unk951[0x3];
};

extern s32 sEnemyHipLoopSearchTurnMin;
extern s32 sEnemyHipLoopSearchTurnMax;
extern s32 sEnemyHipLoopWallAngle;
extern s32 sEnemyHipLoopSightAngle;
