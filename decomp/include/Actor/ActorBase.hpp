#pragma once

#include "Event/EventReceiver.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Actor;
class ActorBase;
class ActorModel;
class ActorParam;
class ActorProfile;
class Event;
struct S_004ECF14;
struct S_00582014_0;
namespace sead { class Heap; }

// 0x1c bytes, as far as is known
struct S_00582014_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x2d0 bytes, as far as is known
struct S_004ECF14
{
    u8 unk0[0x54];
    s16 unk54; // 54
    u8 unk56[0x276];
    s32 unk2CC; // 2CC
};

// Base of everything that the actor manager creates and updates, also of what has no place in the room; begins with a copy of its ActorParam.
// 0x320 bytes
class ActorBase
{
public:
    SEAD_RTTI_BASE(ActorBase);
    ActorBase(ActorParam* param); // 004ED00C
    virtual void onReady(); // 004ECF08 v08
    virtual ~ActorBase(); // 004ED124 v0C
    virtual void init(); // 004ECEAC v14
    virtual bool preCalc(); // 004ECEB0 v18
    virtual void calc(); // 004ED008 v1C
    virtual void postCalc(s32 result); // 004ECEFC v20
    virtual void onRoomLeave(s32 kind, s32 roomParity); // 004ECDE8 v24
    virtual void onEventCalc(Event* event); // 004ECF80 v28
    virtual s32 getLightSlotIndex(ActorModel* model); // 00588C58 v2C
    virtual s32 onSignal(s32 signal); // 004ECF00 v30
    void registerEventReceiver(); // 004ECF6C
    bool isFlagOn(s32 index); // 00588BF0
    void setFlag(s32 index, bool isOn); // 00588C14
    s32 findModelIndex(s32 resource, const sead::SafeString& name); // 005330A8

    ActorProfile* mParamProfile; // 4
    sead::Vector3f mStartPosition; // 8
    sead::Vector3f mStartScale; // 14
    s32 mStartAngleX; // 20
    s32 mStartAngleY; // 24
    s32 mStartAngleZ; // 28
    s16 mArgs[4]; // 2C
    u8 mFlagKinds[2]; // 34
    u16 mFlagNums[2]; // 36
    u8 mAppearFlagKind; // 3A
    u8 mEraseFlagKind; // 3B
    u16 mAppearFlagNum; // 3C
    u16 mEraseFlagNum; // 3E
    u8 mRailMode; // 40
    u8 mRailSpeedKind; // 41
    u16 mRailWaitFrames; // 42
    u16 mRailTurnFrames; // 44
    u16 mRailMoveFrames; // 46
    f32 mFloatArg; // 48
    s32 unk4C; // 4C
    s32 mParentId; // 50
    s16 mRoom; // 54
    s16 mPlacedRoom; // 56
    s16 mPlacementId; // 58
    s16 mSerial; // 5A
    u8 mLinkCount; // 5C
    u8 mRailCount; // 5D
    s16 mLinks[288]; // 5E
    u8 unk29E[0x2];
    s32 mRailIndex; // 2A0
    s32 mRailPointIndex; // 2A4
    u8 unk2A8[0x18];
    sead::SafeString* mModelName; // 2C0
    s32 unk2C4; // 2C4
    sead::Heap* mHeap; // 2C8
    s32 mId; // 2CC
    ActorProfile* mProfile; // 2D0
    u8 mRoomParity; // 2D4
    u8 unk2D5; // 2D5
    bool mIsReady; // 2D6
    bool mIsDead; // 2D7
    sead::ListNode mListNode; // 2D8
    u32 mFlags; // 2E0
    EventReceiver mEventReceiver; // 2E4
};

void updateModelAlpha(Actor* actor, ActorModel* model); // 004ECF14
bool isPreloading(); // 00588C3C
