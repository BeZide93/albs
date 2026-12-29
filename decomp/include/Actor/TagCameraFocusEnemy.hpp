#pragma once

#include "Actor/Actor.hpp"
#include "Actor/TagCameraFocusEnemyDelegate.hpp"
#include "Camera/CameraParam.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class CameraFocusEvent;
class Event;
struct S_TagCameraFocusEnemy_40C;
struct S_TagCameraFocusEnemy_414;
class TagCameraFocusEnemy;
class TagCameraFocusEnemyNode;

// 0x4 bytes, as far as is known
struct S_TagCameraFocusEnemy_40C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_TagCameraFocusEnemy_414
{
    TagCameraFocusEnemyNode* unk0; // 0
};

// 0x4 bytes, as far as is known
class TagCameraFocusEnemyNode
{
public:
    TagCameraFocusEnemyNode* mNext; // 0
};

// Points the camera at a place when its flag 0 comes on or its flag 1 goes off, and lets the enemies it is linked to move meanwhile. Ends when none of them holds the camera any longer.
// 0x4f4 bytes
class TagCameraFocusEnemy : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(TagCameraFocusEnemy, Actor);
    TagCameraFocusEnemy(ActorParam* param); // 0037A358
    ~TagCameraFocusEnemy(); // 0037A4CC
    virtual void calc(); // 0037A01C v1C
    virtual void onEventCalc(Event* event); // 00379CB4 v28
    virtual bool isInRange(); // 0037A014 v34
    void onEventEnd(); // 00379BC4
    bool listEnemies(); // 00379DF0
    bool isFocusOver(); // 0037A228

    sead::PtrArray<TagCameraFocusEnemyNode> mEnemyIds; // 40C
    TagCameraFocusEnemyNode* mFreeNode; // 418
    TagCameraFocusEnemyNode* mNodes; // 41C
    TagCameraFocusEnemyNode mNodeBuffer[16]; // 420
    void* mEnemyIdBuffer[16]; // 460
    bool mIsPrepared; // 4A0
    bool mNeedsRequest; // 4A1
    bool mHasFlag0TurnedOn; // 4A2
    bool mHasFlag1TurnedOff; // 4A3
    bool mHasEnded; // 4A4
    u8 unk4A5[0x3];
    CameraFocusEvent* mEvent; // 4A8
    TagCameraFocusEnemyDelegate mEndDelegate; // 4AC
    s32 mFocusFrames; // 4BC
    CameraParam mCameraParam; // 4C0
    bool mIsFlag0On; // 4EC
    bool mIsFlag1On; // 4ED
    u8 unk4EE[0x6];
};
