#pragma once

#include "Actor/ActorHeap.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Npc/NpcShopManKinStaStateBase.hpp"
#include "Math/Vector.hpp"
#include "Message/KinStaShopTalker.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class EaseOutAngle;
class Event;
class MapField;
class NpcParam;
class NpcShopManKinSta;
struct S_00446C4C_210;
struct S_004D1D84_540;
struct S_NpcShopManKinSta_ACC;

// 0x4 bytes, as far as is known
struct S_NpcShopManKinSta_ACC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_004D1D84_540
{
    Animator* unk0; // 0
};

// An angle that turns from a start to an end, fast at first and slow at the end.
// 0x1c bytes, as far as is known
class EaseOutAngle
{
public:
    EaseOutAngle(f32 step) : mFrom(0.0f), mTo(1.0f), mStep(step), mProgress(0.0f), mValue(0.0f), mStartAngle(0), mEndAngle(0) {}
    s32 getAngle(); // 0052F654

    f32 mFrom; // 0
    f32 mTo; // 4
    f32 mStep; // 8
    f32 mProgress; // C
    f32 mValue; // 10
    s32 mStartAngle; // 14
    s32 mEndAngle; // 18
};

// 0xf bytes, as far as is known
struct S_00446C4C_210
{
    u8 unk0[0xd];
    u8 unkD; // D
    u8 unkE; // E
};

// Mother Maiamai: her young ones walk to her, for every ten of them she draws in an item and hands it back in a better form, and for all of them the great spin.
// 0xb20 bytes
class NpcShopManKinSta : public NpcShopManKinStaStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_Sample = 5,
        cState_AbsorbPre = 6,
        cState_Absorb = 7,
        cState_AbsorbAfter = 8,
        cState_ChangeKinSta10 = 9,
        cState_PowerUpSelect = 10,
        cState_WalkKinSta = 11,
        cState_WalkKinStaAfter = 12,
        cState_GetDemo = 13,
    };

    SEAD_RTTI_OVERRIDE(NpcShopManKinSta, NpcShopManKinStaStateBase);
    NpcShopManKinSta(ActorParam* param); // 00310F64
    ~NpcShopManKinSta(); // 00311AE0
    virtual void onEventCalc(Event* event); // 003109A8 v28
    virtual bool updateTalkAction(s32 action); // 0030FAA0 v54
    virtual s32 checkTalkBranch(s32 a1, s32 a2, s32 branch); // 0030FD44 v58
    virtual void onSpeakStart(); // 00625CA8 v64
    virtual void onTalkEnd(); // 003101F8 v74
    virtual void updateNpc(); // 00310154 v90
    void loadPositions(ActorParam* param); // 00310218
    void updateItemModel(); // 0031080C
    bool updateWait(bool looksAtPlayer); // 00625410
    void enterWait(); // 00625764
    void executeWait(); // 00625D24
    void enterWalk(); // 00625804
    void executeWalk(); // 00625D34
    void enterEvent(); // 0062598C
    void executeEvent(); // 00625090
    void enterEventEnd(); // 00625BB4
    void executeEventEnd(); // 006256AC
    void exitEventEnd(s32 next); // 00625BB0
    void enterHide(); // 00625718
    void executeHide(); // 00625D20
    void exitHide(s32 next); // 006256F0
    void enterSample(); // 00310624
    void executeSample(); // 00310150
    void enterAbsorbPre(); // 00310A4C
    void executeAbsorbPre(); // 00310358
    void enterAbsorb(); // 003103B4
    void executeAbsorb(); // 0030FF14
    void enterAbsorbAfter(); // 00310CA8
    void executeAbsorbAfter(); // 003108E4
    void enterChangeKinSta10(); // 00310D9C
    void executeChangeKinSta10(); // 00310B80
    void enterPowerUpSelect(); // 00310D78
    void executePowerUpSelect(); // 00310B34
    void enterWalkKinSta(); // 00310C08
    void executeWalkKinSta(); // 00310628
    void enterWalkKinStaAfter(); // 00310F60
    void executeWalkKinStaAfter(); // 00310D5C
    void enterGetDemo(); // 003109A4
    void executeGetDemo(); // 00310214

    sead::Vector3f mKinStaPositions[10]; // 98C
    sead::Vector3f mKinSta10Positions[10]; // A04
    ActorModel* mItemModels[18]; // A7C
    ActorModel* mShownItemModel; // AC4
    s32 mItemJoint; // AC8
    s32 mKinStaNum; // ACC
    s32 mWalkingKinStaNum; // AD0
    bool mIsActionDone; // AD4
    u8 unkAD5[0x3];
    ItemId mSelectedItem; // AD8
    ActorHeap mItemModelHeap; // ADC
    u8 mGetItem; // AE0
    bool mIsSelectCanceled; // AE1
    u8 unkAE2[0x2];
    EaseOutAngle* mEaseOut; // AE4
    bool mAbsorbsPlayer; // AE8
    u8 unkAE9[0x3];
    MapField* mMapField; // AEC
    KinStaShopTalker mShopTalker; // AF0
    s32 mHasRequestedTalk; // B1C
};

void spawnKinSta(sead::Vector3f* position, s32 parentId); // 00512B7C
void spawnWalkingKinSta(sead::Vector3f* from, sead::Vector3f* to, s32 parentId); // 00512EE4
s32 getDeliveredKinStaNum(); // 0054B9D8

extern sead::SafeString sNpcShopManKinStaItemJointName;
extern NpcParam sNpcShopManKinStaParam;
