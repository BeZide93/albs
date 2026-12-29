#pragma once

#include "Actor/InteractActorTypes.hpp"
#include "Actor/Object/PushPullActorTouchDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorParam;
class CollisionBody;
class CollisionShape;
class ContactDelegate;

// An object that the player takes hold of and pushes or pulls by one field at a time.
// 0x4f0 bytes, as far as is known
class PushPullActor : public InteractActor
{
public:
    SEAD_RTTI_OVERRIDE(PushPullActor, InteractActor);
    PushPullActor(ActorParam* param); // 003261DC
    ~PushPullActor(); // 003262FC
    virtual s32 getAction(ActionInfo* info); // 0054E228 v4C
    virtual s32 startAction(ActionInfo* info); // 00325144 v50
    virtual s32 getHoldFrames(); // 0054E3D0 v54
    virtual bool canMove(s32 direction); // 00325CF4 v58
    virtual bool canMoveTo(sead::Vector3f* position); // 00325DE0 v5C
    virtual bool isPushHeightWrong(f32 groundHeight, f32 height, f32 tolerance); // 0054E224 v60
    virtual bool isPullHeightWrong(f32 groundHeight, f32 height, f32 tolerance); // 0054E64C v64
    virtual bool isAtTarget(); // 0054E370 v68
    virtual bool releasesPlayer(); // 0054E364 v6C
    virtual void getMoveDelta(sead::Vector3f* delta); // 0054E1E0 v70
    virtual s32 vf74() { return 0; } // never called: not in the game, v74
    virtual sead::Vector3f* getMovePosition(); // 0054E03C v78
    virtual sead::Vector3f* getPrevMovePosition(); // 0054E35C v7C
    virtual s32 getPushCodeMask(); // 0054E76C v80
    virtual s32 getPullCodeMask(); // 0054E760 v84
    void setTargetFromPlayer(); // 00325308
    void createCollisionBody(); // 00325664
    void onTouch(s32* actorId, bool isTouching); // 003256E4
    void createShapes(s32 shapeIndex); // 00325AB0
    bool sweep(sead::Vector3f* correction, sead::Vector3f* to, sead::Vector3f* from, f32 radius, sead::Vector3f* offset, s32 codeMask, bool usesContactDelegate); // 0054DF14
    bool isHeldByPlayer(); // 0054E044
    bool isPulled(); // 0054E06C
    bool isPushed(); // 0054E0F8
    f32 getGroundHeight(sead::Vector3f* position, s32 mask); // 0054E4C4
    bool isBlocked(sead::Vector3f* to, sead::Vector3f* from, s32 codeMask); // 0054EA88
    void updateMove(); // 00325150
    static bool isPlayerPushing(); // 0054EB78
    void setMoveVelocity(s32 direction, f32 speed); // 003252B8
    void turnBack(); // 003253F0
    bool isMoveBlocked(); // 00325428
    bool updatePushByWalking(); // 00325C70
    void getNextPosition(sead::Vector3f* outPosition, s32 direction, f32 distance); // 0054E3D8
    f32 findGroundHeight(sead::Vector3f* position, s32 mask, f32 above, f32 below); // 0054E460
    static bool isPlayerPushingOrPulling(); // 0054E67C
    void getHoldPosition(sead::Vector3f* outPosition, s32* outAngle); // 0054E6B0
    s32 findAppearDirection(f32 playerDistance); // 0054E778
    bool isPlayerHeightWrong(); // 0054EA0C

    sead::Vector3f mTargetPosition; // 478
    sead::Vector3f mPrevTargetPosition; // 484
    s8 mMoveDirection; // 490
    u8 unk491[0x3];
    CollisionBody* mCollisionBody; // 494
    CollisionShape* mBodyShape; // 498
    sead::Vector3f mSweepOffset; // 49C
    f32 mMoveSpeed; // 4A8
    f32 mSweepRadius; // 4AC
    f32 mMinFacingDot; // 4B0
    s32 mMaxAxisAngle; // 4B4
    s32 mWaitFrames; // 4B8
    f32 mInteractHeight; // 4BC
    f32 mBodyHeight; // 4C0
    f32 mHeightTolerance; // 4C4
    f32 mCrushHeight; // 4C8
    bool mReleasesPlayer; // 4CC
    bool mMovesFreely; // 4CD
    u8 unk4CE[0x2];
    ContactDelegate* mSweepDelegate; // 4D0
    PushPullActorTouchDelegate mTouchDelegate; // 4D4
    s32 mGroundMask; // 4E4
    bool mCanPush; // 4E8
    bool mCanPull; // 4E9
    bool mCanPushByWalking; // 4EA
    bool mTestsPush; // 4EB
    bool mTestsPull; // 4EC
    bool mIsPlayerWalkingInto; // 4ED
    u8 unk4EE[0x2];
};

inline PushPullActor::~PushPullActor()
{

}
