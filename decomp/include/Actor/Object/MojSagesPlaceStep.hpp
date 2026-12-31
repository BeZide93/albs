#pragma once

#include "Actor/Actor.hpp"
#include "Actor/ActorHeap.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorBase;
class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class ModelResource;
class MojSagesPlaceStep;
struct S_00336564_;
struct S_0033664C_440;
struct S_0033664C_440_24;
struct S_0033664C_444;
struct S_0033664C_444_14;
struct S_003368B0_444;
struct S_003368B0_444_14;
struct S_003368E8_444;
struct S_003368E8_444_14;
struct S_003368E8_448;
struct S_003368E8_448_14;
struct S_003368E8_44C;
struct S_003368E8_44C_14;
struct S_MojSagesPlaceStep_414;

// 0x4 bytes, as far as is known
struct S_00336564_
{
    Animator* unk0; // 0
};

// 0x28 bytes, as far as is known
struct S_0033664C_440
{
    u8 unk0[0x24];
    S_0033664C_440_24* unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_0033664C_440_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x18 bytes, as far as is known
struct S_0033664C_444
{
    u8 unk0[0x14];
    S_0033664C_444_14* unk14; // 14
};

// 0xc bytes, as far as is known
struct S_003368B0_444_14
{
    u8 unk0[0x8];
    f32 unk8; // 8
};

// 0x18 bytes, as far as is known
struct S_003368E8_444
{
    u8 unk0[0x14];
    S_003368E8_444_14* unk14; // 14
};

// 0x14 bytes, as far as is known
struct S_003368E8_444_14
{
    u8 unk0[0x10];
    f32 unk10; // 10
};

// 0x18 bytes, as far as is known
struct S_003368E8_448
{
    u8 unk0[0x14];
    S_003368E8_448_14* unk14; // 14
};

// 0x14 bytes, as far as is known
struct S_003368E8_448_14
{
    u8 unk0[0x10];
    f32 unk10; // 10
};

// 0x18 bytes, as far as is known
struct S_003368E8_44C
{
    u8 unk0[0x14];
    S_003368E8_44C_14* unk14; // 14
};

// 0x14 bytes, as far as is known
struct S_003368E8_44C_14
{
    u8 unk0[0x10];
    f32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_MojSagesPlaceStep_414
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_0033664C_444_14
{
    u8 unk0[0x8];
    f32 unk8; // 8
    u8 unkC[0x4];
    f32 unk10; // 10
    f32 unk14; // 14
    u8 unk18[0x4];
    u8 unk1C; // 1C
    u8 unk1D[0x3];
};

// 0x18 bytes, as far as is known
struct S_003368B0_444
{
    u8 unk0[0x14];
    S_003368B0_444_14* unk14; // 14
};

// The steps in the place of the sages, with a place for each of the seven.
// 0x490 bytes
class MojSagesPlaceStep : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Appear = 1,
    };

    SEAD_RTTI_OVERRIDE(MojSagesPlaceStep, Actor);
    MojSagesPlaceStep(ActorParam* param); // 0033711C
    ~MojSagesPlaceStep(); // 00337ADC
    virtual void calc(); // 00336B18 v1C
    virtual void postCalc(s32 result); // 003367D0 v20
    void enterWait(); // 003368AC
    void updateDrawOrder(); // 00336920
    void executeWait(); // 00336DB0
    void appear(); // 003367F0
    bool isAppearEnd(); // 003368D4
    f32 getAnimFrame(); // 003368B0
    void enterAppear(); // 003368E8
    void executeAppear(); // 0033664C
    void createAnimator(Animator** out, const sead::SafeString& name); // 00336564

    ActorHeap mModelHeap; // 40C
    ActorHeap unk410; // 410
    StateMachine<MojSagesPlaceStep> mStateMachine; // 414
    ModelResource* mModelResource; // 438
    CollisionBody* mCollisionBody; // 43C
    ActorModel* mModel; // 440
    Animator* mAnimator; // 444
    Animator* mMaterialAnimator; // 448
    Animator* mEnergyAnimator; // 44C
    Animator* mSageAnimators[7]; // 450
    s32 mSageIds[7]; // 46C
    s32 mStairMaterial; // 488
    u16 mTurnTimer; // 48C
    bool mHasPlacedSages; // 48E
    u8 unk48F[0x1];
};

s32 func_004BD1C8(ActorBase* a0); // 004BD1C8
s32 getSageActorId(s32 index); // 004BF400
void func_004CF3AC(ActorModel* a0, s32 a1, s32 a2); // 004CF3AC

extern sead::SafeString sMojSagesPlaceStepJointNames[7];
