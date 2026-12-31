#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjSandNeedleDelegate.hpp"
#include "Collision/Collider.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class ObjSandNeedle;
struct S_ObjSandNeedle_480;
struct S_ObjSandNeedle_4C0;

// 0x4 bytes, as far as is known
struct S_ObjSandNeedle_480
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjSandNeedle_4C0
{
    u8 unk0[0x4];
};

// What hurts where a pillar of the sand rod comes up: only a shape that hits, for 25 frames.
// 0x4ec bytes
class ObjSandNeedle : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Exist = 1,
        cState_Destroy = 2,
    };

    SEAD_RTTI_OVERRIDE(ObjSandNeedle, Actor);
    ObjSandNeedle(ActorParam* param); // 0024F544
    ~ObjSandNeedle(); // 0024FB0C
    virtual void calc(); // 0024F49C v1C
    virtual bool onContact(); // 0024F494 v4C
    void updateShape(); // 0024F260
    void enterWait(); // 0024F1CC
    void executeWait(); // 0024F518
    void enterExist(); // 0024F1D0
    void executeExist(); // 0024F180
    void enterDestroy(); // 0024F2CC
    void executeDestroy(); // 0024F1B4
    void becomeEnemyAttack(); // 0024F10C
    static s32 create(s32 ownerId, sead::Vector3f* position, s32 delay, bool isLong, f32 size, f32 height); // 0024F308
    bool onHit(ContactInfo* contact); // 0024F510

    ObjSandNeedleDelegate mBodyDelegate; // 40C
    Collider mCollider; // 41C
    StateMachine<ObjSandNeedle> mStateMachine; // 480
    sead::Vector3f mSize; // 4A4
    CollisionBody* mBody; // 4B0
    CollisionShape* mShape; // 4B4
    u8 mLayer; // 4B8
    u8 unk4B9[0x3];
    s32 mOwnerId; // 4BC
    Timer mTimer; // 4C0
    s32 unk4CC; // 4CC
    s32 unk4D0; // 4D0
    s32 unk4D4; // 4D4
    bool mIsLong; // 4D8
    bool mIsColliderAdded; // 4D9
    u8 unk4DA[0x2];
    ObjSandNeedleDelegate mHitDelegate; // 4DC
};
