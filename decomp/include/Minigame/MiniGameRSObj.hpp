#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "Minigame/MiniGameRSObjDelegate.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Collider;
class CollisionShape;
class ContactInfo;
class MiniGameRSObj;
struct S_MiniGameRSObj_40C;
struct S_MiniGameRSObj_440;
struct S_MiniGameRSObj_470;
class Shadow;

// 0x4 bytes, as far as is known
struct S_MiniGameRSObj_470
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MiniGameRSObj_440
{
    u8 unk0[0x4];
};

// 0x62 bytes, as far as is known
struct S_MiniGameRSObj_40C
{
    u8 unk0[0x61];
    u8 unk61; // 61
};

// The ball of Octoball Derby.
// 0x474 bytes
class MiniGameRSObj : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(MiniGameRSObj, Actor);
    MiniGameRSObj(ActorParam* param); // 0023C2D4
    ~MiniGameRSObj(); // 0023C4E4
    virtual void calc(); // 0023C010 v1C
    bool flyToTarget(); // 0023B764
    bool checkMapHit(sead::Vector3f* correction, f32 radius); // 0023B910
    void bounceOffMap(sead::Vector3f* correction); // 0023BA44
    void updateModel(); // 0023BC00
    void onMapContact(ContactInfo* contact); // 0023C1E8
    bool onBallContact(ContactInfo* contact); // 0023C260
    void disableCollision(); // 0023BC9C
    void bounce(sead::Vector3f* normal); // 0023C204
    bool hit(sead::Vector3f* playerPosition, sead::Vector2f* stick); // 0023BCAC

    Collider* mCollider; // 40C
    CollisionShape* mShape; // 410
    MiniGameRSObjDelegate mBallDelegate; // 414
    xlink::HandleELink mEffect; // 424
    ActorModel* mModel; // 42C
    Shadow* mShadow; // 430
    bool mIsHit; // 434
    bool mHasHitPot; // 435
    bool mHasBounced; // 436
    bool mIsFast; // 437
    s32 mTargetId; // 438
    s32 mHomingFrames; // 43C
    s32 mFrames; // 440
    s32 mAngleX; // 444
    s32 mAngleY; // 448
    s32 mSpinSpeedX; // 44C
    s32 mSpinSpeedY; // 450
    MiniGameRSObjDelegate mMapDelegate; // 454
    sead::Vector3f mContactNormal; // 464
    s32 mBounceNum; // 470
};

extern s32 cActorId_MiniGameRSMgr;
extern s32 sMiniGameRSObjSpinSpeedX;
extern s32 sMiniGameRSObjSpinSpeedY;
