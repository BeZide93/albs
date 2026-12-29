#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class MojJewelRockCandle;
struct S_MojJewelRockCandle_40C;

// 0x4 bytes, as far as is known
struct S_MojJewelRockCandle_40C
{
    u8 unk0[0x4];
};

// 0x444 bytes
class MojJewelRockCandle : public Actor
{
public:
    enum State {
        cState_Hide = 0,
        cState_Ignition = 1,
        cState_Fire = 2,
        cState_FadeOut = 3,
    };

    SEAD_RTTI_OVERRIDE(MojJewelRockCandle, Actor);
    MojJewelRockCandle(ActorParam* param); // 0035B338
    ~MojJewelRockCandle(); // 0035BAF8
    virtual void calc(); // 0035B210 v1C
    virtual void postCalc(s32 result); // 0035ADBC v20
    void exitHide(s32 next); // 0035AF40
    void executeIgnition(); // 0035AF74
    void enterHide(); // 0035B01C
    void enterIgnition(); // 0035B19C
    void executeHide(); // 0035B30C
    void enterFire(); // 0035B004
    void executeFire(); // 0035B2E0
    void enterFadeOut(); // 0035B10C
    void executeFadeOut(); // 0035AE0C

    StateMachine<MojJewelRockCandle> mStateMachine; // 40C
    ActorModel* mModel; // 430
    Animator* mIgnitionAnimator; // 434
    Animator* mFireAnimator; // 438
    Animator* mMaterialAnimator; // 43C
    u8 mFadeOutKind; // 440
    u8 unk441[0x3];
};

void fadeOutCandles(u8 kind); // 0035B084
bool isAnyCandleLit(); // 0035B0A8
void igniteCandles(); // 0035B0E8
