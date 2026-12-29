#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojArrowWallDelegate.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class MojArrowWall;
struct S_001BD460;
struct S_MojArrowWall_40C;
struct S_MojArrowWall_438;
struct S_MojArrowWall_444;

// 0x4 bytes, as far as is known
struct S_MojArrowWall_40C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MojArrowWall_438
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MojArrowWall_444
{
    u8 unk0[0x4];
};

// 0x2a bytes, as far as is known
struct S_001BD460
{
    u8 unk0[0x28];
    u16 unk28; // 28
};

// Wall that shoots an arrow every so often, or whenever its flag is switched on.
// 0x470 bytes
class MojArrowWall : public Actor
{
public:
    enum State {
        cState_WaitShot = 0,
        cState_PrepareShot = 1,
        cState_Vibration = 2,
        cState_WaitSwitchOn = 3,
    };

    SEAD_RTTI_OVERRIDE(MojArrowWall, Actor);
    MojArrowWall(ActorParam* param); // 001BD460
    ~MojArrowWall(); // 001BDD68
    virtual void calc(); // 001BD314 v1C
    void executeWaitShot(); // 001BD054
    void playAnim(); // 001BD088
    void enterWaitShot(); // 001BD260
    void enterPrepareShot(); // 001BD2E8
    void executePrepareShot(); // 001BD154
    void enterVibration(); // 001BD2C0
    void executeVibration(); // 001BD120
    void enterWaitSwitchOn(); // 001BD310
    void executeWaitSwitchOn(); // 001BD288
    bool filterHit(ContactInfo* contact); // 001BCF78

    StateMachine<MojArrowWall> mStateMachine; // 40C
    ActorModel* mModel; // 430
    Animator* mAnimator; // 434
    Timer mStateTimer; // 438
    Timer mAnimDelay; // 444
    bool mIsSwitched; // 450
    bool mWasFlagOn; // 451
    u8 unk452[0x2];
    CollisionBody* mCollisionBody; // 454
    CollisionShape* mBodyShape; // 458
    CollisionShape* mHitShape; // 45C
    MojArrowWallDelegate mHitFilter; // 460
};
