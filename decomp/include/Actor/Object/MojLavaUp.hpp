#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojLavaUpDelegate.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class Collider;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class MojLavaUp;
struct S_00191EC4;
struct S_0050A00C;
struct S_0050A00C_2C;
struct S_0050AC74;
struct S_MojLavaUp_418;
struct S_MojLavaUp_43C;
struct S_MojLavaUp_44C;

// 0x4 bytes, as far as is known
struct S_MojLavaUp_418
{
    u8 unk0[0x4];
};

// 0x30 bytes, as far as is known
struct S_0050A00C
{
    u8 unk0[0x28];
    s32 unk28; // 28
    S_0050A00C_2C* unk2C; // 2C
};

// 0x2 bytes, as far as is known
struct S_0050A00C_2C
{
    u8 unk0[0x1];
    u8 unk1; // 1
};

// 0x4 bytes, as far as is known
struct S_MojLavaUp_44C
{
    u8 unk0[0x4];
};

// 0x62 bytes, as far as is known
struct S_MojLavaUp_43C
{
    u8 unk0[0x21];
    u8 unk21; // 21
    u8 unk22[0x3f];
    u8 unk61; // 61
};

// 0xc bytes, as far as is known
struct S_00191EC4
{
    f32 unk0; // 0
    u8 unk4[0x4];
    f32 unk8; // 8
};

// 0x52 bytes, as far as is known
struct S_0050AC74
{
    u8 unk0[0x28];
    u16 unk28; // 28
    s16 unk2A; // 2A
    u8 unk2C[0x24];
    s16 unk50; // 50
};

// A pillar of lava that comes up again and again; the ice rod turns it into a step for a while.
// 0x47c bytes
class MojLavaUp : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Prepare = 1,
        cState_Up = 2,
        cState_Down = 3,
        cState_Freeze = 4,
        cState_Melt = 5,
    };

    SEAD_RTTI_OVERRIDE(MojLavaUp, Actor);
    MojLavaUp(ActorParam* param); // 0050AC74
    ~MojLavaUp(); // 0050B600
    virtual void calc(); // 0050A750 v1C
    void executePrepare(); // 00509F30
    bool onHit(ContactInfo* contact); // 0050A00C
    void exitWait(s32 next); // 0050A2A0
    void enterWait(); // 0050A408
    void enterPrepare(); // 0050A4F0
    void executeWait(); // 0050AC3C
    void enterUp(); // 00509E6C
    void executeUp(); // 0050A500
    void enterDown(); // 0050A2B0
    void executeDown(); // 0050A95C
    void exitDown(s32 next); // 0050A0B8
    void enterFreeze(); // 0050A434
    void executeFreeze(); // 00509E24
    void enterMelt(); // 0050A344
    void executeMelt(); // 0050AB40
    void exitMelt(s32 next); // 0050A16C
    void end(); // 00509FA0
    static sead::Vector3f* getSize(); // 0058C364
    void melt(); // 00509F0C

    ActorModel* mModel; // 40C
    Animator* mAnimator; // 410
    Animator* mMaterialAnimator; // 414
    StateMachine<MojLavaUp> mStateMachine; // 418
    Collider* mCollider; // 43C
    CollisionBody* mBody; // 440
    CollisionShape* mShape; // 444
    CollisionShape* mHitShape; // 448
    Timer mUpTimer; // 44C
    f32 mHeight; // 458
    f32 mModelScaleY; // 45C
    s32 mWaitFrames; // 460
    bool mIsHitByIce; // 464
    u8 unk465; // 465
    bool mIsEnded; // 466
    bool mIsPushedDown; // 467
    bool mIsCrossBattle; // 468
    u8 unk469[0x3];
    MojLavaUpDelegate mHitDelegate; // 46C
};

extern s32 cActorId_584;
extern sead::SafeString sMojLavaUpAnimNames[2];
extern sead::SafeString sMojLavaUpMaterialAnimNames[3];
extern sead::Vector3f sMojLavaUpSize;
extern sead::Vector3f sMojLavaUpHitSize;
extern sead::Vector3f sMojLavaUpTallSize;
extern sead::Vector3f sMojLavaUpShapeOffset;
