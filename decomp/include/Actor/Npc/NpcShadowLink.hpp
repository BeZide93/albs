#pragma once

#include "Actor/ActorHeap.hpp"
#include "Actor/Npc/NpcShadowLinkStateBase.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
class Event;
class NpcModelInfo;
class NpcParam;
class NpcShadowLink;
struct S_004ACC90__38;

// 0x15b44 bytes, as far as is known
struct S_004ACC90__38
{
    u8 unk0[0x4];
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    u8 unk1C[0x3a4];
    s32 unk3C0; // 3C0
    u8 unk3C4[0x1577c];
    s16 unk15B40; // 15B40
    u8 unk15B42[0x2];
};

// A shadow Link met over StreetPass, waiting in a room of the field; talking to it starts the battle.
// 0x9a0 bytes
class NpcShadowLink : public NpcShadowLinkStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_SceneChange = 5,
    };

    SEAD_RTTI_OVERRIDE(NpcShadowLink, NpcShadowLinkStateBase);
    NpcShadowLink(ActorParam* param); // 00246008
    ~NpcShadowLink(); // 0024673C
    virtual void init(); // 00245CA4 v14
    virtual void onEventCalc(Event* event); // 00245E98 v28
    virtual bool updateTalkAction(s32 action); // 00245BE8 v54
    virtual void updateNpc(); // 00245CB8 v90
    virtual void initJoints(); // 00245FD0 v94
    virtual void onEnterWait(); // 00245D38 v98
    bool updateWait(bool looksAtPlayer); // 0061D1C8
    void enterWait(); // 0061D51C
    void executeWait(); // 0061DAC4
    void enterWalk(); // 0061D5BC
    void executeWalk(); // 0061DAD4
    void enterEvent(); // 0061D744
    void executeEvent(); // 0061CE48
    void enterEventEnd(); // 0061D958
    void executeEventEnd(); // 0061D464
    void exitEventEnd(s32 next); // 0061D954
    void enterHide(); // 0061D4D0
    void executeHide(); // 0061DAC0
    void exitHide(s32 next); // 0061D4A8
    void enterSceneChange(); // 00245EE0
    void executeSceneChange(); // 00245D84

    ActorHeap mAnimatorHeap; // 98C
    bool mIsBattleRequested; // 990
    bool mIsRecordListOpen; // 991
    u8 unk992[0x2];
    sead::Vector3f mBodyBasePosition; // 994
};

s32 getRandomPracticeStage(); // 003B6ECC
s32 getShadowLinkBattleStage(s32 room); // 003B7144

extern sead::SafeString sNpcShadowLinkHeadJointName;
extern sead::SafeString sNpcShadowLinkSpineJointName;
extern NpcParam sNpcShadowLinkParam;
extern NpcModelInfo sNpcShadowLinkModelInfo;
