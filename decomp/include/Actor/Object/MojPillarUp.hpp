#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class CollisionShape;
class MojPillarUp;
struct S_MojPillarUp_40C;

// 0x4 bytes, as far as is known
struct S_MojPillarUp_40C
{
    u8 unk0[0x4];
};

// A pillar that comes up around the player and goes down once the player is 4 units away (4.5 for the large one).
// 0x440 bytes
class MojPillarUp : public Actor
{
public:
    enum State {
        cState_Ready = 0,
        cState_Up = 1,
        cState_Wait = 2,
        cState_Down = 3,
        cState_Erase = 4,
    };

    SEAD_RTTI_OVERRIDE(MojPillarUp, Actor);
    MojPillarUp(ActorParam* param); // 00175108
    ~MojPillarUp(); // 00175690
    virtual void calc(); // 00174EB0 v1C
    void executeReady(); // 001747E8
    void enterReady(); // 00174CC4
    void enterUp(); // 00174818
    void executeUp(); // 00174DB4
    void enterWait(); // 00174BE4
    void executeWait(); // 00175024
    void enterDown(); // 001749FC
    void executeDown(); // 00174F28
    void enterErase(); // 00174C04
    void executeErase(); // 001747E4

    StateMachine<MojPillarUp> mStateMachine; // 40C
    ActorModel* mModel; // 430
    Animator* mAnimator; // 434
    CollisionBody* mBody; // 438
    CollisionShape* mShape; // 43C
};

extern s32 cActorId_MojPillarUpL;
extern sead::SafeString sMojPillarUpAnimNames[2];
