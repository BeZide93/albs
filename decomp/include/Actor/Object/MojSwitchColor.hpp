#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColorContactDelegate.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;
class CollisionShape;
class CollisionShapeCylinder;
class ContactInfo;
class MojSwitchColor;
struct S_0027E7E4;
struct S_MojSwitchColor_40C;
class Timer;

// Counts frames up to a length; it runs while mTime is less than mDuration.
// 0xc bytes, as far as is known
class Timer
{
public:
    Timer() : mTime(0), mDuration(0), mRate(1.0f) {}
    Timer(u32 duration) { start(duration); }
    Timer(u32 duration, f32 rate) : mTime(0), mDuration(duration), mRate(rate) {}
    void start(u32 duration) { mDuration = duration; mRate = duration == 0 ? 0.0f : 1.0f / duration; mTime = 0; }
    u32 mTime; // 0
    u32 mDuration; // 4
    f32 mRate; // 8
};

// 0x154 bytes, as far as is known
struct S_0027E7E4
{
    u16 unk0; // 0
    u8 unk2[0x2];
    s32 unk4; // 4
    u8 unk8[0x18];
    u16 unk20; // 20
    u8 unk22[0x2];
    s32 unk24; // 24
    s32 unk28; // 28
    u8 unk2C[0xc0];
    f32 unkEC; // EC
    s32 unkF0; // F0
    u8 unkF4[0x4];
    f32 unkF8; // F8
    s32 unkFC; // FC
    u8 unk100[0x4];
    f32 unk104; // 104
    s32 unk108; // 108
    u8 unk10C[0x4];
    f32 unk110; // 110
    s32 unk114; // 114
    u8 unk118[0x4];
    f32 unk11C; // 11C
    s32 unk120; // 120
    u8 unk124[0x4];
    f32 unk128; // 128
    s32 unk12C; // 12C
    u8 unk130[0x10];
    s32 unk140; // 140
    u8 unk144[0x4];
    s32 unk148; // 148
    u8 unk14C[0x4];
    s32 unk150; // 150
};

// 0x4 bytes, as far as is known
struct S_MojSwitchColor_40C
{
    u8 unk0[0x4];
};

// The switch that raises and lowers the red and blue blocks; its flag is on while it is red.
// 0x440 bytes
class MojSwitchColor : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(MojSwitchColor, Actor);
    MojSwitchColor(ActorParam* param); // 0027EC18
    ~MojSwitchColor(); // 0027EEC4
    virtual void calc(); // 0027EBC4 v1C
    virtual void postCalc(s32 result); // 0027E864 v20
    void setColor(u8 color); // 0027E7E4
    bool onHit(ContactInfo* contact); // 0027E91C
    void toggle(bool playsSound); // 0027EA34
    void hitByBeam(bool playsSound); // 0027EA00

    Timer mTimer; // 40C
    u8 mColor; // 418
    u8 unk419[0x3];
    ActorModel* mModel; // 41C
    CollisionShape* mShape; // 420
    CollisionShapeCylinder* mHitShape; // 424
    CollisionBody* mCollisionBody; // 428
    MojSwitchColorContactDelegate mOwnContactDelegate; // 42C
    s32 mColorMaterial; // 43C
};
