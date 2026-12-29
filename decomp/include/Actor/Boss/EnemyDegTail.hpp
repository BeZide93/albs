#pragma once

#include "Actor/ActorHeap.hpp"
#include "Actor/Boss/EnemyDegTailBossEvent.hpp"
#include "Actor/Boss/EnemyDegTailDelegate.hpp"
#include "Actor/Boss/EnemyDegTailSegment.hpp"
#include "Actor/Boss/EnemyDegTailStates.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Animator;
class ContactInfo;
class HitAttr;
class HitInfo;

// The boss Moldorm (DegTail): a head and four tail segments that follow its trail; only the last segment can be hurt. States: 0 Event, 1 EventEnd, 2 Move, 3 Reaction, 4 Roll, 5 Stun, 6 Die.
// 0x1240 bytes
class EnemyDegTail : public EnemyBase
{
public:
    enum State {
        cState_Event = 0,
        cState_EventEnd = 1,
        cState_Move = 2,
        cState_Reaction = 3,
        cState_Roll = 4,
        cState_Stun = 5,
        cState_Die = 6,
    };

    SEAD_RTTI_OVERRIDE(EnemyDegTail, EnemyBase);
    EnemyDegTail(ActorParam* param); // 001A2054
    ~EnemyDegTail(); // 001A2B1C
    virtual void init(); // 0019FDC0 v14
    virtual void calc(); // 001A0A68 v1C
    virtual void postCalc(s32 result); // 004F68A8 v20
    virtual f32 getDamageRate(HitInfo* hit); // 001A053C v54
    void checkSegmentHits(); // 0019F698
    void updateSegments(); // 0019FDD8
    void updateDeathExplosions(); // 001A0564
    void stopReflectSounds(); // 004F997C
    void enterEvent(); // 001A04C0
    void executeEvent(); // 0019EBFC
    void enterEventEnd(); // 0036B6FC
    void executeEventEnd(); // 0019FB00
    void enterMove(); // 0019FB64
    void executeMove(); // 001A159C
    void enterReaction(); // 001A085C
    void executeReaction(); // 0019FD08
    void enterRoll(); // 0019FB94
    void executeRoll(); // 001A19B4
    void enterStun(); // 0019FBCC
    void executeStun(); // 001A1D30
    void enterDie(); // 0019ECF8
    void executeDie(); // 001A1364
    void startDie(); // 001A0A48
    bool onCollide(ContactInfo* contact); // 001A14D4
    bool onSegmentHit(ContactInfo* contact); // 0019F670
    bool onTailHit(ContactInfo* contact); // 001A0834
    void createSegments(); // 0019EF74
    void setBright(bool isBright); // 001A094C
    void playPartAnims(u8 anim); // 001A1040
    void updateSpeed(); // 001A13F8
    bool onSegmentCollide(ContactInfo* contact); // 0019ECF0

    ActorHeap mModelHeap; // 8BC
    ActorHeap mAnimHeap; // 8C0
    ActorHeap mMaterialAnimHeap; // 8C4
    EnemyDegTailBossEvent mBossEvent; // 8C8
    StateMachine<EnemyDegTail> mStateMachine; // 9D0
    EnemyDegTailDelegate mCollideDelegate; // 9F4
    bool mIgnoresCode6; // A04
    bool mTouchesCode6; // A05
    u8 unkA06[0x6];
    Animator* mEyeAnimator; // A0C
    EnemyDegTailSegment mSegments[4]; // A10
    s32 mLandingSegment; // B30
    EnemyDegTailTrailPoint mTrail[100]; // B34
    s32 mWallAngleSum; // 1174
    sead::Vector3f mSegmentPositions[4]; // 1178
    sead::Vector3f mEventPosition; // 11A8
    s32 mTrailIndex; // 11B4
    s32 mSavedTrailIndex; // 11B8
    u8 unk11BC[0x4];
    s32 mTurnSpeed; // 11C0
    s32 mTargetAngle; // 11C4
    s32 mSpeedLevel; // 11C8
    u8 unk11CC[0x8];
    Timer mTimer; // 11D4
    Timer mTurnTimer; // 11E0
    Timer mStunStateTimer; // 11EC
    Timer mShakeTimer; // 11F8
    Timer mExplosionTimer; // 1204
    f32 mSpacingRate; // 1210
    f32 mShakeSize; // 1214
    f32 mSpeed; // 1218
    u8 mWallContactNum; // 121C
    u8 mHitCooldown; // 121D
    u8 mPartAnim; // 121E
    s8 mExplodingSegment; // 121F
    bool mIsBright; // 1220
    bool mIsShortStun; // 1221
    bool mHasLanded; // 1222
    bool mHasEventFlag; // 1223
    bool mHasDeathFlag; // 1224
    bool mWaitsForFlag; // 1225
    bool mHasDeathEvent; // 1226
    u8 unk1227[0x1];
    HitAttr* mSegmentHitAttr; // 1228
    HitAttr* mTailHitAttr; // 122C
    xlink::HandleELink mDeathEffect; // 1230
    xlink::HandleELink mDeathEndEffect; // 1238
};
