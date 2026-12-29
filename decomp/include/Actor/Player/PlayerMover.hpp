#pragma once

#include "Actor/Player/PlayerMoverDelegate.hpp"
#include "Actor/Player/PlayerMover_10.hpp"
#include "Actor/Player/WallContacts.hpp"
#include "Collision/ContactListenerDelegate.hpp"
#include "Collision/GroundContact.hpp"
#include "Collision/Material.hpp"
#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class AreaWallList;
class ContactInfo;
class ModelTexture;
class PlayerFresco;
class PlayerInput;
class PlayerModel;
class PlayerObject;
class PlayerWallInfo;
class WallTracer;

// Moves the player through the room: what the ground is, which walls are touched, and where the player last stood safely.
// 0x53c bytes
class PlayerMover : public sead::IDisposer, public PlayerMover_10
{
public:
    PlayerMover(PlayerObject* player); // 003441F0
    ~PlayerMover(); // 003446B0
    virtual bool onContact(ContactInfo* contact); // 003427F8 v08
    virtual bool onGroundContact(ContactInfo* contact); // 003417D8 v0C
    virtual bool onWaterContact(ContactInfo* contact); // 00342764 v10
    void addCarryMove(sead::Vector3f* move, s32* turn); // 003413E4
    void clearContacts(); // 003402A8
    static bool acceptContact(); // 003417D0
    static bool filterWall(void* owner, ContactInfo* contact); // 003418B8
    bool filterHeadOn(ContactInfo* contact); // 003427A0
    bool isBlocked(sead::Vector3f* position, bool isOutOfWall); // 003418E0
    bool updateSafePoint(sead::Vector3f* position, bool isReset, bool isForced); // 00341A34
    void updateFrescoAnim(); // 00341C30
    void slowDown(); // 0034122C
    bool isLineBlocked(sead::Vector3f* start, sead::Vector3f* end, bool isHeadOnOnly); // 003405D8
    SafePoint* findSafePoint(); // 003425C4
    void setFrescoVisible(bool isVisible); // 002D16D0
    void updateGroundAndSafePoint(); // 0034097C
    void resetSweepStart(); // 00341240
    void prepareStage(bool areItemModelsNew); // 00341290
    void applyGravity(); // 003426E4
    void update(bool ignoresCollision); // 00342C24
    bool isBelowFloatRoom(); // 005530A4
    void collide(bool usesListener, bool isMoved); // 00341D28
    void collideMerged(); // 003408B4
    void resetFrame(); // 00341328
    void slideAroundCorner(); // 00341458
    bool isOnGround(); // 00552FC0
    void setVelocity(sead::Vector3f* velocity); // 00341200
    f32 getGravity(); // 00553058
    void enterStage(); // 00340704
    void setStick(s32 angle, f32 power); // 003408A4
    bool getLedgeJumpAngle(s32* angle); // 005531F8
    bool isMovingIntoLedge(f32 rate); // 00552FDC
    void restoreOldSafePoint(); // 003406B8
    bool isDashStopped(); // 00553094

    ContactListenerDelegate mContactDelegate; // 14
    PlayerObject* mPlayer; // 24
    PlayerFresco* mFresco; // 28
    ModelTexture* mFrescoTexture; // 2C
    AreaWallList* mAreaWalls; // 30
    PlayerInput* mPlayerInput; // 34
    PlayerModel* mPlayerModel; // 38
    sead::Vector3f* mPosition; // 3C
    sead::Vector3f* mPrevPosition; // 40
    sead::Vector3f* mVelocity; // 44
    s32* mAngle; // 48
    PlayerWallInfo* mWallInfo; // 4C
    WallTracer* mWallTracer; // 50
    f32 unk54; // 54
    f32 mWallSteepness; // 58
    s32 mWallAngle; // 5C
    sead::Vector3f* mInput; // 60
    s32 mPlayerId; // 64
    SafePoint mSafePoint; // 68
    SafePoint mOldSafePoints[4]; // 90
    SafePoint mFallbackPoint; // 130
    f32 mGrip; // 158
    f32 mGravityRate; // 15C
    f32 mBodyCheckAhead; // 160
    bool mIsBodyCheck; // 164
    bool mTouchesCeiling; // 165
    bool mIsBodyCheckEnabled; // 166
    bool mHasExtraCheck; // 167
    bool mCountsAsOnGround; // 168
    bool mIsGoingUp; // 169
    bool mIsGoingDown; // 16A
    bool mTouchesHurtingWall; // 16B
    bool mIsOutOfWall; // 16C
    bool mIsHeadOnOnly; // 16D
    bool mIsCorrected; // 16E
    u8 unk16F[0x1];
    sead::Vector3f mHurtingWallNormal; // 170
    f32 mExtraCheckHeight; // 17C
    f32 mExtraCheckScale; // 180
    PlayerMoverDelegate mGroundDelegate; // 184
    PlayerMoverDelegate mAnyContactDelegate; // 194
    PlayerMoverDelegate mWallDelegate; // 1A4
    PlayerMoverDelegate mHeadOnDelegate; // 1B4
    PlayerMoverDelegate mWaterDelegate; // 1C4
    sead::Vector3f mHighestContact; // 1D4
    u8 unk1E0; // 1E0
    u8 unk1E1[0x3];
    s32 mFrescoAnimTimer; // 1E4
    sead::Vector3f mLineDirection; // 1E8
    s32 mTouchedIdNum; // 1F4
    s32 mTouchedIdMax; // 1F8
    s32* mTouchedIds; // 1FC
    s32 mTouchedIdBuffer[64]; // 200
    GroundContact mPrevGround; // 300
    GroundContact mGround; // 324
    WallContacts mWalls; // 348
    WallContacts mPrevWalls; // 400
    bool mTouchesValley; // 4B8
    bool mTouchesWall; // 4B9
    bool mTouchesGround; // 4BA
    u8 unk4BB[0x5];
    sead::Vector3f mLedgeNormal; // 4C0
    f32 mLedgeContact; // 4CC
    f32 mGripRate; // 4D0
    bool mIsCarried; // 4D4
    u8 unk4D5[0x3];
    sead::Vector3f mCarryMove; // 4D8
    sead::Vector3f mPrevCarryMove; // 4E4
    s32 mCarryTurn; // 4F0
    f32 mStickPower; // 4F4
    s32 mStickAngle; // 4F8
    f32 mSlipperyGripRate; // 4FC
    f32 mWaterGripRate; // 500
    sead::Vector3f mSweepStart; // 504
    sead::Vector3f mAddedVelocity; // 510
    sead::Vector3f mPushVelocity; // 51C
    bool mIsPushed; // 528
    bool mIsFlowing; // 529
    u8 unk52A[0x1];
    bool mIsJumping; // 52B
    bool mIgnoresMaterial; // 52C
    bool mIsRadiusSmall; // 52D
    bool mKeepsSideNormals; // 52E
    u8 unk52F[0x1];
    f32 mSpeedRate; // 530
    Material mSplashMaterial; // 534
    u8 unk535[0x3];
    s32 mIgnoredActorId; // 538
};
