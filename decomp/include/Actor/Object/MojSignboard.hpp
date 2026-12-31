#pragma once

#include "Actor/Object/MojSignboardDelegate.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Sound/SoundLink.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorModel;
class ActorParam;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class Event;
class HitInfo;
class ModelResource;
class MojSignboard;
struct S_001C2BA8;
struct S_001C2DF8;
struct S_001C2FE4;
struct S_001C3054;
struct S_001C30D8;
struct S_001C3230;
struct S_001C3230_7B8;
struct S_001C33C0;
struct S_001C3CA4;
struct S_001C3CA4_7B0;
struct S_001C3CA4_7B4;
struct S_004D7F70;
struct S_MojSignboard_788;
class Shadow;

// 0x7ac bytes, as far as is known
struct S_001C2BA8
{
    u8 unk0[0x788];
    StateMachine<MojSignboard> unk788; // 788
};

// 0x834 bytes, as far as is known
struct S_001C2DF8
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0x3e0];
    s32 unk7BC; // 7BC
    u8 unk7C0[0x2c];
    u16 unk7EC; // 7EC
    u8 unk7EE[0x2];
    f32 unk7F0; // 7F0
    f32 unk7F4; // 7F4
    f32 unk7F8; // 7F8
    f32 unk7FC; // 7FC
    u8 unk800[0x4];
    s32 unk804; // 804
    u8 unk808[0x14];
    s32 unk81C; // 81C
    u8 unk820[0x10];
    s32 unk830; // 830
};

// 0x7f4 bytes, as far as is known
struct S_001C2FE4
{
    u8 unk0[0x7bc];
    s32 unk7BC; // 7BC
    u8 unk7C0[0x30];
    f32 unk7F0; // 7F0
};

// 0x7c0 bytes, as far as is known
struct S_001C3054
{
    u8 unk0[0x7b0];
    s32 unk7B0; // 7B0
    u8 unk7B4[0x8];
    s32 unk7BC; // 7BC
};

// 0x7c4 bytes, as far as is known
struct S_001C30D8
{
    u8 unk0[0x7b0];
    s32 unk7B0; // 7B0
    u8 unk7B4[0xc];
    Shadow* unk7C0; // 7C0
};

// 0x7ec bytes, as far as is known
struct S_001C3230
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0xc];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x20];
    s32 unk40C; // 40C
    u8 unk410[0x3a8];
    S_001C3230_7B8* unk7B8; // 7B8
    u8 unk7BC[0x4];
    Shadow* unk7C0; // 7C0
    u8 unk7C4[0x20];
    f32 unk7E4; // 7E4
    f32 unk7E8; // 7E8
};

// 0x4 bytes, as far as is known
struct S_001C3230_7B8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MojSignboard_788
{
    u8 unk0[0x4];
};

// 0x864 bytes, as far as is known
struct S_001C33C0
{
    u8 unk0[0x4];
    S_001119F4__BC unk4; // 4
    u8 unk834[0xc];
    f32 unk840; // 840
    f32 unk844; // 844
    S_004D7F70* unk848; // 848
    u8 unk84C[0x2];
    u8 unk84E; // 84E
    u8 unk84F; // 84F
    u8 unk850[0x4];
    S_001119F4__CC unk854; // 854
    S_001119F4__C4 unk85C; // 85C
};

// 0x7f4 bytes, as far as is known
struct S_001C3CA4
{
    u8 unk0[0x788];
    StateMachine<MojSignboard> unk788; // 788
    u8 unk7AC[0x4];
    S_001C3CA4_7B0* unk7B0; // 7B0
    S_001C3CA4_7B4* unk7B4; // 7B4
    u8 unk7B8[0x8];
    Shadow* unk7C0; // 7C0
    u8 unk7C4[0x2c];
    f32 unk7F0; // 7F0
};

// 0x15c bytes, as far as is known
struct S_001C3CA4_7B0
{
    u8 unk0[0x158];
    s32 unk158; // 158
};

// 0x15c bytes, as far as is known
struct S_001C3CA4_7B4
{
    u8 unk0[0x158];
    s32 unk158; // 158
};

// Sign to read, which can be cut in two, burned and broken.
// 0x864 bytes
class MojSignboard : public TalkActor
{
public:
    enum State {
        cState_Normal = 0,
        cState_Cut = 1,
        cState_Fire = 2,
        cState_Broken = 3,
        cState_Delete = 4,
    };

    SEAD_RTTI_OVERRIDE(MojSignboard, TalkActor);
    MojSignboard(ActorParam* param); // 001C3D30
    ~MojSignboard(); // 001C433C
    virtual void calc(); // 001C3348 v1C
    virtual void onEventCalc(Event* event); // 001C3118 v28
    virtual void initModelMaterial(); // 004D021C v40
    virtual s32 getAction(ActionInfo* info); // 0052B294 v4C
    virtual s32 startAction(ActionInfo* info); // 001C2B80 v50
    virtual s32 getTalkPosition(sead::Vector3f* out); // 0052B2BC v60
    virtual void onSpeakStart(); // 001C3C2C v64
    virtual void onTalkEnd(); // 001C2DD8 v74
    void executeNormal(); // 001C2BC4
    void enterNormal(); // 001C3114
    bool onHit(ContactInfo* contact); // 001C332C
    void enterCut(); // 001C2DF8
    void executeCut(); // 001C33C0
    void enterFire(); // 001C2FE4
    void executeFire(); // 001C3CA4
    void enterBroken(); // 001C3054
    void executeBroken(); // 001C2BA8
    void enterDelete(); // 001C30D8
    void executeDelete(); // 001C2BC0
    void updateModels(); // 001C3230

    StateMachine<MojSignboard> mStateMachine; // 788
    ModelResource* mModelResource; // 7AC
    ActorModel* mModels[2]; // 7B0
    CollisionShape* mShape; // 7B8
    CollisionBody* mCollisionBody; // 7BC
    Shadow* mShadow; // 7C0
    HitInfo* mHitInfo; // 7C4
    MojSignboardDelegate mHitDelegate; // 7C8
    sead::Vector3f mShadowScale; // 7D8
    f32 mInteractHeight; // 7E4
    f32 mInteractDistance; // 7E8
    u16 mCutDelay; // 7EC
    u8 unk7EE[0x2];
    f32 mAlpha; // 7F0
    f32 mAlphaStep; // 7F4
    f32 mBounceSpeed; // 7F8
    f32 mUpperVelocityY; // 7FC
    f32 mUpperSpeed; // 800
    s32 mWobbleVelocity; // 804
    s32 mWobbleAngle; // 808
    s32 mPartAngularVelocity[2]; // 80C
    s32 mPartAngleX[2]; // 814
    s32 mPartAngleY[2]; // 81C
    s32 mPartAngleZ[2]; // 824
    s32 mPartDirections[2]; // 82C
    sead::Vector3f mPartPositions[2]; // 834
    u16 mHitCooldown; // 84C
    bool mIsWobbleEnded; // 84E
    bool mHasFallenOver; // 84F
    bool mIsPlayerScaled; // 850
    bool mIsReadable; // 851
    u8 unk852[0x2];
    xlink::HandleELink mUpperSmokeEffect; // 854
    xlink::HandleELink mLowerSmokeEffect; // 85C
};

extern s32 cActorId_MojSignboardRental;
