#pragma once

#include "Camera/CameraController.hpp"
#include "Camera/FissureSide.hpp"
#include "Camera/FissureView.hpp"
#include "Camera/PlayerCameraDelegate.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class AreaChangeScene;
class CameraView;
class CollisionShape;
class ContactInfo;
class PlayerCameraInfo;
class SceneCameraParam;
class TagTowerCamera;
namespace sead { class BoundBox3f; }

// The camera of normal play. It looks at the player from a fixed slope, looks ahead where the player goes, and swings behind the wall's front while the player is a painting.
// 0x2d0 bytes, as far as is known
class PlayerCamera : public CameraController
{
public:
    SEAD_RTTI_OVERRIDE(PlayerCamera, CameraController);
    PlayerCamera(s32* id, bool usesAddedDistance); // 00351964
    virtual void end(); // 00351BEC v08
    virtual void calc(CameraView* view, PlayerCameraInfo* player); // 0034F96C v10
    virtual void resume(); // 0034F534 v14
    virtual void hold(); // 0034DEC8 v18
    virtual void release(); // 0034DED8 v1C
    virtual void startRoomScroll(sead::Vector3f* outAt, s32* outAngleY); // 0034F08C v20
    virtual f32 getDistance(); // 00554E74 v24
    virtual void setVsGanon(s16 index, sead::Vector3f* center, bool keepsWallView); // 0034E460 v28
    virtual void setGanonPosition(sead::Vector3f* position); // 0034F510 v2C
    virtual void setVsGanonAddDistance(f32 distance); // 0034F508 v30
    virtual void setTowerCamera(TagTowerCamera* towerCamera); // 0034E3E4 v34
    virtual bool onViewContact(ContactInfo* contact); // 0034F760 v38
    virtual bool isPushedBy(ContactInfo* contact); // 003516F4 v3C
    void reset(s32 angleY); // 0034CC9C
    void calcAngleY(PlayerCameraInfo* player, sead::Vector3f* at); // 0034CE10
    bool startMode(CameraView* view, PlayerCameraInfo* player); // 0034D780
    void findFixedCamera(sead::Vector3f* playerPosition, s32 wallAngle); // 0034DC88
    void calcPosition(CameraView* view, PlayerCameraInfo* player, bool isModeChanged, f32 distance, bool isAtOnce); // 0034DF14
    void calcWallEntry(CameraView* view, PlayerCameraInfo* player, bool isModeChanged, f32 distance, f32 rate, f32 minStep, f32 maxStep, bool isAtOnce); // 0034E038
    void toggleWallMode(); // 0034E344
    void keepInsideRoomEdge(CameraView* view, PlayerCameraInfo* player); // 0034E4B0
    f32 calcCircumcircle(sead::Vector3f* outCenter, sead::Vector3f* a, sead::Vector3f* b, sead::Vector3f* c); // 0034EE0C
    void applyRoomLimit(sead::Vector3f* at, sead::Vector3f* playerPosition, sead::Vector3f* base, f32 distance); // 003517A4
    s32 getAddAngleX(bool isBlended); // 00553E4C
    s32 calcEdgeOffset(sead::Vector3f* outOffset, sead::BoundBox3f* area, sead::Vector3f* position, sead::Vector3f* sideDirection, sead::Vector3f* direction, CollisionShape* plane, s32 side); // 00553EC4
    f32 calcWallViewAngle(bool turnsToWall, PlayerCameraInfo* player, f32 rate); // 00554804
    f32 getAddDistance(bool isBlended); // 005548EC
    s32 getWallAngle(PlayerCameraInfo* player); // 005549BC
    AreaChangeScene* findAreaChange(sead::Vector3f* position, bool leadsHere); // 00554A2C
    bool calcWallPosition(CameraView* view, PlayerCameraInfo* player, bool isTest, f32 distance); // 0066FA50
    bool calcWallPositionAtOnce(CameraView* view, PlayerCameraInfo* player, bool isTest, f32 distance); // 00670D14
    void addFocus(sead::Vector3f* position, s32 priority); // 0034D718
    void addFocusInDistance(sead::Vector3f* position, s32 priority, f32 maxDistance); // 0034D74C
    s32 calcWallAngleX(); // 0034EFB0
    void start(CameraView* view, s32 angleY, PlayerCameraInfo* player); // 0034F5B8
    f32 getWallFovy(); // 0055497C
    f32 getWallDistance(); // 00554D80

    bool mIsWallMode; // 20
    bool mIsModeChanged; // 21
    bool mIsJustStarted; // 22
    u8 unk23[0x1];
    f32 mAtHeight; // 24
    s32 mStartAngleY; // 28
    s32 mCurrentAngleX; // 2C
    s32 mTargetAngleX; // 30
    s32 mCurrentAngleY; // 34
    s32 mTargetAngleY; // 38
    s32 unk3C; // 3C
    s32 mWallAngleOffsetY; // 40
    PlayerCameraOffset mOffset; // 44
    SceneCameraParam* mParam; // 90
    SceneCameraParam* mWallParam; // 94
    PlayerCameraZoom mZoom; // 98
    CameraFocus mFocus; // B8
    CameraFocus mLookAroundFocus; // DC
    f32 unk100; // 100
    f32 mFloorHeight; // 104
    f32 mFollowRate; // 108
    f32 mResumeFollowRate; // 10C
    s32 mAddDistanceFrames; // 110
    f32 mStartAddDistance; // 114
    f32 mAddDistance; // 118
    f32 mCurrentAddDistance; // 11C
    f32 mAddDistanceDuration; // 120
    s32 mStartAddAngleX; // 124
    s32 mAddAngleX; // 128
    s32 mCurrentAddAngleX; // 12C
    bool mStopsAtFirstContact; // 130
    bool mIsFirstWallCalc; // 131
    bool mIsHeightFixed; // 132
    bool mUsesAddedDistance; // 133
    bool mIsFirstCalcDone; // 134
    bool mTurnsSlowly; // 135
    bool mIsFixedCameraChanged; // 136
    bool mHasFixedPosition; // 137
    bool mHasReachedFixedDistance; // 138
    bool mHasFixedAngle; // 139
    u8 unk13A[0x2];
    s32 mFixedAngleX; // 13C
    f32 mFixedDistance; // 140
    s32 mFixedCameraId; // 144
    bool mIsFixedCameraOnActor; // 148
    u8 unk149[0x3];
    sead::Vector3f mFixedCameraActorPosition; // 14C
    sead::Vector3f mFixedPosition; // 158
    bool mIsEnteringWall; // 164
    bool mIsEdgeResetNeeded; // 165
    bool mHadNoEdgeSide; // 166
    bool mFollowsEdgeAtOnce; // 167
    s32 unk168; // 168
    f32 unk16C; // 16C
    s32 unk170; // 170
    s32 mWallAngleX; // 174
    bool mIsFirstEntryFrame; // 178
    bool mIsEntryTurnPositive; // 179
    bool mIsEntryTurnDone; // 17A
    s8 mEdgeFrames; // 17B
    s8 mKeepInViewFrames; // 17C
    u8 unk17D[0x3];
    s32 mAngleXStart; // 180
    f32 mAngleXStartFrame; // 184
    f32 mAngleXEndFrame; // 188
    s32 mAngleXStartSpeed; // 18C
    s32 mAngleXSpeed; // 190
    f32 mAngleXFrame; // 194
    sead::Vector3f mRoomLimitOffset; // 198
    sead::Vector3f mWallEntryPosition; // 1A4
    sead::Vector3f mScreenEdgeOffset; // 1B0
    f32 mDistance; // 1BC
    f32 mWallDistance; // 1C0
    f32 mWallAtHeight; // 1C4
    f32 mWallFovy; // 1C8
    sead::Vector3f mCollisionPush; // 1CC
    PlayerCameraDelegate mViewContactDelegate; // 1D8
    PlayerCameraDelegate mPushFilterDelegate; // 1E8
    sead::Vector3f mViewDirection; // 1F8
    sead::Vector3f mViewLineStart; // 204
    sead::Vector3f mNearestContact; // 210
    f32 mNearestContactDistanceSq; // 21C
    bool mIsCheckingSides; // 220
    u8 unk221[0x3];
    s32 mUraOmoteOutAngleY; // 224
    s16 mUraOmoteOutFrames; // 228
    FissureView mFissureView; // 22A
    u8 mFissureFrames; // 22B
    bool mIsHeld; // 22C
    bool mIsHoldRequested; // 22D
    u8 mReleaseFrames; // 22E
    u8 unk22F[0x1];
    sead::Vector3f mHeldPosition; // 230
    sead::Vector3f mTowerPosition; // 23C
    bool mHasTowerPosition; // 248
    u8 unk249; // 249
    bool mIsAtFixedHeight; // 24A
    u8 unk24B[0x1];
    f32 mTowerDistance; // 24C
    bool mTurnsAroundTower; // 250
    u8 unk251[0x3];
    f32 mTowerRadiusRate; // 254
    s32 mTowerAngle; // 258
    f32 mTowerTurnRate; // 25C
    s32 unk260; // 260
    TagTowerCamera* mTowerCamera; // 264
    s16 unk268; // 268
    u8 mEdgeSide; // 26A
    u8 unk26B[0x1];
    sead::Vector3f mEdgePosition; // 26C
    sead::Vector3f mEdgeAt; // 278
    sead::Vector3f mEdgeNormal; // 284
    sead::Vector3f mLookAroundOffset; // 290
    FissureSide mFissureSide; // 29C
    FissureSide mLastFissureSide; // 29D
    s16 mVsGanonIndex; // 29E
    bool mKeepsWallView; // 2A0
    bool mIsWallViewKept; // 2A1
    u8 unk2A2[0x2];
    sead::Vector3f mVsGanonCenter; // 2A4
    s32 mVsGanonTargetAngleY; // 2B0
    s32 mVsGanonAngleY; // 2B4
    bool mHasGanonPosition; // 2B8
    u8 unk2B9[0x3];
    sead::Vector3f mGanonPosition; // 2BC
    f32 mVsGanonAddDistance; // 2C8
    f32 mLookAroundLength; // 2CC
};
