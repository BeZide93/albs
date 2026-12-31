#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/ObjFirePillarDelegate.hpp"
#include "Gfx/EffectLightKind.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StateMachineEnemyRupeeLike.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class Collider;
class CollisionShape;
class ContactInfo;
class EffectLight;
class Light;
class LightSet;
class ModelResource;
class ObjFirePillar;
class RenderEnvironment;
struct S_0024714C_2C;
struct S_0026F8D4_50;
struct S_0026F8D4_58;
struct S_0026FC20;
struct S_0026FC20_;
struct S_ObjFirePillar_410;
struct S_ObjFirePillar_41C;
struct S_ObjFirePillar_428;
struct S_ObjFirePillar_430;
namespace sead { class Heap; }

// 0x74 bytes, as far as is known
struct S_ObjFirePillar_41C
{
    u8 unk0[0x6c];
    sead::SafeString unk6C; // 6C
};

// 0x4 bytes, as far as is known
struct S_ObjFirePillar_410
{
    u8 unk0[0x4];
};

// A short light for a hit, a fire or a treasure, one at a time: more important kinds take over. States: 0 Sleep, 1 FadeIn, 2 Loop, 3 FadeOut, 4 Manual.
// 0x74 bytes, as far as is known
class EffectLight
{
public:
    EffectLight(); // 0026FCE8
    void start(EffectLightKind kind, sead::Vector3f* position); // 0026F4EC
    void start(EffectLightKind kind, s32* ownerId, sead::Vector3f* position); // 0026FC20
    void setPosition(EffectLightKind kind, s32* ownerId, sead::Vector3f* position); // 0026F748
    void initialize(ModelResource* resource, sead::Heap* heap, s32 a3); // 0026F2F4
    void enterSleep(); // 0026F78C
    void calc(); // 0026F910
    bool apply(RenderEnvironment* environment, s32 lightSetIndex, s32 lightIndex, sead::Matrix34f* leftView, sead::Matrix34f* rightView); // 0026FB60
    void turnOffIfNew(); // 0026F4D8
    void stop(); // 0026FB30
    Light* setFromEffect(sead::Vector3f* position); // 0026F16C
    void addTarget(sead::Vector3f* position); // 0026F8D4
    void enterFadeIn(); // 0026F81C
    void executeFadeIn(); // 0026F550
    void enterLoop(); // 0026F788
    void executeLoop(); // 0026FCC0
    void enterFadeOut(); // 0026F8D0
    void executeFadeOut(); // 0026F67C
    void enterManual(); // 0026F8A4
    void executeManual(); // 0026F654

    LightSet* mSources; // 0
    LightSet* mLights; // 4
    EffectLightKind mKind; // 8
    u8 unk9[0x3];
    StateMachine<EffectLight> mStateMachine; // C
    s8 mLightIndices[16]; // 30
    s32 mOwnerId; // 40
    sead::Vector3f mPosition; // 44
    sead::PtrArrayImpl mTargets; // 50
    sead::Vector3f* mTargetBuffer[4]; // 5C
    f32 mSpread; // 6C
    bool mIsInitialized; // 70
    bool mIsOff; // 71
    bool mIsSetByEffect; // 72
    bool mIsApplied; // 73
};

// 0x4 bytes, as far as is known
struct S_0026F8D4_58
{
    sead::Vector3f* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0026F8D4_50
{
    u8 unk0[0x4];
};

// 0x74 bytes, as far as is known
struct S_0026FC20
{
    u8 unk0[0x8];
    s8 unk8; // 8
    u8 unk9[0x3];
    S_00660BA4_ unkC; // C
    u8 unk30[0x10];
    s32 unk40; // 40
    s32 unk44; // 44
    s32 unk48; // 48
    s32 unk4C; // 4C
    u8 unk50[0x22];
    u8 unk72; // 72
    u8 unk73[0x1];
};

// 0x4 bytes, as far as is known
struct S_0026FC20_
{
    s32 unk0; // 0
};

// 0x2 bytes, as far as is known
struct S_0024714C_2C
{
    u8 unk0[0x1];
    u8 unk1; // 1
};

// 0x8 bytes, as far as is known
struct S_ObjFirePillar_430
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_ObjFirePillar_428
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// The pillar of the fire rod; on levels 1 and 2 it moves on along the ground.
// 0x4e0 bytes
class ObjFirePillar : public Actor
{
public:
    enum State {
        cState_Sleep = 0,
        cState_Launch = 1,
        cState_Upper = 2,
        cState_Fadeout = 3,
        cState_Erase = 4,
    };

    SEAD_RTTI_OVERRIDE(ObjFirePillar, Actor);
    ObjFirePillar(ActorParam* param); // 00248370
    ~ObjFirePillar(); // 00248CF8
    virtual void calc(); // 00248280 v1C
    virtual void postCalc(s32 result); // 00247434 v20
    bool onHit(ContactInfo* contact); // 0024714C
    void executeSleep(); // 002472B0
    void enterSleep(); // 002476B0
    void updateMove(); // 00247830
    bool onCollision(ContactInfo* contact); // 00247F58
    bool onCeiling(ContactInfo* contact); // 002481F0
    void enterLaunch(); // 002476E4
    void executeLaunch(); // 002473B0
    void enterUpper(); // 002476E0
    void executeUpper(); // 002472C4
    void enterFadeout(); // 00247E7C
    void executeFadeout(); // 0024754C
    void enterErase(); // 00247678
    void executeErase(); // 002472AC
    void startFadeout(); // 00248344
    void updateCeiling(); // 00246FD0

    s8 mLevel; // 40C
    u8 unk40D[0x1];
    u16 unk40E; // 40E
    StateMachine<ObjFirePillar> mStateMachine; // 410
    ActorModel* mModel; // 434
    Animator* mMaterialAnimator; // 438
    Animator* mFadeAnimator; // 43C
    Animator* mAnimator; // 440
    CollisionShape* mShape; // 444
    Collider* mCollider0; // 448
    Collider* mCollider1; // 44C
    sead::Vector3f mScale; // 450
    f32 mLaunchCurve[3]; // 45C
    sead::Vector3f mShapeSize; // 468
    ObjFirePillarDelegate mCollisionDelegate; // 474
    ObjFirePillarDelegate mCeilingDelegate; // 484
    ObjFirePillarDelegate mHitDelegate; // 494
    sead::Vector3f mFloorMove; // 4A4
    f32 mHeightRate; // 4B0
    f32 mTargetHeightRate; // 4B4
    f32 mLaunchY; // 4B8
    f32 mContactY; // 4BC
    bool mHasTouchedGround; // 4C0
    bool mTouchesGround; // 4C1
    u8 mAirFrames; // 4C2
    bool mIsMoving; // 4C3
    sead::Vector3f mSlopePosition; // 4C4
    sead::Vector3f mSlopeNormal; // 4D0
    bool mIsOnSlope; // 4DC
    u8 unk4DD[0x1];
    u16 mLightKind; // 4DE
};

extern s32 cActorId_MojCrossBoard;
extern s32 cActorId_MojIcePillar;
extern s32 sObjFirePillarWaveSpeed;
