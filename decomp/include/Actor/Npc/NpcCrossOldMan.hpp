#pragma once

#include "Actor/ActorHeap.hpp"
#include "Actor/Npc/NpcCrossOldManStateBase.hpp"
#include "Math/Vector.hpp"
#include "Menu/SRCSetting.hpp"
#include "Net/ShadowLinkItem.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
class Event;
class NpcCrossOldMan;
class NpcModelInfo;
class NpcParam;
class RoomRingBuffer;
struct S_005844C4_518;
struct S_005845EC_0;
struct S_005845EC_C;
class ShadowLinkList;

// Field rooms in which a shadow Link can still be placed.
// 0x10 bytes, as far as is known
class RoomRingBuffer
{
public:
    s32* mRooms; // 0
    s32 mCapacity; // 4
    s32 mFirst; // 8
    s32 mNum; // C
};

// 0x14 bytes, as far as is known
struct S_005845EC_0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
};

// 0x8e1 bytes, as far as is known
struct S_005844C4_518
{
    u8 unk0[0x8e0];
    u8 unk8E0; // 8E0
};

// 0x4 bytes, as far as is known
struct S_005845EC_C
{
    u8 unk0[0x4];
};

// The old man who registers the player's shadow Link for StreetPass, shows the medals and offers a battle to practice.
// 0x9e4 bytes
class NpcCrossOldMan : public NpcCrossOldManStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_WaitFight = 5,
    };

    SEAD_RTTI_OVERRIDE(NpcCrossOldMan, NpcCrossOldManStateBase);
    NpcCrossOldMan(ActorParam* param); // 00282040
    ~NpcCrossOldMan(); // 002826C4
    virtual void onEventCalc(Event* event); // 00281E2C v28
    virtual void initModelMaterial(); // 00281FF4 v40
    virtual bool updateTalkAction(s32 action); // 00281798 v54
    virtual s32 checkTalkBranch(s32 a1, s32 a2, s32 branch); // 002819C0 v58
    virtual void updateNpc(); // 00281C4C v90
    virtual void initJoints(); // 00281FBC v94
    bool updateWait(bool looksAtPlayer); // 0061E05C
    void enterWait(); // 0061E3B0
    void executeWait(); // 0061E958
    void enterWalk(); // 0061E450
    void executeWalk(); // 0061E968
    void enterEvent(); // 0061E5D8
    void executeEvent(); // 0061DCDC
    void enterEventEnd(); // 0061E7EC
    void executeEventEnd(); // 0061E2F8
    void exitEventEnd(s32 next); // 0061E7E8
    void enterHide(); // 0061E364
    void executeHide(); // 0061E954
    void exitHide(s32 next); // 0061E33C
    void enterWaitFight(); // 00281EC4
    void executeWaitFight(); // 00281D18

    ActorHeap mAnimatorHeap; // 98C
    bool mIsBattleRequested; // 990
    bool mIsForceTalkRequested; // 991
    bool mIsFirstRegistration; // 992
    bool mNeedsRegistration; // 993
    u8 unk994; // 994
    bool mIsRecordListOpen; // 995
    u8 unk996[0x2];
    SRCSetting mSetting; // 998
    sead::Vector3f mBodyBasePosition; // 9D8
};

s32 getShadowLinkItemLevel(ShadowLinkItem item); // 004F0028
bool isShadowLinkItemLevelless(ShadowLinkItem item); // 004F01F4
ShadowLinkItem getShadowLinkBottleItem(s32 bottle); // 004F0240
ShadowLinkItem getShadowLinkItem(s32 item); // 004F031C
ShadowLinkList* getShadowLinkList(); // 004F042C

extern u8 data_006A69B8;
extern sead::SafeString sNpcCrossOldManForceTalkLabel;
extern sead::SafeString sNpcCrossOldManHeadJointName;
extern sead::SafeString sNpcCrossOldManSpineJointName;
extern sead::SafeString sNpcCrossOldManSubModelJointName;
extern NpcParam sNpcCrossOldManParam;
extern NpcModelInfo sNpcCrossOldManModelInfo;
