#pragma once

#include "Actor/ActorHeap.hpp"
#include "Actor/Npc/NpcLookCallbackTypes.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/NpcMoveState.hpp"
#include "Actor/RailWalker.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Field/RailWalkResult.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActionInfo;
class Actor;
class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class CollisionShape;
class H3dModel;
class ModelResource;
class NpcAnimEntry;
class NpcBase;
class NpcModelInfo;
class NpcParam;
class ObjCrystal;
class ObjTriForceBrave;
class Rail;
struct S_0013C688;
struct S_0013C688_;
struct S_0013C688__;
struct S_0013C6C0;
struct S_00319628;
struct S_00319628_424;
struct S_003196A8;
struct S_00336A60;
struct S_004BDBAC;
struct S_004C0DE8;
struct S_00566C10;
struct S_00566C10_20;
struct S_00566C10_50;
struct S_C_006EB7B0_79C;
class Shadow;

// 0xc bytes, as far as is known
struct S_0013C688__
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x41d bytes, as far as is known
struct S_0013C6C0
{
    u8 unk0[0x41c];
    u8 unk41C; // 41C
};

// 0x4 bytes, as far as is known
struct S_00319628_424
{
    u8 unk0[0x4];
};

// 0x4a1 bytes, as far as is known
struct S_003196A8
{
    u8 unk0[0x4a0];
    u8 unk4A0; // 4A0
};

// 0x450 bytes, as far as is known
struct S_00336A60
{
    u8 unk0[0x450];
};

// 0x10 bytes, as far as is known
struct S_004BDBAC
{
    f32 unk0; // 0
    u8 unk4[0x4];
    f32 unk8; // 8
    u8 unkC[0x4];
};

// 0xc bytes, as far as is known
struct S_004C0DE8
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// Row of a character's animation table: the main animation and the ones that go with it (-1 for none).
// 0xc bytes, as far as is known
class NpcAnimEntry
{
public:
    ~NpcAnimEntry(); // 004C18C0

    sead::SafeString mName; // 0
    s8 mTextureAnim; // 8
    s8 mSubModelAnim; // 9
    u8 unkA[0x2];
};

// 0x54 bytes, as far as is known
struct S_00566C10
{
    u8 unk0[0x20];
    S_00566C10_20* unk20; // 20
    u8 unk24[0x2c];
    S_00566C10_50* unk50; // 50
};

// 0x4 bytes, as far as is known
struct S_00566C10_20
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_00566C10_50
{
    u8 unk0[0x8];
    H3dModel* unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_0013C688
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x10 bytes, as far as is known
class NpcModelInfo
{
public:
    s32 mType; // 0
    s32 mModelIndex; // 4
    s32 mIndex; // 8
    u8 mInteractShapeIndex; // C
    u8 unkD; // D
    u8 unkE[0x2];
};

// Settings of a kind of character; angles are in degrees.
// 0x28 bytes, as far as is known
class NpcParam
{
public:
    void set(s32 blendFrames, s8 cameraPitch, s8 minHeadPitch, f32 walkSpeed, f32 scale, f32 lookTurnMin, f32 lookTurnMax, f32 lookDistance, f32 interactRadius, s8 maxHeadPitch, s8 maxHeadYaw, s8 maxSpineYaw, s16 lookAngle, s16 talkAngle); // 004BCBA4

    f32 mWalkSpeed; // 0
    f32 mScale; // 4
    f32 mLookTurnMin; // 8
    f32 mLookTurnMax; // C
    f32 mLookDistance; // 10
    f32 mInteractRadius; // 14
    s32 mBlendFrames; // 18
    s16 mLookAngle; // 1C
    s16 mTalkAngle; // 1E
    s8 mCameraPitch; // 20
    s8 mMinHeadPitch; // 21
    s8 mMaxHeadPitch; // 22
    s8 mMaxHeadYaw; // 23
    s8 mMaxSpineYaw; // 24
    u8 unk25[0x3];
};

// 0x43c bytes, as far as is known
struct S_0013C688_
{
    u8 unk0[0x368];
    f32 unk368; // 368
    f32 unk36C; // 36C
    f32 unk370; // 370
    u8 unk374[0x5c];
    f32 unk3D0; // 3D0
    f32 unk3D4; // 3D4
    f32 unk3D8; // 3D8
    u8 unk3DC[0xc];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x2c];
    StateMachine<ObjCrystal> unk418; // 418
};

// 0x4c0 bytes, as far as is known
struct S_00319628
{
    u8 unk0[0x368];
    f32 unk368; // 368
    f32 unk36C; // 36C
    f32 unk370; // 370
    u8 unk374[0x5c];
    f32 unk3D0; // 3D0
    f32 unk3D4; // 3D4
    f32 unk3D8; // 3D8
    u8 unk3DC[0xc];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x38];
    S_00319628_424* unk424; // 424
    u8 unk428[0x74];
    StateMachine<ObjTriForceBrave> unk49C; // 49C
};

// Base of all characters: model with up to three animations at once, looking at the player, walking along a rail, talking.
// 0x960 bytes, as far as is known
class NpcBase : public TalkActor
{
public:
    SEAD_RTTI_OVERRIDE(NpcBase, TalkActor);
    NpcBase(ActorParam* param, s8 runAnim, NpcModelInfo* model); // 004C18E0
    ~NpcBase(); // 004C1D28
    virtual void init(); // 004BC61C v14
    virtual void calc(); // 004C18C4 v1C
    virtual void postCalc(s32 result); // 004BC9E8 v20
    virtual bool isInRange(); // 004BFD14 v34
    virtual void initModelMaterial(); // 004C0B24 v40
    virtual s32 getAction(ActionInfo* info); // 005839C4 v4C
    virtual bool playAnimByName(const sead::SafeString& name); // 004BCBE0 v5C
    virtual s32 getTalkPosition(sead::Vector3f* out); // 00583B90 v60
    virtual void warpToRail(s32 rail, s32 isAtEnd); // 004BC550 v78
    virtual bool walkRailUntilEnd(); // 004BCB60 v7C
    virtual void startRailWalk(u8 rail, u8 isReversed); // 004BD5CC v80
    virtual void vf84(); // 004BFC10 v84
    virtual void updateNpc(); // 004BC7B8 v90
    virtual void initJoints(); // 004BFE0C v94
    virtual void onEnterWait(); // 004BD780 v98
    virtual void startSagePose(s32 a1); // 004BCB9C v9C
    virtual void endSagePose(); // 004BD504 vA0
    virtual void onRailEnd(); // 004C15E8 vA4
    virtual s32 getHomeAngle(); // 004BE2E0 vA8
    virtual void playAnim(u8 anim, s32 blendFrames); // 004BD280 vAC
    void hide(); // 004BC7BC
    void updateModel(); // 004BC8D8
    void applyVelocity(); // 004BCAA8
    void show(bool withSubModel); // 004BCAE0
    void initSage(); // 004BD474
    void initRail(ActorParam* param); // 004BD89C
    void disableCollision(); // 004BDB04
    void requestTalk(); // 004BDB20
    void setShapeRadius(CollisionShape* shape, f32 radius); // 004BDB2C
    void updateShadow(s32 isForced); // 004BDBAC
    void createAnimators(u8 tableSize, s32 extraNum, NpcAnimEntry* table); // 004BDCEC
    void initBody(); // 004BDDB0
    void registerMovingBody(); // 004BDEE8
    void initAnim(u8 tableSize, s32 a2, const sead::SafeString& a3, NpcAnimEntry* table); // 004BE114
    void startAnim(s32 needsBuffers); // 004BE138
    void createAnimators(s32 resourceNum, s32 animNum, u16 textureAnimNum, u8 tableSize, s32 extraNum); // 004BE2E8
    void resetLook(); // 004BE858
    void updateSubModel(s32 keepsAnim); // 004BEA40
    bool updateSageTalkAction(s32 action); // 004BEB08
    void replaceAnim(s16* anim, s16* textureAnim, s16* subModelAnim); // 004BF32C
    void updateLook(); // 004BF418
    void updateRootPosition(sead::Vector3f* position, s32 isForced); // 004BF874
    void createExtraAnimator(u16 num, sead::SafeString* names, s32 isPlaying, f32 frame); // 004BFF4C
    void updateExtraAnim(); // 004C00F4
    void setParam(NpcParam* param); // 004C03B8
    void startRequestedTalk(); // 004C0508
    void playTextureAnim(s32 anim); // 004C0550
    void attachModel(ActorModel* model, s32 joint); // 004C06FC
    void resetMove(); // 004C07D8
    void createSubModel(s32 tableSize, NpcAnimEntry* table, sead::SafeString* jointName, s32 modelIndex, s32 a5); // 004C081C
    s32 calcCameraPitch(); // 004C0CC4
    void playSubModelAnim(s32 anim); // 004C0D70
    void turnHead(sead::Vector3f* direction); // 004C0DE8
    bool turnToPlayer(f32 rate, f32 minStep, f32 maxStep); // 004C0FF8
    bool isInView(sead::Vector3f* position, s32 maxAngle, s32 angle, f32 distance, f32 height); // 004C10C4
    void createExtraAnimatorFor(u16 num, sead::SafeString* names, s32 isPlaying, f32 frame, s32 isMainModel); // 004C1194
    void makePlayerLook(); // 004C1300
    bool isPlayerInFront(); // 004C1388
    void initAnimInOwnHeap(u8 tableSize, s32 a2, const sead::SafeString& a3, NpcAnimEntry* table); // 004C173C
    void followRootJoint(); // 004C17C0
    void createSubModelInOwnHeap(s32 tableSize, NpcAnimEntry* table, sead::SafeString* jointName, s32 modelIndex, s32 a5); // 004C1820
    bool isAnimEnd(); // 00583B1C
    s32 func_00636748(s32 a1); // 00636748
    static bool areAllSagesRescued(); // 004BD508
    static void startAllSagePoses(s32 a0); // 004BDF3C
    void playNextAnim(); // 004BDA28
    RailWalkResult walkRail(sead::Vector3f* position, s32* angle, u8* point, f32 speed, Rail* rail); // 004BFE7C
    void createSubModelExtraAnimator(u16 num, sead::SafeString* names, s32 isPlaying, f32 frame); // 004C0808
    void updateTalkTarget(); // 004C01E4
    void getLookTargetFrom(s32* handle); // 004C15EC
    void accelerate(); // 004C0350
    bool changeAnim(s32 anim); // 004C0600
    bool isPlayerInView(s32 maxAngle, f32 distance, f32 height); // 004C1088
    void updateMove(bool isTalking); // 004C1418
    void lookAt(sead::Vector3f* position); // 004BDB64
    void disableBody(); // 004C06E8
    bool isLookingAhead(); // 004C15CC
    void createAnimatorsThunk(u8 tableSize, s32 extraNum, NpcAnimEntry* table); // 004BDCE8
    void startAnim(); // 004BDCE0
    void initRailWalker(bool isOneWay, bool isReversed, bool skipsRandomly, f32 speed, bool skipsUnseen, s32 angle, sead::Vector3f* position); // 004BFF60
    void snapToGround(f32 startOffset, f32 endOffset); // 004BD784
    void registerStaticBody(); // 004BF828
    void findSagesPlaceStep(); // 004BD6EC
    void findSageCamera(); // 004BDC4C
    void findTriForce(bool linksBack); // 004C0BD0
    static void endAllSagePoses(); // 004C012C
    void placeShape(CollisionShape* shape, sead::Vector3f* position, sead::Vector3f* offset); // 004C0AD0
    void createSubModel2(const sead::SafeString& jointName, s32 modelIndex); // 004C0684
    static bool hasBottle(); // 004BF7DC
    static bool hasEmptyBottle(); // 004C0C80
    void advanceSageRoomCamera(); // 004BD99C
    static bool findNewSage(s32* outId); // 004BFC24
    f32 startRail(s32 rail, u8 isReversed); // 004BFFC4

    CollisionShape* mBodyShape; // 788
    Shadow* mShadow; // 78C
    NpcAnimEntry* mAnimTable; // 790
    NpcAnimEntry* mSubModelAnimTable; // 794
    ModelResource* unk798; // 798
    S_C_006EB7B0_79C* unk79C; // 79C
    ActorModel* mModel; // 7A0
    ActorModel* mSubModel; // 7A4
    ActorModel* mSubModel2; // 7A8
    Animator* mAnimator; // 7AC
    Animator* mTextureAnimator; // 7B0
    Animator* mExtraAnimator; // 7B4
    Animator* mSubModelAnimator; // 7B8
    Animator* mSubModelExtraAnimator; // 7BC
    Rail* mRail; // 7C0
    RailWalker mRailWalker; // 7C4
    sead::Vector3f mLookTarget; // 7EC
    sead::Vector3f mInteractOffset; // 7F8
    sead::Vector3f mBodyOffset; // 804
    s32 mTalkTargetHandle; // 810
    s32 mSagesPlaceStepHandle; // 814
    s32 mTargetAngle; // 818
    s32 mHeadPitch; // 81C
    s32 mHeadYaw; // 820
    s32 mSpineYaw; // 824
    s32 mAngleX; // 828
    s32 mShadowAngle; // 82C
    f32 mScale; // 830
    f32 mSpeed; // 834
    f32 mHeadHeight; // 838
    f32 mBaseViewDistanceSq; // 83C
    s32 mHeadJoint; // 840
    s32 mSpineJoint; // 844
    u16 mWalkWaitTimer; // 848
    u16 mWaitDelay; // 84A
    u16 mLookTimer; // 84C
    u16 mStillTargetTimer; // 84E
    u16 mIdleAnimTimer; // 850
    u8 mAnim; // 852
    u8 mWaitAnim; // 853
    u8 mTurnAnim; // 854
    u8 mTalkAnim; // 855
    u8 mWalkAnim; // 856
    NpcMoveKind mMoveKind; // 857
    NpcMoveState mMoveState; // 858
    u8 mWalkedRail; // 859
    u8 mBodyState; // 85A
    u8 mRailPoint; // 85B
    s8 mRunAnim; // 85C
    bool mIsTalking; // 85D
    bool mIsUpdateStopped; // 85E
    bool mIsTurning; // 85F
    bool mIsHidden; // 860
    bool mTurnsBackAfterTalk; // 861
    u8 unk862[0x2];
    ActorHeap mAnimHeap; // 864
    ActorHeap mSubModelHeap; // 868
    CollisionBody* mBody; // 86C
    sead::Vector3f mPrevLookTarget; // 870
    sead::Vector3f unk87C; // 87C
    sead::Vector3f mRootPosition; // 888
    sead::Vector3f mRootOffset; // 894
    sead::Vector3f mLookDirection; // 8A0
    s32 mNpcFlags; // 8AC
    u8 mAnimNum; // 8B0
    u8 mAnimTableSize; // 8B1
    u8 unk8B2[0x2];
    f32 mWalkSpeed; // 8B4
    f32 mRunSpeed; // 8B8
    f32 mHeadTurnRate; // 8BC
    f32 unk8C0; // 8C0
    s32 mLookTurnMin; // 8C4
    s32 mLookTurnMax; // 8C8
    s32 mCameraPitch; // 8CC
    s32 mMinHeadPitch; // 8D0
    s32 mMaxHeadPitch; // 8D4
    s32 mMaxHeadYaw; // 8D8
    s32 mMaxSpineYaw; // 8DC
    s32 mEyeMaterial; // 8E0
    s32 mMouthMaterial; // 8E4
    f32 mLookDistance; // 8E8
    s32 mBlendFrames; // 8EC
    s32 mLookAngle; // 8F0
    s32 mTalkAngle; // 8F4
    s32 mRootJoint; // 8F8
    s32 mSubModelJoint; // 8FC
    s32 mSubModel2Joint; // 900
    s16 mNextAnim; // 904
    s16 mNextTextureAnim; // 906
    s16 mNextSubModelAnim; // 908
    s16 mFollowingAnim; // 90A
    s16 mFollowingTextureAnim; // 90C
    s16 mFollowingSubModelAnim; // 90E
    u8 mRootFollowState; // 910
    u8 mIdleAnim; // 911
    u8 unk912; // 912
    u8 unk913; // 913
    bool mWaitsBeforeWalk; // 914
    bool mIsCulled; // 915
    bool mIsTextureAnimOn; // 916
    bool mIsSubModelAnimOn; // 917
    u8 mIsWalkReversed; // 918
    bool mIsSubModelHidden; // 919
    bool mUsesLookDirection; // 91A
    u8 unk91B[0x1];
    NpcLookCallback mLookCallback; // 91C
    s32 mTalkTurnSpeedMin; // 938
    s32 mTalkTurnSpeedMax; // 93C
    s32 mTurnSpeedMin; // 940
    s32 mTurnSpeedMax; // 944
    s32 mCrystalHandle; // 948
    s32 mTriForceHandle; // 94C
    s32 mSageCameraHandle; // 950
    f32 mSageAlpha; // 954
    u16 mSageTimer; // 958
    u16 mTalkActionStep; // 95A
    u8 mRescuedSageNum; // 95C
    u8 unk95D[0x3];
};

inline NpcBase::~NpcBase()
{

}

void func_00336A60(S_00336A60* a0, s32 a1); // 00336A60
void func_004BCBA0(); // 004BCBA0
void placeActorFacing(Actor* actor, sead::Vector3f* target, sead::Matrix34f* matrix); // 004BD9E0
void func_004BDFF8(); // 004BDFF8

extern s32 cActorId_NpcPriestGirl;
extern s32 cActorId_NpcWoodGirl;
extern s32 cActorId_NpcMountaineer;
extern u8 data_006F5BD0[];
extern u8 data_006F6B90[];
extern s32 sSageActorIds[7];
extern sead::Vector3f sObjTriForceBravePosition;
