#pragma once

#include "Actor/Actor.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerFrescoJointCallback.hpp"
#include "Actor/Player/PlayerItemsHasBottle.hpp"
#include "Actor/Player/PlayerStateMove.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/RailWalker.hpp"
#include "Math/Matrix.hpp"
#include "Math/Spring.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class AreaWallList;
class CollisionBody;
class CollisionBodyListNode;
class ContactInfo;
class Event;
class EventMgr;
class FissureModel;
class Life;
class MapMgr;
class ModelResource;
class ModelTexture;
class PlayerAnim;
class PlayerCameraInfo;
class PlayerCameraTarget;
class PlayerColliders;
class PlayerFresco;
class PlayerFrescoModel;
class PlayerInput;
class PlayerItemSlot;
class PlayerMagic;
class PlayerModel;
class PlayerModelEffect;
class PlayerModelResources;
class PlayerMover;
class PlayerObject;
class PlayerObjectMgr;
class PlayerPart;
class PlayerSaveData;
class PlayerStateInfo;
class PlayerStateMgr;
class PlayerTalker;
struct S_00149D98_28;
struct S_00169A40_F8;
struct S_0016A2A4_0;
struct S_001DDA48_;
struct S_001E9098_10;
struct S_001E9098_20;
struct S_001E9098_28;
struct S_0028F968;
struct S_0028FE68;
struct S_0028FE68__0_10;
struct S_0028FE68__0_10_5F8;
struct S_0028FE68__10;
struct S_0028FE68__C;
struct S_002927A0_14;
struct S_002927A0_18;
struct S_00293388_168;
struct S_002D175C_8;
struct S_002D18BC_0;
struct S_002D18BC_0_604;
struct S_002D18BC_8;
struct S_002D18BC_8_20;
struct S_002D18BC_F8;
struct S_002D28D0_;
struct S_002D2C80_0;
struct S_002D2C80_10;
struct S_002D2C80__0;
struct S_002D2C80__0_24;
struct S_002D4434_0;
struct S_002D4C30_18;
struct S_002D4C30_18_0;
struct S_002D4C30_18_0_DC;
struct S_003405D8_24;
struct S_003405D8_3C;
struct S_003405D8_44;
struct S_003405D8_48;
struct S_0034097C_1FC;
struct S_0034097C_24;
struct S_0034097C_3C;
struct S_0034097C_40;
struct S_0034097C_44;
struct S_0034097C_60;
struct S_00342C24_3C;
struct S_00342C24_44;
struct S_00342C24_48;
struct S_00342C24_60;
struct S_00409250;
struct S_004A7620_BF44;
struct S_004A8930;
struct S_004D0268;
struct S_0053ECEC_10;
struct S_0053F758_48;
struct S_0053F758_48_0;
struct S_0053F98C_48;
struct S_0053FC7C_48;
struct S_0054D04C;
struct S_0054D04C_;
struct S_005530A4_4C;
struct S_00556F8C;
struct S_00556F8C_2C;
struct S_PlayerObject_610_18;
struct S_PlayerObject_610_18_0;
class Shadow;
class StageEntrance;
class StageMgr;
class WallTraceArg;
class WallTracer;
class WallTracerWork;
namespace sead { class Color4u8; }
namespace sead { class Heap; }

// In quarters of a heart, at most 20 hearts; four pieces make another heart.
// 0x3 bytes, as far as is known
class Life
{
public:
    Life(); // 00149D2C
    void addMax(s32 num, s32 a2, bool heals); // 00149B68
    void add(s32 num); // 00149BD4
    void save(PlayerSaveData* out); // 00149C08
    void load(PlayerSaveData* data); // 00149C2C
    void addPiece(bool heals); // 00149CA4

    u8 mLife; // 0
    u8 mLifeMax; // 1
    u8 mPieceNum; // 2
};

// 0x14 bytes, as far as is known
struct S_00149D98_28
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x6 bytes, as far as is known
struct S_0016A2A4_0
{
    u8 unk0[0x5];
    u8 unk5; // 5
};

// The player's part of a save file.
// 0x1a0 bytes
class PlayerSaveData
{
public:
    u8 mLife; // 0
    u8 mLifeMax; // 1
    u8 mHeartPieceNum; // 2
    u8 mBottleContents[5]; // 3
    u8 mItemLevels[45]; // 8
    u8 unk35[0x53];
    u8 mCourseSmallKeyNums[32]; // 88
    u8 mCourseBossKeyNums[32]; // A8
    s8 mButtonItems[3]; // C8
    u8 mLiverBlueNum; // CB
    u8 mLiverPurpleNum; // CC
    u8 mLiverYellowNum; // CD
    u16 mRupeeNum; // CE
    u8 mKinStaTotal; // D0
    u8 mKinStaNum; // D1
    u16 mFairyRupeeNum; // D2
    s32 mGameOverNum; // D4
    s32 mRupeeTotal; // D8
    u8 unkDC[0xC4];
};

// 0x2c bytes, as far as is known
struct S_001DDA48_
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u8 unk18[0x10];
    s32 unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_001E9098_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E9098_20
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00169A40_F8
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_0028F968
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x4];
};

// mShadowRate: 0 puts the shadow under the middle of the body (lying in bed), 1 under the feet.
// 0x24 bytes, as far as is known
class PlayerModelEffect
{
public:
    void update(); // 0028FE68

    PlayerStateMgr* mStateMgr; // 0
    Spring mSpring; // 4
    s32 mSwordBeamWait; // C
    s32 mFrames; // 10
    f32 mOffsetY; // 14
    bool mIsInvincible; // 18
    u8 unk19[0x3];
    f32 mShadowRate; // 1C
    f32 mShadowRateGoal; // 20
};

// 0x4 bytes, as far as is known
struct S_0028FE68__C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0028FE68__10
{
    u8 unk0[0x4];
};

// 0x604 bytes, as far as is known
struct S_0028FE68__0_10
{
    u8 unk0[0x5f8];
    S_0028FE68__0_10_5F8* unk5F8; // 5F8
    u8 unk5FC[0x4];
    PlayerModel* unk600; // 600
};

// 0x3a bytes, as far as is known
struct S_0028FE68__0_10_5F8
{
    u8 unk0[0x39];
    u8 unk39; // 39
};

// 0x608 bytes, as far as is known
struct S_002D18BC_0
{
    u8 unk0[0x368];
    sead::Vector3f unk368; // 368
    u8 unk374[0x5c];
    sead::Vector3f unk3D0; // 3D0
    f32 unk3DC; // 3DC
    u8 unk3E0[0x4];
    f32 unk3E4; // 3E4
    u8 unk3E8[0x1c4];
    u8 unk5AC; // 5AC
    u8 unk5AD[0x57];
    S_002D18BC_0_604* unk604; // 604
};

// 0x4f0 bytes, as far as is known
struct S_002D18BC_0_604
{
    u8 unk0[0x4e4];
    sead::Vector3f unk4E4; // 4E4
};

// 0x24 bytes, as far as is known
struct S_002D18BC_8
{
    u8 unk0[0x20];
    S_002D18BC_8_20* unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_002D18BC_F8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002D28D0_
{
    s32 unk0; // 0
};

// 0x28 bytes, as far as is known
class PlayerFrescoModel
{
public:
    ActorModel* mModel; // 0
    Animator* mBodyAnimator; // 4
    Animator* mLineAnimator; // 8
    Animator* mFaceAnimator; // C
    s32 mHintGlassesMesh; // 10
    s32 mRingMesh; // 14
    s32 mFlippedRingMesh; // 18
    s32 mKandelaarMesh; // 1C
    s32 mKandelaarBone; // 20
    s32 mBowBone; // 24
};

// 0x618 bytes, as far as is known
struct S_002D2C80_0
{
    u8 unk0[0x3e8];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x228];
    PlayerStateMgr* unk614; // 614
};

// 0x170 bytes, as far as is known
struct S_002D2C80__0
{
    u8 unk0[0x24];
    S_002D2C80__0_24* unk24; // 24
    u8 unk28[0x144];
    s32 unk16C; // 16C
};

// 0x10 bytes, as far as is known
struct S_002D2C80__0_24
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// Where the player stands, how they are turned and where they want to go, for looking for a wall to merge into or to move along.
// 0xa4 bytes, as far as is known
class WallTraceArg
{
public:
    sead::Vector3f mPosition; // 0
    sead::Matrix33f mAxes; // C
    sead::Vector2f mMove; // 30
    sead::Vector3f mOffset; // 38
    f32 mReach; // 44
    u8 unk48[0x4];
    f32 mHeight; // 4C
    f32 mRightWidth; // 50
    f32 mLeftWidth; // 54
    f32 mRightTexture; // 58
    f32 mLeftTexture; // 5C
    f32 mRangeRate; // 60
    s32 unk64; // 64
    ActorModel* mModel; // 68
    f32 mExitRadius; // 6C
    f32 mSteepness; // 70
    s32 mIgnoredActorNum; // 74
    s32 mIgnoredActorMax; // 78
    s32* mIgnoredActors; // 7C
    s32 mIgnoredActorBuffer[4]; // 80
    AreaWallList* mAreaWalls; // 90
    bool mIgnoresObstacles; // 94
    bool mKeepsMesh; // 95
    bool mIsOnWall; // 96
    bool mIsCacheUsed; // 97
    sead::Vector3f* mApproach; // 98
    s32* mActorId; // 9C
    s32* mPolygonIndex; // A0
};

// The player as a painting on a wall, with the bow of light used there.
// 0x104 bytes, as far as is known
class PlayerFresco
{
public:
    PlayerFresco(PlayerObject* player); // 002D34B4
    void setHidden(bool isHidden); // 002D3110
    void setModel(s32 kind); // 002D2A74
    void resetFace(); // 002D3428
    void updateBlinkAndScroll(); // 002D18BC
    void restartWalk(); // 002D1724
    void updateAnim(s32 modelIndex, s16 state, f32 speed); // 002D2648
    void updateModel(WallTraceArg* arg, s16 state, bool isFlipped, f32 speed, s32 attribute); // 002D3194
    void setVisible(bool isVisible); // 002D16D8
    void loadModel(s8 clothes, sead::Heap* heap); // 002D175C
    void createModels(ModelResource* resource, bool isSecond); // 002D1C78
    void playStepSound(s32 modelIndex, s32 state); // 002D2AEC
    void loadSecondModel(); // 002D3040
    f32 getNormalMapFrame(s32* actorId, s32 attribute); // 002D28D0
    void updateModelParts(PlayerFrescoModel* model, bool isFlipped); // 002D2C80
    void setMeshLayer(u8 layer); // 004D012C

    PlayerObject* mPlayer; // 0
    s16 mState; // 4
    u8 unk6[0x2];
    ActorModel* mModel; // 8
    Animator* mNormalMapAnimator; // C
    ActorModel* mBowModel; // 10
    Animator* mBowShootAnimator; // 14
    Animator* mBowStringAnimator; // 18
    s32 mArrowMesh; // 1C
    ModelTexture* mTexture; // 20
    u8 mModelIndex; // 24
    u8 unk25[0x3];
    PlayerFrescoModel mModels[4]; // 28
    s8 mTunic; // C8
    s8 mNextTunic; // C9
    u8 unkCA[0x2];
    PlayerFrescoJointCallback mKandelaarCallback; // CC
    s32 mKandelaarAngle; // D8
    s32 mKandelaarAngleVelocity; // DC
    sead::Vector3f mKandelaarPosition; // E0
    sead::Vector3f mPrevKandelaarPosition; // EC
    s32 mBlinkCounter; // F8
    f32 mScroll; // FC
    u8 unk100[0x1];
    bool mIsBlocked; // 101
    u8 unk102[0x2];
};

// 0x598 bytes, as far as is known
struct S_002D4434_0
{
    u8 unk0[0x40c];
    PlayerItems unk40C; // 40C
};

// One of the player's three slots for items; a change takes effect once a frame.
// 0xc bytes, as far as is known
class PlayerItemSlot
{
public:
    PlayerItemSlot(); // 002D4678
    void initialize(PlayerObject* player, s8 index); // 002D4404
    void dropLostItem(); // 002D4434
    void update(); // 002D4460
    void setItem(ItemId item, bool a2, bool a3); // 002D455C

    PlayerObject* mPlayer; // 0
    s8 mIndex; // 4
    s8 mItem; // 5
    s8 mNextItem; // 6
    bool mCanUse; // 7
    u8 unk8; // 8
    u8 unk9; // 9
    u8 unkA[0x2];
};

// 0x4 bytes, as far as is known
struct S_002D4C30_18_0_DC
{
    s32 unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_PlayerObject_610_18_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_0054D04C_
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0054D04C
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// 0x2d0 bytes, as far as is known
struct S_003405D8_24
{
    u8 unk0[0x2cc];
    s32 unk2CC; // 2CC
};

// 0xc bytes, as far as is known
struct S_0034097C_44
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x618 bytes, as far as is known
struct S_0034097C_24
{
    u8 unk0[0x614];
    PlayerStateMgr* unk614; // 614
};

// 0xc bytes, as far as is known
struct S_0034097C_3C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0034097C_1FC
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003405D8_48
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_00342C24_3C
{
    s32 unk0; // 0
    s32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00342C24_60
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00342C24_44
{
    f32 unk0; // 0
    sead::Vector3f* unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_002927A0_14
{
    s32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_002927A0_18
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
class CollisionBodyListNode
{
public:
    sead::ListNode mNode; // 0
    CollisionBody* mBody; // 8
    sead::ListImpl* mList; // C
};

// 0x4 bytes, as far as is known
struct S_004A7620_BF44
{
    u8 unk0[0x4];
};

// 0x1c bytes, as far as is known
struct S_004A8930
{
    u8 unk0[0x1c];
};

// 0x28 bytes, as far as is known
struct S_004D0268
{
    u8 unk0[0x1];
    u8 unk1; // 1
    u8 unk2; // 2
    u8 unk3[0xd];
    s32 unk10; // 10
    u8 unk14[0x1];
    u8 unk15; // 15
    u8 unk16; // 16
    u8 unk17[0xd];
    s32 unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_00293388_168
{
    u8 unk0[0x4];
};

// 0x80 bytes, as far as is known
struct S_0053ECEC_10
{
    u8 unk0[0x80];
};

// 0x28 bytes, as far as is known
struct S_0053F758_48_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0x6 bytes, as far as is known
struct S_0053F98C_48
{
    u8 unk0[0x4];
    s16 unk4; // 4
};

// 0x6 bytes, as far as is known
struct S_0053FC7C_48
{
    u8 unk0[0x4];
    s16 unk4; // 4
};

// 0x164 bytes, as far as is known
struct S_00556F8C
{
    u8 unk0[0x2c];
    S_00556F8C_2C* unk2C; // 2C
    u8 unk30[0x114];
    s32 unk144; // 144
    u8 unk148[0x18];
    s32 unk160; // 160
};

// 0x8 bytes, as far as is known
struct S_005530A4_4C
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x44 bytes, as far as is known
struct S_00556F8C_2C
{
    u8 unk0[0x42];
    u16 unk42; // 42
};

// The fissure that opens and closes around the player on the way between Hyrule and Lorule.
// 0x3c bytes, as far as is known
class FissureModel
{
public:
    FissureModel(PlayerModelResources* resources); // 002D4C30
    void start(s32 isOpening, s32 duration, sead::Matrix34f* matrix); // 002D48B4
    void setMatrix(sead::Matrix34f* matrix); // 002D4A7C
    void calc(f32 speed); // 002D4AA8
    void enterSleep(); // 004D02B0
    void executeSleep(); // 002D46A4
    void executeActive(); // 002D46A8
    void executeFadeIn(); // 002D46AC
    void executeFadeOut(); // 002D4760
    void enterActive(); // 002D4818
    void enterFadeIn(); // 002D481C
    void enterFadeOut(); // 002D4868

    StateMachine<FissureModel> mStateMachine; // 0
    ActorModel* mModel; // 24
    Animator* mAnimator; // 28
    s32 mFrames; // 2C
    s32 mDuration; // 30
    f32 mRate; // 34
    bool mIsPaused; // 38
    u8 unk39[0x3];
};

// 0x14 bytes, as far as is known
struct S_001E9098_28
{
    s32 unk0; // 0
    u8 unk4[0xc];
    s32 unk10; // 10
};

// 0x8 bytes, as far as is known
struct S_0028FE68
{
    u8 unk0[0x4];
    S_0028FE68* unk4; // 4
};

// 0x1ec bytes, as far as is known
struct S_002D175C_8
{
    u8 unk0[0x1e8];
    s32* unk1E8; // 1E8
};

// 0x8 bytes, as far as is known
struct S_002D18BC_8_20
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0xb0 bytes, as far as is known
struct S_002D2C80_10
{
    u8 unk0[0x80];
    sead::Matrix34f unk80; // 80
};

// 0x4 bytes, as far as is known
struct S_002D4C30_18
{
    S_002D4C30_18_0* unk0; // 0
};

// 0xe0 bytes, as far as is known
struct S_002D4C30_18_0
{
    u8 unk0[0xd4];
    s32 unkD4; // D4
    u8 unkD8[0x4];
    S_002D4C30_18_0_DC* unkDC; // DC
};

// 0x4 bytes, as far as is known
struct S_PlayerObject_610_18
{
    S_PlayerObject_610_18_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0034097C_60
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0034097C_40
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_003405D8_3C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_003405D8_44
{
    f32 unk0; // 0
    u8 unk4[0x4];
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_00342C24_48
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0053F758_48
{
    S_0053F758_48_0* unk0; // 0
};

// The animation of one half of the player's body.
// 0x20 bytes, as far as is known
class PlayerAnim
{
public:
    PlayerAnim(PlayerModel* owner, ActorModel* model, bool isUpperBody); // 0028DD64
    void update(PlayerWallInfo* wallInfo, s8 isPaused); // 0028D820
    void play(PlayerAnimId anim, bool isRestarted, bool isBlended, s32 blendFrames); // 0028D580
    void setSpeed(f32 speed); // 0028D7A4
    bool hasPassedFrame(f32 frame); // 0053EE40
    f32 getFrame(); // 0053EE30
    bool isFinished(); // 0053EDBC
    f32 getEndFrame(); // 0053EDAC
    void reload(); // 0028D7DC
    void setFrame(f32 frame, f32 speed); // 0028D700
    f32 getSpeed(); // 0053EE20
    void resetBlend(); // 0028D7B4

    PlayerStateMgr* mStateMgr; // 0
    bool mIsUpperBody; // 4
    bool mIsRestarted; // 5
    bool mIsBlended; // 6
    u8 unk7[0x1];
    s32 mBlendFrames; // 8
    ActorModel* mModel; // C
    Animator* mAnimator; // 10
    PlayerAnimId mNextAnim; // 14
    PlayerAnimId mAnim; // 16
    s32 mWallFrames; // 18
    EventPlayer* mEventPlayer; // 1C
};

// 0x30 bytes, as far as is known
struct S_00409250
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
};

// 0x728 bytes
class PlayerObject : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(PlayerObject, Actor);
    PlayerObject(ActorParam* param); // 001DEA54
    ~PlayerObject(); // 001DF43C
    virtual void calc(); // 001DE420 v1C
    virtual void onRoomLeave(s32 kind, s32 roomParity); // 001DB544 v24
    virtual void onEventCalc(Event* event); // 001DD334 v28
    virtual void createEventPlayer(); // 001DBEE4 v3C
    virtual void setModelMaterial(s32 material, s32 kind); // 001DC804 v44
    virtual s32 vf4C() { return 0; } // never called: not in the game, v4C
    virtual s32 vf50() { return 0; } // never called: not in the game, v50
    static bool isDerivedFrom(PlayerObject* player, sead::RuntimeTypeInfo::Interface* typeInfo); // 0052ED54
    void updateModel(); // 001DC9C8
    bool enterOrLeaveWall(bool isForced, bool ignoresGround); // 001DCE44
    void updateRunEffect(); // 001DCF58
    void updateLookAt(); // 001DD1D8
    void updateParts(); // 001DD530
    bool hasNoGround(sead::Vector3f* position, bool a2, f32 depth); // 0052E454
    bool canEnterWall(bool ignoresGround); // 0052E620
    void enterStage(StageEntrance* entrance); // 001DB8E0
    void getHandsPosition(sead::Vector3f* out); // 0052E334
    bool isAtSandPillar(); // 0052EA80
    bool hasItemOnButton(ItemId item); // 0052E5E4
    bool throwCarried(sead::Vector3f* velocity, s32 a2); // 001DC3C4
    void returnToSafePoint(s32 angle); // 001DC4C8
    void setSilhouetteEnabled(bool isEnabled); // 001DC928
    void setHidden(bool isHidden); // 001DC844
    void prepareStage(); // 001DCDA4
    bool onSandPillarContact(ContactInfo* contact); // 001DDA48
    PlayerItemSlot* findItemSlot(ItemId item); // 001DDAF0
    void setSplashEffect(bool isOn, s32 material); // 001DDB70
    bool setPosition(sead::Vector3f* position, s32 angle); // 001DE378
    void onShieldGuard(); // 001DE958
    bool isShieldUp(); // 0052E58C
    s32 getDamage(s32 damage); // 0052E7D8
    bool isCarryingInState(s32 state); // 0052E920
    bool isNotInDemoState(); // 0052EB7C
    bool hasFlippers(); // 0052EE94
    bool isLifeLow(); // 0052EEA4
    void setLightSets(s32 modelSet, s32 frescoSet, u8 frescoBowSet); // 001DD0C8
    static bool canMerge(); // 00537C3C
    static bool isMiniGameStage(); // 0052EE58
    bool isDead(); // 0052E8A0
    bool hasKandelaarOut(); // 0052E8BC
    void updateModelMaterial(s32 material, s32 kind); // 001DE0E8
    bool addHeartPiece(); // 001DE09C
    bool addLifeMax(s32 num); // 001DD450
    bool addLife(s32 num, s32 a2); // 001DD48C
    void save(PlayerSaveData* out); // 001DB87C
    void load(PlayerSaveData* data); // 001DBC9C
    void refillMagic(); // 002D4080
    void prepareCourse(); // 001DBD7C
    void onBattleEnd(); // 001DBD5C
    void exitCourse(); // 001DB520
    void setFightStance(bool isOn); // 001DDCCC
    void resetState(); // 00292770
    void onStageSwitch(); // 001DD354
    f32 getBodyScale(); // 0052E860
    bool fireSwordBeam(); // 001DB784
    bool requestLookAt(sead::Vector3f* position, s32 kind, f32 rate); // 001DDDF0
    void setGlowEnabled(bool isEnabled); // 001DE2B0
    void setColor(s32 index, sead::Color4u8* color); // 001DE2E8
    void restoreColor(s32 index); // 001DE330
    void stopPullAnim(); // 001DBDDC
    void setPositionWithoutUpdate(sead::Vector3f* position, s32 angle); // 001DBE4C
    bool shootBoomerang(s32 angle); // 001DB5B4
    void setPositions(sead::Vector3f* prevPosition, sead::Vector3f* position); // 001DB854
    void playFlowAnim(const sead::SafeString& name); // 001DBF54
    bool canJumpOffLedge(s32* angle, f32 rate); // 001DCD60
    bool isBoomerangOut(); // 001DD3A0
    bool canUseEscapeFruit(); // 0052E2B8
    bool canLeaveWall(); // 0052E83C
    void setPartsShown(bool isShown); // 001DCF28
    void setDrawnOverDarkness(bool isOn); // 001DDB38
    bool addLife(s32 num); // 001DE0CC
    void fillUpMagic(); // 002D404C
    bool fillBottle(s32 kind); // 001DDCDC
    bool eatApple(s32 life, bool isRed, bool a3); // 001DE134
    void copyGroundTo(ActorModel* model); // 0028C814
    sead::Vector3f* getWallPosition(); // 0052E448
    void getCameraInfo(PlayerCameraInfo* outInfo); // 0052E954
    s32 findItemSlot(s32 item); // 0052EB40
    bool isPushingToward(sead::Vector3f* position); // 0052ED30
    bool isFacing(sead::Vector3f* position); // 0052EBA0

    PlayerItems mItems; // 40C
    Life mLife; // 598
    u8 unk59B[0x1];
    sead::Vector3f mMoveInput; // 59C
    f32 mWallScaleGoal; // 5A8
    PlayerWallInfo mWallInfo; // 5AC
    WallTracer* mWallTracer; // 5F4
    PlayerMagic* mMagic; // 5F8
    PlayerInput* mInput; // 5FC
    PlayerModel* mModel; // 600
    PlayerMover* mMover; // 604
    PlayerColliders* mColliders; // 608
    Shadow* mShadow; // 60C
    PlayerTalker* mTalker; // 610
    PlayerStateMgr* mStateMgr; // 614
    PlayerCameraTarget* mCameraTarget; // 618
    FissureModel* mFissureModel; // 61C
    s32 mCarriedId; // 620
    s32 mSandRodId; // 624
    s32 mIceRodId; // 628
    s32 mBoomerangId; // 62C
    PlayerPart* mParts[25]; // 630
    PlayerItemSlot mItemSlots[3]; // 694
    u8 unk6B8[0x3];
    bool mIsHidden; // 6BB
    bool mIsVisible; // 6BC
    bool mIsInFightStance; // 6BD
    bool mAreItemModelsNew; // 6BE
    bool mHasLookAt; // 6BF
    bool mIsRentItemBack; // 6C0
    bool mIsLifeLocked; // 6C1
    bool mWasInEvent; // 6C2
    bool mIsLowLifeSoundOff; // 6C3
    bool mIsEscapeDisabled; // 6C4
    bool mIsWallInDisabled; // 6C5
    bool mIsCollisionOff; // 6C6
    bool mIsWallInDisabledByArea; // 6C7
    bool mRefillsLifeOnEnter; // 6C8
    u8 unk6C9[0x3];
    f32 mSwordReach; // 6CC
    f32 mShadowScale; // 6D0
    xlink::HandleELink mSplashEffect; // 6D4
    xlink::HandleELink mRunEffect; // 6DC
    RailWalker mRailWalker; // 6E4
    sead::Vector3f mLookAtPosition; // 70C
    f32 mLookAtRate; // 718
    s32 mPrevAngle; // 71C
    f32 mSandPillarHeight; // 720
    f32 mModelOffsetY; // 724
};

F3 lerp(sead::Vector3f* from, sead::Vector3f* to, f32 rate); // 004997A0
void slerp(sead::Vector3f* out, sead::Vector3f* from, sead::Vector3f* to, sead::Vector3f* up, f32 rate); // 004D8650
void turnVectorTo(sead::Vector3f* out, sead::Vector3f* from, sead::Vector3f* to, sead::Vector3f* up, f32 rate, f32 maxAngle); // 004D891C
f32 angleBetween(sead::Vector3f* a, sead::Vector3f* b); // 004D89B8

extern s32 cActorId_MassBlockColorRed;
extern s32 cActorId_MassBlockColorBlue;
extern s32 cActorId_MapBlock;
extern s32 cActorId_MapSurfaceFixed;
extern s32 cActorId_AreaLoad;
extern u8 sPlayerStateCreators[1];
extern WallTracerWork* sWallTracerWork;
extern CollisionBody* sCheckedBody;
extern StageMgr* sStageMgr;
extern EventMgr* sEventMgr;
extern MapMgr* sMapMgr;
extern sead::IDisposer* sPlayerMgrDisposer;
extern u8 sGlowColor[4];
extern s32 sGlowPhaseSpeed;
extern u8 sInvincibleGlowColor[4];
extern u8 sInvincibleGlowBaseColor[4];
extern PlayerObjectMgr* sPlayerObjectMgr;
extern PlayerStateInfo sPlayerStateInfos[178];
extern sead::SafeString sFlatLinkModelPaths[4];
