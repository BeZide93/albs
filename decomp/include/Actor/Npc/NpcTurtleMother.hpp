#pragma once

#include "Actor/Npc/NpcTurtleMotherPathPoint.hpp"
#include "Actor/Npc/NpcTurtleMotherStateBase.hpp"
#include "Actor/Npc/NpcTurtleMotherTouchDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class CollisionBody;
class Event;
class HitInfo;
class NpcTurtleMother;
struct S_002CBF8C_7A0;
struct S_002CBF8C_7A0_24;
struct S_002CBF8C__;

// 0x28 bytes, as far as is known
struct S_002CBF8C_7A0
{
    u8 unk0[0x24];
    S_002CBF8C_7A0_24* unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_002CBF8C_7A0_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_002CBF8C__
{
    s32 unk0; // 0
};

// The mother of the three lost turtles: once all of them are back, they dock with her and she carries the player over the lake.
// 0xdbc bytes
class NpcTurtleMother : public NpcTurtleMotherStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_Hide = 4,
        cState_CheckPlayer = 5,
        cState_TurtleDocking = 6,
        cState_DockingWait = 7,
        cState_EventEnd = 8,
        cState_WalkingLake = 9,
        cState_ReCheckPlayerCancel = 10,
    };

    SEAD_RTTI_OVERRIDE(NpcTurtleMother, NpcTurtleMotherStateBase);
    NpcTurtleMother(ActorParam* param); // 002CC800
    ~NpcTurtleMother(); // 002CD314
    virtual void onEventCalc(Event* event); // 002CC468 v28
    virtual bool updateTalkAction(s32 action); // 002CBCE4 v54
    virtual void onSpeakStart(); // 002CC7B4 v64
    virtual void updateNpc(); // 002CBD8C v90
    void onTouch(s32* actorId, bool isTouching); // 002CC144
    bool updateWait(bool looksAtPlayer); // 00622940
    void enterWait(); // 00622C50
    void executeWait(); // 006231A0
    void enterWalk(); // 00622CF0
    void executeWalk(); // 006231B0
    void enterEvent(); // 00622E78
    void executeEvent(); // 006225C0
    void enterHide(); // 00622C04
    void executeHide(); // 0062319C
    void exitHide(s32 next); // 00622BDC
    void enterCheckPlayer(); // 002CC550
    void executeCheckPlayer(); // 002CC18C
    void enterTurtleDocking(); // 002CC5CC
    void executeTurtleDocking(); // 002CC4BC
    void enterDockingWait(); // 002CC564
    void executeDockingWait(); // 002CC1DC
    void enterEventEnd(); // 002CC464
    void executeEventEnd(); // 002CC188
    void enterWalkingLake(); // 002CC568
    void executeWalkingLake(); // 002CC1E0
    void enterReCheckPlayerCancel(); // 002CC7B0
    void executeReCheckPlayerCancel(); // 002CC644
    void exitEventEnd(s32 next); // 00623088
    void getChildPosition(sead::Vector3f* position, s32* angle, s32 child); // 002CBF8C
    void moveAlongPath(s32 index, NpcTurtleMotherPathPoint* out, f32 rate, f32 distance); // 002CBFF4
    sead::Vector3f* getPlayerOffset(sead::Vector3f* out); // 00545A08

    s32 unk98C; // 98C
    s32 unk990; // 990
    u8 unk994[0x4];
    sead::Vector3f mSpeakPosition; // 998
    f32 unk9A4; // 9A4
    u16 unk9A8; // 9A8
    u16 unk9AA; // 9AA
    u16 unk9AC; // 9AC
    u16 unk9AE; // 9AE
    u8 unk9B0; // 9B0
    bool mHasAllChildren; // 9B1
    u8 unk9B2[0x2];
    CollisionBody* mWaitBody; // 9B4
    CollisionBody* mRideBody; // 9B8
    HitInfo* mRideHit; // 9BC
    NpcTurtleMotherTouchDelegate mTouchDelegate; // 9C0
    bool mIsFamilyTalkPending; // 9D0
    bool mIsDocked; // 9D1
    bool mIsDocking; // 9D2
    u8 unk9D3[0x1];
    s32 mTurtleLJoint; // 9D4
    s32 mTurtleMJoint; // 9D8
    s32 mTurtleSJoint; // 9DC
    s32 mMoveAngle; // 9E0
    sead::Vector3f mLakePoints[80]; // 9E4
    s32 mLakePointNum; // DA4
    NpcTurtleMotherPathPoint mPathPoint; // DA8
};
