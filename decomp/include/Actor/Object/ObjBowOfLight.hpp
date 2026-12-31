#pragma once

#include "Actor/Actor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class ModelResource;
class ObjBowOfLight;
struct S_004917C0;
struct S_004917C0_;
struct S_004917C0__;
struct S_004917C0___;
struct S_ObjBowOfLight_414;

// 0x4 bytes, as far as is known
struct S_ObjBowOfLight_414
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_004917C0_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_004917C0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x30 bytes, as far as is known
struct S_004917C0__
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    s32 unk2C; // 2C
};

// 0xc bytes, as far as is known
struct S_004917C0___
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// The Bow of Light that Zelda's picture gives the player: fades in and is moved to the player by NpcZelda.
// 0x448 bytes
class ObjBowOfLight : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Appear = 1,
    };

    SEAD_RTTI_OVERRIDE(ObjBowOfLight, Actor);
    ObjBowOfLight(ActorParam* param); // 00246A50
    ~ObjBowOfLight(); // 00246E38
    virtual void calc(); // 00246918 v1C
    void enterWait(); // 00246834
    void executeWait(); // 00246A4C
    void enterAppear(); // 00246868
    void executeAppear(); // 002467EC
    void setPosition(sead::Vector3f* position); // 00246844
    void appear(sead::Vector3f* position); // 002468E8
    void hide(); // 00246A34

    ModelResource* mModelResource; // 40C
    ActorModel* mModel; // 410
    StateMachine<ObjBowOfLight> mStateMachine; // 414
    u16 mAppearTimer; // 438
    u8 unk43A[0x2];
    s32 mPictureAngleX; // 43C
    s32 mPictureAngleY; // 440
    s32 mPictureAngleZ; // 444
};

void makeMatrixXYZ(sead::Matrix34f* out, sead::Vector3f* scale, s32* angles, sead::Vector3f* position); // 004917C0

extern s32 sObjBowOfLightAngleOffset[3];
