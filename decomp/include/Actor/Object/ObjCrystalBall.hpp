#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class CollisionShape;
class ModelResource;
class ObjCrystalBall;
struct S_ObjCrystalBall_418;

// 0x4 bytes, as far as is known
struct S_ObjCrystalBall_418
{
    u8 unk0[0x4];
};

// 0x444 bytes
class ObjCrystalBall : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_TwinkleStart = 1,
        cState_Twinkle = 2,
        cState_TwinkleEnd = 3,
        cState_TwinkleReset = 4,
        cState_TwinkleLow = 5,
    };

    SEAD_RTTI_OVERRIDE(ObjCrystalBall, Actor);
    ObjCrystalBall(ActorParam* param); // 00287098
    ~ObjCrystalBall(); // 00287650
    virtual void calc(); // 00286FF8 v1C
    void enterWait(); // 00286BE0
    void executeWait(); // 00287094
    void enterTwinkleStart(); // 00286FA0
    void executeTwinkleStart(); // 00286E8C
    void enterTwinkle(); // 00286DE8
    void executeTwinkle(); // 00286BDC
    void enterTwinkleEnd(); // 00286EF8
    void executeTwinkleEnd(); // 00286D00
    void enterTwinkleReset(); // 00286F68
    void executeTwinkleReset(); // 00286E20
    void enterTwinkleLow(); // 00286F30
    void executeTwinkleLow(); // 00286D6C
    bool startTwinkle(); // 00286DAC
    bool endTwinkle(); // 00286BF8
    bool resetTwinkle(); // 00286D70
    bool stopTwinkle(); // 00286C34

    ModelResource* mModelResource; // 40C
    ActorModel* mModel; // 410
    Animator* mAnimator; // 414
    StateMachine<ObjCrystalBall> mStateMachine; // 418
    CollisionShape* mShape; // 43C
    CollisionBody* mBody; // 440
};
