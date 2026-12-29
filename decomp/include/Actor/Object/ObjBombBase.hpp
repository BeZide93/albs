#pragma once

#include "Actor/Object/BombJump.hpp"
#include "Actor/Object/BombKind.hpp"
#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjBombContactDelegate.hpp"
#include "Collision/Collider.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionShape;
class ContactInfo;
class EasedValue;
class HitInfo;
class Shadow;

// A bomb with a burning fuse that can be carried, thrown and thrown back; ObjBombS and ObjBombIce only differ in their actor id.
// 0x704 bytes
class ObjBombBase : public CarryObject
{
public:
    enum State {
        cState_Wait = 0,
        cState_Lifted = 1,
        cState_Thrown = 2,
        cState_JumpThrown = 3,
        cState_OnGround = 4,
        cState_WaterFloor = 5,
        cState_Explose = 6,
        cState_Erase = 7,
        cState_FallValley = 8,
        cState_ScaleUp = 9,
        cState_DeepWaterErase = 10,
        cState_SandValley = 11,
    };

    SEAD_RTTI_OVERRIDE(ObjBombBase, CarryObject);
    ObjBombBase(ActorParam* param); // 00189FC8
    ~ObjBombBase(); // 0018AF88
    virtual void calc(); // 00189944 v1C
    virtual void postCalc(s32 result); // 00187DA4 v20
    virtual bool isInRange(); // 0018943C v34
    virtual bool onLift(s32 carrierId); // 00189DB8 v58
    virtual bool onThrow(s32 throwerId, sead::Vector3f* velocity); // 00189D3C v5C
    virtual f32 getCarrySpeedRate(); // 00525A70 v60
    void updateShapes(); // 00187490
    void executeThrown(); // 00187714
    s32 resolveCollision(); // 00187C38
    bool tryExplode(ContactInfo* contact); // 00187F18
    void enterWait(); // 00187F90
    bool isCeiling(ContactInfo* contact); // 00188190
    void executeJumpThrown(); // 00188824
    void setExplosionRadius(f32 radius); // 00188CCC
    void updateScale(); // 00188F3C
    void updateModel(); // 00189040
    void fallInWater(); // 001891A0
    bool onMoveContact(ContactInfo* contact); // 001896BC
    void executeWait(); // 00189DE4
    void enterLifted(); // 00188440
    void executeLifted(); // 00187610
    void enterThrown(); // 00188534
    void exitThrown(s32 next); // 00188320
    void enterJumpThrown(); // 00189250
    void enterOnGround(); // 00189190
    void executeOnGround(); // 00187FC0
    void enterWaterFloor(); // 001893FC
    void executeWaterFloor(); // 0018919C
    void enterExplose(); // 00188DF0
    void executeExplose(); // 00187E78
    void enterErase(); // 00188184
    void executeErase(); // 0018748C
    void enterFallValley(); // 00324994
    void executeFallValley(); // 00188324
    void enterScaleUp(); // 00188F14
    void executeScaleUp(); // 00187E9C
    void enterDeepWaterErase(); // 00189490
    void executeDeepWaterErase(); // 0018923C
    void enterSandValley(); // 001893DC
    void executeSandValley(); // 00188BB8
    bool isUnderCeiling(); // 001881C0
    bool onColliderHit(ContactInfo* contact); // 00189C40
    bool onBodyHit(ContactInfo* contact); // 0018745C
    bool startRebound(s32 angle, f32 power); // 001882B0
    bool startBigJump(s32 angle); // 00189400
    bool startJump(s32 angle); // 00189458

    ActorModel* mBombModel; // 4F4
    Animator* mAnimator; // 4F8
    StateMachine<ObjBombBase> mStateMachine; // 4FC
    Timer mThrowTimer; // 520
    Shadow* mShadow; // 52C
    s32 unk530; // 530
    sead::Vector3f mSafePosition; // 534
    sead::Vector3f mBaseScale; // 540
    sead::Vector3f mContactNormal; // 54C
    sead::Vector3f mFloorMove; // 558
    f32 mCarrierY; // 564
    f32 mScaleRate; // 568
    CollisionShape* mBodyShape; // 56C
    CollisionShape* mExplosionShape; // 570
    Collider mCollider; // 574
    Collider mExplosionCollider; // 5D8
    ObjBombContactDelegate mMoveDelegate; // 63C
    ObjBombContactDelegate mColliderDelegate; // 64C
    ObjBombContactDelegate mExplosionDelegate; // 65C
    ObjBombContactDelegate mBodyDelegate; // 66C
    u8 unk67C; // 67C
    bool mHasLanded; // 67D
    u8 unk67E[0x2];
    sead::Vector3f mWallNormal; // 680
    sead::Vector3f mDeceleration; // 68C
    Timer mFuseTimer; // 698
    s32 mModelAngleX; // 6A4
    EasedValue* mDecelerationRate; // 6A8
    f32 mThrowBaseY; // 6AC
    f32 mSinkOffset; // 6B0
    BombKind mKind; // 6B4
    BombKind mThrowerKind; // 6B5
    bool mIsJumpRequested; // 6B6
    u8 unk6B7[0x1];
    HitInfo* mHit; // 6B8
    sead::Vector3f mRoomChangePosition; // 6BC
    s32 mCurrentRoom; // 6C8
    s32 mRoomCheckFrames; // 6CC
    bool mIsCheckingRoom; // 6D0
    u8 unk6D1[0x3];
    s32 mStillFrames; // 6D4
    f32 mThrowDistance; // 6D8
    f32 mReboundPower; // 6DC
    BombJump mJumpKind; // 6E0
    u8 unk6E1[0x3];
    f32 mExplosionScale; // 6E4
    s32 mLevel; // 6E8
    s32 mScaleUpFrames; // 6EC
    ObjBombContactDelegate mCeilingFilter; // 6F0
    bool mIsUnderCeiling; // 700
    bool mIsOnMovingFloor; // 701
    bool mIsInWaterfall; // 702
    u8 unk703[0x1];
};

inline ObjBombBase::~ObjBombBase()
{

}
