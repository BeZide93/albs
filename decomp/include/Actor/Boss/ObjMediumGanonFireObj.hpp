#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Boss/ObjMediumGanonFireObjDelegate.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Collider;
class CollisionShape;
class ContactInfo;
class ObjMediumGanonFireObj;
struct S_ObjMediumGanonFireObj_40C;
struct S_ObjMediumGanonFireObj_430;
struct S_ObjMediumGanonFireObj_450;
class Shadow;

// 0x4 bytes, as far as is known
struct S_ObjMediumGanonFireObj_430
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjMediumGanonFireObj_40C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjMediumGanonFireObj_450
{
    u8 unk0[0x4];
};

// 0x4c0 bytes
class ObjMediumGanonFireObj : public Actor
{
public:
    enum State {
        cState_Appear = 0,
        cState_Attack = 1,
    };

    SEAD_RTTI_OVERRIDE(ObjMediumGanonFireObj, Actor);
    ObjMediumGanonFireObj(ActorParam* param); // 0039CD78
    ~ObjMediumGanonFireObj(); // 0039D220
    virtual void calc(); // 0039CC38 v1C
    virtual f32* getMatrix(); // v4C
    void updateMatrix(); // 0039CAF0
    void enterAppear(); // 0039CA20
    void executeAppear(); // 0039C620
    void exitAppear(s32 next); // 0039CA18
    void enterAttack(); // 0039CA94
    void executeAttack(); // 0039C798
    void exitAttack(s32 next); // 0039CA1C
    bool onContact(ContactInfo* contact); // 0039CD00

    StateMachine<ObjMediumGanonFireObj> mStateMachine; // 40C
    s32 mStep; // 430
    Collider* mCollider; // 434
    CollisionShape* mShape; // 438
    Shadow* mShadow; // 43C
    ObjMediumGanonFireObjDelegate mOwnContactDelegate; // 440
    Timer mTimer; // 450
    s32 unk45C; // 45C
    s32 unk460; // 460
    f32 unk464; // 464
    f32 unk468; // 468
    f32 unk46C; // 46C
    f32 unk470; // 470
    s32 unk474; // 474
    s32 unk478; // 478
    s32 unk47C; // 47C
    sead::Vector3f mScale; // 480
    sead::Matrix34f mMatrix; // 48C
    f32 mSpeed; // 4BC
};
