#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/TridentAttack.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Collider;
class CollisionShape;
class ContactInfo;
class ObjMediumGanonTrident;
struct S_0039E0FC_430;
struct S_0039E0FC_434;
struct S_0039E0FC__34;
struct S_0048B620;
struct S_ObjMediumGanonTrident_40C;
struct S_ObjMediumGanonTrident_428;
struct S_ObjMediumGanonTrident_4A0;
struct S_ObjMediumGanonTrident_4D8;
struct S_ObjMediumGanonTrident_4E4;
struct S_ObjMediumGanonTrident_4F0;
struct S_ObjMediumGanonTrident_4FC;
class Shadow;

// 0x10 bytes, as far as is known
struct S_0048B620
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_ObjMediumGanonTrident_4A0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjMediumGanonTrident_40C
{
    u8 unk0[0x4];
};

// 0x30 bytes, as far as is known
struct S_0039E0FC_430
{
    u8 unk0[0x24];
    sead::Vector3f unk24; // 24
};

// 0x30 bytes, as far as is known
struct S_0039E0FC_434
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_ObjMediumGanonTrident_4F0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjMediumGanonTrident_4D8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjMediumGanonTrident_4FC
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_ObjMediumGanonTrident_428
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_ObjMediumGanonTrident_4E4
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_0039E0FC__34
{
    u8 unk0[0xa];
    u16 unkA; // A
};

// Yuga Ganon's trident: held by the boss, or thrown across the arena and back.
// 0x53c bytes
class ObjMediumGanonTrident : public Actor
{
public:
    enum State {
        cState_Parent = 0,
        cState_ThrowAttack = 1,
        cState_Hide = 2,
        cState_FadeHide = 3,
    };

    SEAD_RTTI_OVERRIDE(ObjMediumGanonTrident, Actor);
    ObjMediumGanonTrident(ActorParam* param); // 0039E924
    ~ObjMediumGanonTrident(); // 0039F0EC
    virtual void calc(); // 0039DE38 v1C
    void updateModel(); // 0039D5C8
    void setAttack(TridentAttack attack, s32 frames); // 0039DC1C
    void updateCollision(); // 0039E1DC
    void enterParent(); // 0039D568
    void executeParent(); // 0039D358
    void exitParent(s32 next); // 0039D514
    void enterThrowAttack(); // 0039DCB4
    void executeThrowAttack(); // 0039D760
    void enterHide(); // 0039D504
    void executeHide(); // 0039E1D8
    void exitHide(s32 next); // 0039D468
    void enterFadeHide(); // 0039DC90
    void executeFadeHide(); // 0039D478
    void exitFadeHide(s32 next); // 0039DC80
    bool tryCatch(); // 0039DF7C
    bool onAttackContact(ContactInfo* contact); // 0039E0FC
    bool filterAttack(ContactInfo* contact); // 0039D304
    bool onSwordContact(ContactInfo* contact); // 0039D224
    bool onWallContact(ContactInfo* contact); // 0039DE10
    void setAlpha(f32 alpha); // 0039D434
    void checkSwordContact(); // 0039DDC4

    StateMachine<ObjMediumGanonTrident> mStateMachine; // 40C
    Collider* mCollider; // 430
    CollisionShape* mShape; // 434
    Shadow* mShadow; // 438
    sead::Vector3f mPrevTipPosition; // 43C
    sead::Vector3f mPrevCenter; // 448
    sead::Vector3f mThrowStart; // 454
    sead::Vector3f mThrowTarget; // 460
    u8 unk46C[0xc];
    sead::Vector3f mHitPosition; // 478
    sead::Vector3f mWallCorrection; // 484
    sead::Vector3f mArenaCenter; // 490
    TridentAttack mAttack; // 49C
    s32 mThrowPhase; // 4A0
    ContactDelegate mFilterDelegate; // 4A4
    ContactDelegate mSwordDelegate; // 4B4
    ContactDelegate mAttackDelegate; // 4C4
    ActorModel* mModel; // 4D4
    Timer mRecoilTimer; // 4D8
    Timer mAttackTimer; // 4E4
    Timer mStateTimer; // 4F0
    Timer mGuardTimer; // 4FC
    bool mChecksContacts; // 508
    bool mHasHit; // 509
    u8 unk50A[0x2];
    ContactDelegate mWallDelegate; // 50C
    sead::Quatf mRotation; // 51C
    sead::Quatf mTargetRotation; // 52C
};

void slerp(sead::Quatf* out, sead::Quatf* from, sead::Quatf* to, f32 rate); // 0048B330
void makeQuat(sead::Quatf* out, sead::Vector3f* axis, f32 angle); // 0048B57C
void makeQuat(sead::Quatf* out, sead::Vector3f* axis, s32 angle); // 0048B5D4
void multiplyQuat(sead::Quatf* out, sead::Quatf* a, sead::Quatf* b); // 0048B620
void makeQuat(sead::Quatf* out, f32 angleX, f32 angleY, f32 angleZ); // 0048B680
void makeQuat(sead::Quatf* out, s32 angleX, s32 angleY, s32 angleZ); // 0048B740

extern s32 sTridentSpin;
extern sead::Vector3f sTridentThrowTip;
extern sead::Vector3f sTridentThrowEnd;
extern sead::Vector3f sTridentSwingTip;
extern sead::Vector3f sTridentSwingEnd;
extern sead::Vector3f sTridentHeldTip;
extern sead::Vector3f sTridentHeldEnd;
extern sead::Vector3f sTridentTip;
extern sead::Vector3f sTridentEnd;
