#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/MojSwitchHitDelegate.hpp"
#include "Actor/Object/SwitchHitKind.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class MojSwitchHit;
struct S_001C4428;
struct S_001C4428_2C;
struct S_001C48F0;
struct S_MojSwitchHit_410;
struct S_MojSwitchHit_41C;

// 0x30 bytes, as far as is known
struct S_001C4428
{
    u8 unk0[0x28];
    s32 unk28; // 28
    S_001C4428_2C* unk2C; // 2C
};

// 0x2 bytes, as far as is known
struct S_001C4428_2C
{
    u8 unk0; // 0
    s8 unk1; // 1
};

// 0x4 bytes, as far as is known
struct S_MojSwitchHit_410
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MojSwitchHit_41C
{
    u8 unk0[0x4];
};

// 0x2c bytes, as far as is known
struct S_001C48F0
{
    u8 unk0[0x10];
    sead::Vector3f* unk10; // 10
    sead::Vector3f* unk14; // 14
    sead::Vector3f* unk18; // 18
    u8 unk1C[0xc];
    s16 unk28; // 28
    s16 unk2A; // 2A
};

// Crystal switch that lights up when it is hit; the kind says whether it stays on, goes off with the next hit or by itself.
// 0x454 bytes
class MojSwitchHit : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(MojSwitchHit, Actor);
    MojSwitchHit(ActorParam* param); // 001C48F0
    ~MojSwitchHit(); // 001C4D50
    virtual void calc(); // 001C47DC v1C
    virtual void postCalc(s32 result); // 001C4410 v20
    virtual bool isInRange(); // 001C47AC v34
    void setOn(u8 isOn); // 001C4388
    bool onHit(ContactInfo* contact); // 001C4428
    void toggle(bool playsSound); // 001C4538
    void hitByBeam(bool playsSound); // 001C4508

    u8 mIsOn; // 40C
    SwitchHitKind mKind; // 40D
    u8 unk40E[0x2];
    Timer mHitCooldown; // 410
    Timer mOnTimer; // 41C
    s32 mOnFrames; // 428
    ActorModel* mModel; // 42C
    CollisionShape* mBodyShape; // 430
    CollisionShape* mHitShape; // 434
    CollisionBody* mCollisionBody; // 438
    MojSwitchHitDelegate mHitDelegate; // 43C
    s32 mColorMaterial; // 44C
    Animator* mAnimator; // 450
};
