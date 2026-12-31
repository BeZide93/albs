#pragma once

#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Object/ObjOmugaiShellDelegate.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Collision/Collider.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Animator;
class CollisionShape;
class ContactInfo;
class EnemyOmugai;
class ObjOmugaiShell;
struct S_0028B148;
struct S_ObjOmugaiShell_4F4;
class Shadow;

// 0x4 bytes, as far as is known
struct S_ObjOmugaiShell_4F4
{
    u8 unk0[0x4];
};

// 0x4f9 bytes, as far as is known
struct S_0028B148
{
    u8 unk0[0x4f8];
    s8 unk4F8; // 4F8
};

// The shell that the magnet of a Metal Glove or a hammer blow takes off an Omugai.
// 0x5dc bytes
class ObjOmugaiShell : public CarryObject
{
public:
    enum State {
        cState_Binding = 0,
        cState_FallSt = 1,
        cState_FallMd = 2,
        cState_FallEd = 3,
        cState_Purple = 4,
        cState_Wait = 5,
        cState_Lifted = 6,
        cState_Thrown = 7,
        cState_Valley = 8,
        cState_Water = 9,
    };

    SEAD_RTTI_OVERRIDE(ObjOmugaiShell, CarryObject);
    ObjOmugaiShell(ActorParam* param); // 0028B220
    ~ObjOmugaiShell(); // 0028BA8C
    virtual void calc(); // 0028B054 v1C
    virtual void postCalc(s32 result); // 0028A880 v20
    virtual bool onLift(s32 carrierId); // 0028B1C8 v58
    virtual bool onThrow(s32 throwerId, sead::Vector3f* velocity); // 0028B110 v5C
    virtual f32 getCarrySpeedRate(); // 0053E668 v60
    void updateTransform(); // 00289F70
    void executeBinding(); // 0028AA34
    void enterBinding(); // 0028AE5C
    bool onMoveContact(ContactInfo* contact); // 0028AFD8
    bool onAttackContact(ContactInfo* contact); // 0028B164
    void enterFallSt(); // 0028AC40
    void executeFallSt(); // 0028A2E8
    void enterFallMd(); // 0028ABE8
    void executeFallMd(); // 0028A0DC
    void enterFallEd(); // 0028AB9C
    void executeFallEd(); // 00289FF0
    void enterPurple(); // 0028AD8C
    void executePurple(); // 0028A424
    void enterWait(); // 0028AA3C
    void executeWait(); // 0028B21C
    void exitWait(s32 next); // 0028AA38
    void enterLifted(); // 0028AC94
    void executeLifted(); // 0028A3B8
    void enterThrown(); // 0028ADF0
    void executeThrown(); // 0028A510
    void exitThrown(s32 next); // 0028AB90
    void enterValley(); // 0028AE28
    void executeValley(); // 0028A790
    void enterWater(); // 0028AAA0
    void executeWater(); // 00289F10
    static s32 spawn(sead::Vector3f* position, EnemyOmugai* owner); // 0028AEF8
    bool startBinding(); // 0028AA74
    void onOwnerDie(); // 0028AE30
    void attachTo(sead::Matrix34f* joint, sead::Vector3f* position, s32* angle); // 0028B008
    bool hasLanded(); // 0028B148
    void startFall(); // 00289FCC
    void setDetached(); // 0028A7F0
    bool isInFrontOfWall(); // 0028AAA8

    StateMachine<ObjOmugaiShell> mStateMachine; // 4F4
    Collider mCollider; // 518
    Shadow* mShadow; // 57C
    Animator* mAnimator; // 580
    CollisionShape* mShape; // 584
    ObjOmugaiShellDelegate mMoveDelegate; // 588
    ObjOmugaiShellDelegate mAttackDelegate; // 598
    sead::Vector3f mScale; // 5A8
    sead::Vector3f mHitNormal; // 5B4
    FallMotion mFallMotion; // 5C0
    bool mIsGone; // 5D4
    bool mHasCheckedValley; // 5D5
    bool mIsOwnerDead; // 5D6
    bool mHasLanded; // 5D7
    bool mHasHitOmugai; // 5D8
    u8 unk5D9[0x3];
};

extern s32 cActorId_EnemyOmugai;
extern sead::SafeString sObjOmugaiShellAnimNames[4];
