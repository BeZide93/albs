#pragma once

#include "Actor/Actor.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjWinderDelegate.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ActorProfile;
class ByamlIter;
class Collider;
class ColliderAttr;
class CollisionShape;
class ContactInfo;
class HitAttr;
class HitInfo;
class ObjWinder;
class ObjWinderSegment;
struct S_00517BE0;
struct S_00517BE0_C84;
struct S_0066BBD4;
struct S_0066BBD4_18;
struct S_0066BBD4_20;
struct S_ObjWinder_C80;
struct S_ObjWinder_CB8;
struct S_ObjWinder_CC4;
struct S_ObjWinder_CD0;
struct S_ObjWinder_CD8;
struct S_ObjWinder_CE8;

// Read from the map's file (byaml): SRT (scale, rotation, position), UNQ (number of the placement), SER (number of its removed flag), TYP, ARG (args, flags 0 and 1, rail), FLG (flags that make it appear and go away), LNK (links), CLP (room), RIL (rails), NME (model).
// 0x2c4 bytes, as far as is known
class ActorParam
{
public:
    ActorParam(); // 002DFFC0
    bool isEraseFlagOn(); // 00547538
    bool isAppearFlagOn(); // 00547B20
    bool isFlagOn(s32 index); // 00547B48
    s32 getActorId(); // 00547724
    bool isRespawning(); // 00547AC4
    bool isRemoved(); // 005474CC
    bool isRoomSpawn(); // 005474F0
    bool isAreaSpawn(); // 00547550
    bool isHiddenByFlags(); // 00547578
    bool loadArgs(ByamlIter* iter); // 0027ACA4
    bool loadLinks(ByamlIter* iter); // 0027B58C
    bool loadRails(ByamlIter* iter); // 0027B680
    bool isInRoom(s32 room); // 005478B0
    void reset(); // 002DFF7C
    void markRemoved(); // 00547514
    bool usesSmallHeap(s32 actorId); // 00547904
    bool isMass(); // 00547AE8
    s32 getModelNameFile(sead::FixedSafeString<256>* outFile); // 00547640
    s32 getModelNameLabel(sead::FixedSafeString<256>* outLabel); // 00547730
    void copyTo(ActorParam* dest, s32 actorId); // 00547884
    ActorParam* addCopyToMap(s32 actorId); // 00547994
    bool hasShapeTable(); // 00547B0C

    ActorProfile* mProfile; // 0
    sead::Vector3f mPosition; // 4
    sead::Vector3f mScale; // 10
    s32 mAngleX; // 1C
    s32 mAngleY; // 20
    s32 mAngleZ; // 24
    s16 mArgs[4]; // 28
    u8 mFlagKinds[2]; // 30
    u16 mFlagNums[2]; // 32
    u8 mAppearFlagKind; // 36
    u8 mEraseFlagKind; // 37
    u16 mAppearFlagNum; // 38
    u16 mEraseFlagNum; // 3A
    u8 mRailMode; // 3C
    u8 mRailSpeedKind; // 3D
    u16 mRailWaitFrames; // 3E
    u16 mRailTurnFrames; // 40
    u16 mRailMoveFrames; // 42
    f32 mFloatArg; // 44
    s32 mPlacementType; // 48
    s32 mParentId; // 4C
    s16 mRoom; // 50
    s16 mPlacedRoom; // 52
    s16 mPlacementId; // 54
    s16 mSerial; // 56
    u8 mLinkCount; // 58
    u8 mRailCount; // 59
    s16 mLinks[288]; // 5A
    u8 unk29A[0x2];
    s32 mRails[8]; // 29C
    sead::SafeString* mModelName; // 2BC
    u8 unk2C0[0x4];
};

// 0x2c bytes, as far as is known
struct S_ObjWinder_CC4
{
    u8 unk0[0x24];
    sead::SafeString unk24; // 24
};

// One of the segments behind the head of a Winder.
// 0x24 bytes, as far as is known
class ObjWinderSegment
{
public:
    ObjWinderSegment(); // 00517888

    sead::Vector3f mPosition; // 0
    CollisionShape* mShape; // C
    Collider* mCollider; // 10
    xlink::HandleELink mEffect; // 14
    f32 mAlpha; // 1C
    ObjWinderDelegate* mHitDelegate; // 20
};

// 0x4 bytes, as far as is known
struct S_ObjWinder_C80
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjWinder_CB8
{
    u8 unk0[0x4];
};

// 0xce4 bytes, as far as is known
struct S_00517BE0
{
    u8 unk0[0x2d7];
    u8 unk2D7; // 2D7
    u8 unk2D8[0x9ac];
    S_00517BE0_C84* unkC84; // C84
    s32 unkC88; // C88
    u8 unkC8C[0x54];
    s16 unkCE0; // CE0
    u8 unkCE2[0x2];
};

// 0x24 bytes, as far as is known
struct S_0066BBD4
{
    s32 unk0; // 0
    s8 unk4; // 4
    u8 unk5; // 5
    u8 unk6[0x2];
    s32 unk8; // 8
    s32 unkC; // C
    EventPlayer* unk10; // 10
    s32 unk14; // 14
    S_0066BBD4_18* unk18; // 18
    u8 unk1C[0x4];
    S_0066BBD4_20* unk20; // 20
};

// 0x8 bytes, as far as is known
struct S_ObjWinder_CD8
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_ObjWinder_CD0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_ObjWinder_CE8
{
    u8 unk0[0x4];
};

// 0x40 bytes, as far as is known
struct S_00517BE0_C84
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    u8 unk20[0x1c];
    s32 unk3C; // 3C
};

// 0x8 bytes, as far as is known
struct S_0066BBD4_20
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0066BBD4_18
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// The Winder of the dungeons: a chain of electric segments that moves along the walls and turns when it hits one.
// 0xcf8 bytes
class ObjWinder : public Actor
{
public:
    enum State {
        cState_Move = 0,
        cState_Die = 1,
    };

    SEAD_RTTI_OVERRIDE(ObjWinder, Actor);
    ObjWinder(ActorParam* param); // 00517CBC
    ~ObjWinder(); // 00518270
    virtual void calc(); // 00517894 v1C
    void updateSegmentHits(); // 00516F44
    bool onHit(ContactInfo* contact); // 005173A4
    void enterMove(); // 00517480
    void updateMove(); // 00517484
    void onMoveContact(ContactInfo* contact); // 0051769C
    void executeMove(); // 00517CB8
    void createSegments(); // 00517218
    bool onSegmentHit(ContactInfo* contact); // 00516F28
    void enterDie(); // 00517214
    void executeDie(); // 00517BE0

    ObjWinderSegment mSegments[10]; // 40C
    sead::Vector3f mTrail[150]; // 574
    HitInfo* mHit; // C7C
    s32 mTrailIndex; // C80
    xlink::HandleELink mEffect; // C84
    ObjWinderDelegate mMoveDelegate; // C8C
    ObjWinderDelegate mHitDelegate; // C9C
    CollisionShape* mShape; // CAC
    Collider* mCollider; // CB0
    bool mIsFast; // CB4
    bool mTurnsLeft; // CB5
    u8 unkCB6[0x2];
    StateMachine<ObjWinder> mStateMachine; // CB8
    f32 mAlpha; // CDC
    s16 mLength; // CE0
    u8 mTurnCount; // CE2
    u8 unkCE3[0x1];
    s16 mHitIndex; // CE4
    u8 unkCE6[0x2];
    Timer mTurnTimer; // CE8
    bool mFollowsWall; // CF4
    bool mCanReverse; // CF5
    bool mHasEffects; // CF6
    u8 unkCF7[0x1];
};

// One contact that a collision check found.
// 0x48 bytes, as far as is known
class ContactInfo
{
public:
    virtual void vf00();
    ContactInfo() : mDepth(0.0f), mAttribute(0x1F), mOtherFlags(0), mOtherId(0), mOtherUserData(0), mQueryAttr(NULL), mHasCorrection(false) {}
    void flip(); // 004363B4

    sead::Vector3f mNormal; // 4
    sead::Vector3f mPosition; // 10
    f32 mDepth; // 1C
    u16 mAttribute; // 20
    u8 unk22[0x2];
    s32 mOtherFlags; // 24
    s32 mOtherId; // 28
    ColliderAttr* mOtherAttr; // 2C
    s32 mOtherUserData; // 30
    HitAttr* mQueryAttr; // 34
    bool mHasCorrection; // 38
    u8 unk39[0x3];
    sead::Vector3f mOtherPosition; // 3C
};
