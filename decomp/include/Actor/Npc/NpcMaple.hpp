#pragma once

#include "Actor/ActorHeap.hpp"
#include "Actor/Npc/NpcMapleKind.hpp"
#include "Actor/Npc/NpcMapleStateBase.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class Event;
class NpcAnimEntry;
class NpcMaple;
class NpcModelInfo;
class NpcParam;
class RailPoint;
struct S_001E6680;
struct S_001E6680__0_28;

// 0x4c bytes, as far as is known
struct S_001E6680
{
    sead::Vector3f unk0; // 0
    s32 unkC; // C
    u8 unk10[0xc];
    sead::Matrix34f unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_001E6680__0_28
{
    RailPoint* unk0; // 0
};

// Maple, the witch who carries the player on her broom: in her first event she flies past, comes back and leaves again; as a sage she stands in the Sacred Realm.
// 0x9c0 bytes
class NpcMaple : public NpcMapleStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_EvAppearInit = 5,
        cState_EvAppearFlyThrough = 6,
        cState_EvAppearFlyReturn = 7,
        cState_EvAppearFlyWait = 8,
        cState_EvAppearFlyLeaveStart = 9,
        cState_EvAppearFlyLeaveWait = 10,
        cState_EvAppearFlyLeaveEnd = 11,
        cState_FlyThrough = 12,
    };

    SEAD_RTTI_OVERRIDE(NpcMaple, NpcMapleStateBase);
    NpcMaple(ActorParam* param); // 004DC1D8
    ~NpcMaple(); // 004DCA50
    virtual void init(); // 004DB3A4 v14
    virtual void onEventCalc(Event* event); // 004DB758 v28
    virtual bool updateTalkAction(s32 action); // 004DB210 v54
    virtual void onTalkJoin(); // 00635228 v70
    virtual void onTalkEnd(); // 004DB478 v74
    virtual void updateNpc(); // 004DB3EC v90
    bool updateWait(bool looksAtPlayer); // 006349F4
    void enterWait(); // 00634D48
    void executeWait(); // 00635308
    void enterWalk(); // 00634DE8
    void executeWalk(); // 00635318
    void enterEvent(); // 00634F70
    void executeEvent(); // 00634674
    void enterEventEnd(); // 00635198
    void executeEventEnd(); // 00634C90
    void exitEventEnd(s32 next); // 00635194
    void enterHide(); // 00634CFC
    void executeHide(); // 00635304
    void exitHide(s32 next); // 00634CD4
    void enterEvAppearInit(); // 004DB824
    void executeEvAppearInit(); // 004DB754
    void exitEvAppearInit(s32 next); // 004BCAD8
    void enterEvAppearFlyThrough(); // 004DBE54
    void executeEvAppearFlyThrough(); // 004DB94C
    void enterEvAppearFlyReturn(); // 004DBC28
    void executeEvAppearFlyReturn(); // 004DB864
    void enterEvAppearFlyWait(); // 004DBAC8
    void executeEvAppearFlyWait(); // 004DB79C
    void exitEvAppearFlyWait(s32 next); // 004DBABC
    void enterEvAppearFlyLeaveStart(); // 004DC138
    void executeEvAppearFlyLeaveStart(); // 004DBB20
    void enterEvAppearFlyLeaveWait(); // 004DC128
    void executeEvAppearFlyLeaveWait(); // 004DBAF4
    void enterEvAppearFlyLeaveEnd(); // 004DC034
    void executeEvAppearFlyLeaveEnd(); // 004DB994
    void enterFlyThrough(); // 004DB770
    void executeFlyThrough(); // 004DB4E0

    ActorHeap unk98C; // 98C
    s32 unk990; // 990
    s32 unk994; // 994
    s32 unk998; // 998
    sead::Vector3f mFlyTarget; // 99C
    s32 mBobAngle; // 9A8
    f32 mBob; // 9AC
    f32 mFlyHeight; // 9B0
    s32 mSavedMaxHeadYaw; // 9B4
    u16 unk9B8; // 9B8
    u16 mFlyFrames; // 9BA
    NpcMapleKind mKind; // 9BC
    s8 mDoneAction; // 9BD
    bool mHasFlownThrough; // 9BE
    bool mIsStartPlaced; // 9BF
};

extern NpcAnimEntry sNpcMapleSubModelAnimTable[9];
extern NpcAnimEntry sNpcMaplePotSubModelAnimTable[5];
extern NpcParam sNpcMapleParam;
extern NpcModelInfo sNpcMapleModelInfo;
