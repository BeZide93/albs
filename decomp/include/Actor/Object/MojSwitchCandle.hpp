#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchCandleDelegate.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Collider;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class MojSwitchCandle;
struct S_002C8C3C_2C;
struct S_MojSwitchCandle_40C;
struct S_MojSwitchCandle_448;

// 0x4 bytes, as far as is known
struct S_MojSwitchCandle_40C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002C8C3C_2C
{
    u8 unk0[0x1];
    s8 unk1; // 1
    u8 unk2[0x1];
    s8 unk3; // 3
};

// 0x2d8 bytes, as far as is known
struct S_MojSwitchCandle_448
{
    u8 unk0[0x2d7];
    u8 unk2D7; // 2D7
};

// A torch that works as a switch: its flag is on while it burns, and it goes out by itself after 600 frames unless it is made to stay lit.
// 0x47c bytes
class MojSwitchCandle : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Burn = 1,
    };

    SEAD_RTTI_OVERRIDE(MojSwitchCandle, Actor);
    MojSwitchCandle(ActorParam* param); // 002C948C
    ~MojSwitchCandle(); // 002C9B54
    virtual void calc(); // 002C9180 v1C
    virtual void postCalc(s32 result); // 002C8DA0 v20
    virtual bool isInRange(); // 002C8FC8 v34
    bool onHit(ContactInfo* contact); // 002C8C3C
    void enterWait(); // 002C8F38
    void updateGroundColor(); // 002C900C
    bool onFireContact(ContactInfo* contact); // 002C9314
    void executeWait(); // 002C945C
    void enterBurn(); // 002C8E24
    void executeBurn(); // 002C93B8
    void putOut(); // 002C9104

    StateMachine<MojSwitchCandle> mStateMachine; // 40C
    ActorModel* mModel; // 430
    CollisionShape* mBodyShape; // 434
    CollisionShape* mHitShape; // 438
    CollisionShape* mFireShape; // 43C
    Collider* mCollider; // 440
    CollisionBody* mCollisionBody; // 444
    Actor* mGroundColor; // 448
    u8 mStaysLit; // 44C
    u8 unk44D[0x3];
    xlink::HandleELink mFireEffect; // 450
    MojSwitchCandleDelegate mHitDelegate; // 458
    MojSwitchCandleDelegate mFireDelegate; // 468
    bool mIsBurning; // 478
    bool mIsLocked; // 479
    bool mWasLitByFlag; // 47A
    u8 unk47B[0x1];
};

bool changeCandleState(StateMachine<MojSwitchCandle>* stateMachine, s8 state); // 006636BC
