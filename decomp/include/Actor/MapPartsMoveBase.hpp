#pragma once

#include "Actor/Actor.hpp"
#include "Actor/ActorHeap.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/TouchDelegateTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StateMachineEnemyRupeeLike.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;
class EventPlayerHost;
class MapPartsMoveBase;
class RailMover;
class RailPoint;
struct S_001B9D54;
struct S_001BA8C4;
struct S_00273FFC_0_AC;
struct S_00273FFC_0_AC_28;
struct S_00273FFC_0_AC_28_0;
struct S_00273FFC_0_AC_28_4;
struct S_00273FFC_24;
struct S_00273FFC_28;
struct S_00273FFC_54;
struct S_00273FFC_64;
struct S_00273FFC_70;
struct S_00273FFC_7C;
struct S_00273FFC_80;
struct S_00273FFC_84;
struct S_0027408C;
struct S_0027408C_C;
struct S_0027408C_C_9C;
struct S_0027408C_C_A8;
struct S_00274308;
struct S_00274308_54;
struct S_002743BC;
struct S_002743BC_54;
struct S_0027449C;
struct S_0027449C_54;
struct S_002754B0;
struct S_002754F8;
struct S_002754F8_10;
struct S_002754F8_8;
struct S_00275550;
struct S_00275550_0;
struct S_00275550_10;
struct S_00275550_4;
struct S_00275550_8;
struct S_00275550_8_9C;
struct S_00275550_8_A8;
struct S_00275550_8_AC;
struct S_00275550_C;
namespace xlink { class EventELink; }
namespace xlink { class UserInstanceELink; }

// 0xc bytes, as far as is known
struct S_001B9D54
{
    f32 unk0; // 0
    f32 unk4; // 4
    sead::Vector3f* unk8; // 8
};

// Moves along the points of a rail by a mode of its own: round and round, back and forth, or on triggers of flags.
// 0x88 bytes, as far as is known
class RailMover
{
public:
    RailMover(ActorParam* param); // 002758CC
    void enterWait(); // 0027449C
    void executeWait(); // 00275550
    void executeReverse(); // 0027408C
    void enterTurn(); // 002743BC
    void executeTurn(); // 002754F8
    void enterRest(); // 00274308
    void executeRest(); // 002754F4
    void update(); // 00275438
    void rest(); // 002754B0
    void enterRound(); // 002745BC
    void executeRound(); // 00273CF4
    void enterReverse(); // 00274730
    void enterRestRound(); // 00274C28
    void executeRestRound(); // 00274704
    void enterRestReverse(); // 00275068
    void executeRestReverse(); // 00274878
    void enterTriggerRound(); // 00275158
    void executeTriggerRound(); // 002748A4
    void enterTriggerReverse(); // 002752C8
    void executeTriggerReverse(); // 00274D0C
    void setEvent(EventPlayerHost* owner, const char* name); // 00273FFC
    void calcTransform(sead::Vector3f* scale, sead::Vector3f* rotation, sead::Vector3f* position); // 0053B0D0
    bool isAtRest(); // 0053B098
    void getPosition(sead::Vector3f* out); // 0053B348

    RailPoint* mFirstPoint; // 0
    RailPoint* mLastPoint; // 4
    RailPoint* mPoint; // 8
    RailPoint* mNextPoint; // C
    s32 mTimer; // 10
    s32 mFrames; // 14
    f32 mInvFrames; // 18
    u8 mMode; // 1C
    u8 mSpeedKind; // 1D
    u16 mWaitFrames; // 1E
    u16 mMoveFrames; // 20
    u16 mTurnFrames; // 22
    RailPoint* mSegmentStart; // 24
    RailPoint* mSegmentEnd; // 28
    f32 mRate; // 2C
    bool mIsReverse; // 30
    u8 unk31[0x3];
    ActorParam* mParam; // 34
    s8 mWaterLevel; // 38
    bool mIsTriggerMoving; // 39
    s8 mPrevFlags[2]; // 3A
    sead::Vector3f mRotation; // 3C
    sead::Vector3f mRotationStep; // 48
    EventPlayerHost* mEventOwner; // 54
    const char* mEventName; // 58
    xlink::HandleELink mEventHandle; // 5C
    StateMachine<RailMover> mStateMachine; // 64
};

// 0x18 bytes, as far as is known
struct S_00273FFC_0_AC_28_0
{
    u8 unk0[0x18];
};

// 0x8 bytes, as far as is known
struct S_001BA8C4
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x88 bytes, as far as is known
struct S_0027408C
{
    u8 unk0[0x8];
    S_0027408C_C* unk8; // 8
    S_0027408C_C* unkC; // C
    f32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    u8 unk1C; // 1C
    u8 unk1D; // 1D
    u8 unk1E[0x2];
    u16 unk20; // 20
    u16 unk22; // 22
    s32 unk24; // 24
    s32 unk28; // 28
    f32 unk2C; // 2C
    u8 unk30; // 30
    u8 unk31[0x33];
    S_00660CE8 unk64; // 64
};

// 0x4 bytes, as far as is known
struct S_0027408C_C_A8
{
    S_0027408C_C* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0027408C_C_9C
{
    S_0027408C_C* unk0; // 0
};

// 0x6c bytes, as far as is known
struct S_00274308
{
    u8 unk0[0x8];
    s32 unk8; // 8
    u8 unkC[0x18];
    s32 unk24; // 24
    s32 unk28; // 28
    f32 unk2C; // 2C
    u8 unk30; // 30
    u8 unk31[0x23];
    S_00274308_54* unk54; // 54
    const char* unk58; // 58
    xlink::EventELink* unk5C; // 5C
    s32 unk60; // 60
    u8 unk64[0x4];
    s8 unk68; // 68
    u8 unk69[0x3];
};

// 0x6c bytes, as far as is known
struct S_002743BC
{
    u8 unk0[0x8];
    s32 unk8; // 8
    u8 unkC[0x4];
    s32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    u8 unk1C[0x6];
    u16 unk22; // 22
    s32 unk24; // 24
    s32 unk28; // 28
    f32 unk2C; // 2C
    u8 unk30; // 30
    u8 unk31[0x23];
    S_002743BC_54* unk54; // 54
    const char* unk58; // 58
    xlink::EventELink* unk5C; // 5C
    s32 unk60; // 60
    u8 unk64[0x4];
    s8 unk68; // 68
    u8 unk69[0x3];
};

// 0x88 bytes, as far as is known
struct S_0027449C
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
    u8 unkC[0x4];
    s32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    u8 unk1C; // 1C
    u8 unk1D[0x1];
    u16 unk1E; // 1E
    u8 unk20[0x4];
    s32 unk24; // 24
    s32 unk28; // 28
    f32 unk2C; // 2C
    u8 unk30; // 30
    u8 unk31[0x23];
    S_0027449C_54* unk54; // 54
    const char* unk58; // 58
    xlink::EventELink* unk5C; // 5C
    s32 unk60; // 60
    S_00660CE8 unk64; // 64
};

// 0x4 bytes, as far as is known
struct S_00273FFC_64
{
    u8 unk0[0x4];
};

// 0x88 bytes, as far as is known
struct S_002754B0
{
    u8 unk0[0x4];
    f32 unk4; // 4
    f32 unk8; // 8
    u8 unkC[0x18];
    f32 unk24; // 24
    s32 unk28; // 28
    f32 unk2C; // 2C
    u8 unk30; // 30
    u8 unk31[0x33];
    S_00660CE8 unk64; // 64
};

// 0x88 bytes, as far as is known
struct S_002754F8
{
    u8 unk0[0x8];
    S_002754F8_8* unk8; // 8
    u8 unkC[0x4];
    S_002754F8_10* unk10; // 10
    s32 unk14; // 14
    u8 unk18[0x4c];
    S_00660CE8 unk64; // 64
};

// 0x78 bytes, as far as is known
struct S_00275550
{
    S_00275550_0* unk0; // 0
    S_00275550_4* unk4; // 4
    S_00275550_8* unk8; // 8
    S_00275550_C* unkC; // C
    S_00275550_10* unk10; // 10
    s32 unk14; // 14
    u8 unk18[0x4];
    u8 unk1C; // 1C
    u8 unk1D[0x7];
    S_00275550_8* unk24; // 24
    S_00275550_C* unk28; // 28
    f32 unk2C; // 2C
    u8 unk30; // 30
    u8 unk31[0x3];
    ActorParam* unk34; // 34
    u8 unk38[0x2];
    s8 unk3A; // 3A
    s8 unk3B; // 3B
    s32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
    sead::Matrix34f unk48; // 48
};

// 0xb4 bytes, as far as is known
struct S_00275550_8
{
    u8 unk0[0x40];
    s32 unk40; // 40
    u8 unk44[0x18];
    s32 unk5C; // 5C
    u8 unk60[0x34];
    s32 unk94; // 94
    u8 unk98[0x4];
    S_00275550_8_9C* unk9C; // 9C
    s32 unkA0; // A0
    u8 unkA4[0x4];
    S_00275550_8_A8* unkA8; // A8
    S_00275550_8_AC* unkAC; // AC
    u8 unkB0; // B0
    u8 unkB1; // B1
    u8 unkB2[0x2];
};

// 0x4 bytes, as far as is known
struct S_00275550_8_9C
{
    S_00275550_C* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00275550_8_A8
{
    S_00275550_C* unk0; // 0
};

// 0x20 bytes, as far as is known
struct S_00273FFC_70
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x48 bytes, as far as is known
struct S_00273FFC_7C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    f32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
};

// 0x20 bytes, as far as is known
struct S_00273FFC_24
{
    u8 unk0[0x1c];
    f32 unk1C; // 1C
};

// 0x20 bytes, as far as is known
struct S_00273FFC_28
{
    u8 unk0[0x1c];
    f32 unk1C; // 1C
};

// 0x2c bytes, as far as is known
struct S_00273FFC_0_AC
{
    u8 unk0[0x20];
    s32 unk20; // 20
    u8 unk24[0x4];
    S_00273FFC_0_AC_28* unk28; // 28
};

// 0x8 bytes, as far as is known
struct S_00273FFC_0_AC_28
{
    S_00273FFC_0_AC_28_0* unk0; // 0
    S_00273FFC_0_AC_28_4* unk4; // 4
};

// 0x24 bytes, as far as is known
struct S_00273FFC_0_AC_28_4
{
    u8 unk0[0x18];
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
};

// 0x28 bytes, as far as is known
struct S_00273FFC_54
{
    u8 unk0[0x24];
    xlink::UserInstanceELink* unk24; // 24
};

// 0xb4 bytes, as far as is known
struct S_0027408C_C
{
    u8 unk0[0x40];
    s32 unk40; // 40
    s32 unk44; // 44
    s32 unk48; // 48
    s32 unk4C; // 4C
    u8 unk50[0x44];
    s32 unk94; // 94
    u8 unk98[0x4];
    S_0027408C_C_9C* unk9C; // 9C
    s32 unkA0; // A0
    u8 unkA4[0x4];
    S_0027408C_C_A8* unkA8; // A8
    u8 unkAC[0x4];
    u8 unkB0; // B0
    u8 unkB1; // B1
    u8 unkB2[0x2];
};

// 0x44 bytes, as far as is known
struct S_00274308_54
{
    u8 unk0[0x4];
    EventPlayer unk4; // 4
};

// 0x44 bytes, as far as is known
struct S_002743BC_54
{
    u8 unk0[0x4];
    EventPlayer unk4; // 4
};

// 0x44 bytes, as far as is known
struct S_0027449C_54
{
    u8 unk0[0x4];
    EventPlayer unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_002754F8_10
{
    u8 unk0[0x4];
};

// 0xb2 bytes, as far as is known
struct S_002754F8_8
{
    u8 unk0[0xb0];
    u8 unkB0; // B0
    u8 unkB1; // B1
};

// 0x4 bytes, as far as is known
struct S_00275550_C
{
    S_00275550_C* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_00275550_0
{
    u8 unk0[0xc];
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
};

// 0x18 bytes, as far as is known
struct S_00275550_4
{
    u8 unk0[0xc];
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_00275550_10
{
    u8 unk0[0x4];
};

// 0x2c bytes, as far as is known
struct S_00275550_8_AC
{
    u8 unk0[0x20];
    s32 unk20; // 20
    u8 unk24[0x4];
    S_00275550_C* unk28; // 28
};

// 0x48 bytes, as far as is known
struct S_00273FFC_84
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
};

// 0x48 bytes, as far as is known
struct S_00273FFC_80
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    s32 unk20; // 20
    f32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
};

// A piece of the map that moves along a rail and carries who stands on it.
// 0x490 bytes
class MapPartsMoveBase : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(MapPartsMoveBase, Actor);
    MapPartsMoveBase(ActorParam* param, bool loadsNow, const sead::SafeString& folder); // 001BA8C4
    ~MapPartsMoveBase(); // 001BA9DC
    virtual void calc(); // 001BA7B0 v1C
    virtual void postCalc(s32 result); // 001B9AAC v20
    virtual void checkStart(); // 001B9A0C v4C
    virtual void updateRail(); // 001B9978 v50
    void onTouched(s32* otherId, bool isStoodOn); // 001B9C94
    void setTransform(sead::Vector3f* scale, sead::Vector3f* rotation, sead::Vector3f* position); // 001B9D54
    void load(); // 001BA1EC
    bool isPlayerBelow(); // 005299E4

    ActorModel* mModel; // 40C
    CollisionBody* mCollisionBody; // 410
    RailMover* mRailMover; // 414
    u8 mRailState; // 418
    u8 unk419[0x3];
    sead::SafeString mFolder; // 41C
    sead::FixedSafeString<64> mEventName; // 424
    ActorHeap unk470; // 470
    bool mCarriesPlayer; // 474
    bool mIsCameraShaken; // 475
    u8 unk476; // 476
    bool mIsAppeared; // 477
    u8 unk478; // 478
    bool mIsPlayerOn; // 479
    u8 unk47A; // 47A
    u8 unk47B; // 47B
    s32 mKind; // 47C
    TouchDelegate mTouchDelegate; // 480
};

inline MapPartsMoveBase::~MapPartsMoveBase()
{

}

extern s32 cActorId_MapSurfaceRoom;
extern s32 cActorId_MapSurfaceFloor;
