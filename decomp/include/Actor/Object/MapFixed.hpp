#pragma once

#include "Actor/Actor.hpp"
#include "Actor/ActorHeap.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class MapEffects;
class MapFixed;
struct S_00133D34_0;
struct S_00133D34__0;

// 0x14 bytes, as far as is known
struct S_00133D34_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_00133D34__0
{
    u8 unk0[0x4];
};

// The effects that belong to a piece of the map; they only run while they can be seen.
// 0x124 bytes, as far as is known
class MapEffects
{
public:
    void update(Actor* actor, ActorModel* model); // 00133D34
    void switchMeshes(ActorModel* model, bool isAfter); // 001340A4
    void create(Actor* actor, const sead::SafeString& name); // 001344C0

    s32 mNum; // 0
    s32 mNumMax; // 4
    s32 unk8; // 8
    u8 unkC[0x88];
    s32 unk94; // 94
    u8 unk98[0x4];
    s32 unk9C; // 9C
    s32 unkA0; // A0
    u8 unkA4[0x1c];
    s32 unkC0; // C0
    u8 unkC4[0x18];
    s32 unkDC; // DC
    s32 unkE0; // E0
    s32 unkE4; // E4
    s32 unkE8; // E8
    s32 unkEC; // EC
    u16 unkF0; // F0
    u8 unkF2[0x2];
    s32 unkF4; // F4
    u8 unkF8; // F8
    u8 unkF9; // F9
    u8 unkFA; // FA
    u8 unkFB; // FB
    u8 unkFC; // FC
    u8 unkFD; // FD
    u8 unkFE[0x4];
    u16 unk102; // 102
    s32 unk104; // 104
    s32 unk108; // 108
    u8 unk10C[0x18];
};

// A piece of the map that doesn't move and can come and go with flags.
// 0x54c bytes
class MapFixed : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(MapFixed, Actor);
    MapFixed(ActorParam* param, const sead::SafeString& folder); // 004D392C
    ~MapFixed(); // 004D39F0
    virtual void calc(); // 004D38F0 v1C
    virtual void postCalc(s32 result); // 004D2D70 v20
    virtual void createEventPlayer(); // 0013449C v3C
    void createModel(); // 004D2F20
    void setVisible(bool isVisible); // 004D2D24

    MapEffects mEffects; // 40C
    ActorModel* mModel; // 530
    Animator* mAnimator; // 534
    CollisionBody* mBody; // 538
    sead::SafeString mFolder; // 53C
    ActorHeap mModelHeap; // 544
    bool mWaitsForTag; // 548
    u8 unk549[0x3];
};

inline MapFixed::~MapFixed()
{

}
