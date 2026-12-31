#pragma once

#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjEyeBallDelegate.hpp"
#include "Collision/Collider.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionShape;
class ContactInfo;
class ObjEyeBall;
struct S_00151148_0;
struct S_ObjEyeBall_4F8;
struct S_ObjEyeBall_51C;
struct S_ObjEyeBall_528;
struct S_ObjEyeBall_534;
struct S_ObjEyeBall_540;
class Shadow;

// 0x4 bytes, as far as is known
struct S_ObjEyeBall_4F8
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_00151148_0
{
    u8 unk0[0x14];
    sead::Vector3f unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_ObjEyeBall_51C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjEyeBall_528
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjEyeBall_540
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjEyeBall_534
{
    u8 unk0[0x4];
};

// Eyeball that can be carried and thrown onto a stand; it comes back if it falls into a hole, water or lava.
// 0x630 bytes
class ObjEyeBall : public CarryObject
{
public:
    enum State {
        cState_Wait = 0,
        cState_Lifted = 1,
        cState_Thrown = 2,
        cState_ToEyeStand = 3,
        cState_Hide = 4,
        cState_Idle = 5,
        cState_Carry = 6,
        cState_Revival = 7,
    };

    SEAD_RTTI_OVERRIDE(ObjEyeBall, CarryObject);
    ObjEyeBall(ActorParam* param); // 0013E298
    ~ObjEyeBall(); // 0013E9BC
    virtual void calc(); // 0013DFC0 v1C
    virtual void postCalc(s32 result); // 0013D550 v20
    virtual bool onLift(s32 carrierId); // 0013E088 v58
    virtual bool onThrow(s32 throwerId, sead::Vector3f* velocity); // 0013E044 v5C
    virtual f32 getCarrySpeedRate(); // 00520024 v60
    virtual void onCarriedRoomLeave(); // 0013DD10 v64
    bool onHit(ContactInfo* contact); // 0013CC64
    void updateShapes(); // 0013CF3C
    void enterWait(); // 0013D7E4
    void updateScale(); // 0013DC0C
    bool findEyeStand(sead::Vector3f* velocity); // 0013DD1C
    bool onMoveContact(ContactInfo* contact); // 0013DED4
    void executeWait(); // 0013E0BC
    void updateModel(); // 0015116C
    void enterLifted(); // 0013D87C
    void executeLifted(); // 0013D0A4
    void enterThrown(); // 0013D8B8
    void executeThrown(); // 0013D0F4
    void exitThrown(s32 next); // 0013D868
    void enterToEyeStand(); // 0013DC6C
    void executeToEyeStand(); // 0013D9D4
    void exitToEyeStand(s32 next); // 0013DC68
    void enterHide(); // 00151120
    void executeHide(); // 0013E0B4
    void enterIdle(); // 0013D7A0
    void executeIdle(); // 0013E0B8
    void enterCarry(); // 0013D820
    void executeCarry(); // 0013CD58
    void enterRevival(); // 0013DB88
    void executeRevival(); // 0013D6AC
    void exitRevival(s32 next); // 0013DB7C

    ActorModel* mBallModel; // 4F4
    StateMachine<ObjEyeBall> mStateMachine; // 4F8
    Timer mMoveTimer; // 51C
    Timer mFloorCheckTimer; // 528
    Timer mEraseTimer; // 534
    Timer mStuckTimer; // 540
    Shadow* mShadow; // 54C
    s32 mEyeStandId; // 550
    sead::Vector3f mGoalPosition; // 554
    sead::Vector3f mBaseScale; // 560
    sead::Vector3f mContactNormal; // 56C
    sead::Vector3f mGroundMove; // 578
    sead::Vector3f mStuckCheckPosition; // 584
    f32 unk590; // 590
    f32 mGroundY; // 594
    f32 mHalfHeight; // 598
    f32 mHeightScale; // 59C
    CollisionShape* mHitShape; // 5A0
    Collider mCollider; // 5A4
    ObjEyeBallDelegate mMoveDelegate; // 608
    ObjEyeBallDelegate mHitDelegate; // 618
    s32 mHookShotId; // 628
    u8 unk62C; // 62C
    bool mIsStandChecked; // 62D
    bool mIsOnFixedFloor; // 62E
    u8 unk62F[0x1];
};

extern s32 cActorId_MojEyeStand;
