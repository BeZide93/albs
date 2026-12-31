#pragma once

#include "Actor/Npc/FairyRupeeAction.hpp"
#include "Actor/Npc/NpcFairyBigRupeeStateBase.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/Random.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
class NpcAnimEntry;
class NpcFairyBigRupee;
class NpcModelInfo;
class NpcParam;
struct S_NpcFairyBigRupee_9B4;

// 0x4 bytes, as far as is known
struct S_NpcFairyBigRupee_9B4
{
    u8 unk0[0x4];
};

// The fairy in the spring that wants rupees: 50 or 200 at a time. The more it got in all, the bigger it becomes, and the more fairies stay behind.
// 0x9c4 bytes
class NpcFairyBigRupee : public NpcFairyBigRupeeStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_CheckPlayer = 5,
        cState_Hide = 6,
    };

    SEAD_RTTI_OVERRIDE(NpcFairyBigRupee, NpcFairyBigRupeeStateBase);
    NpcFairyBigRupee(ActorParam* a1); // 0030F21C
    ~NpcFairyBigRupee(); // 0030F78C
    virtual bool updateTalkAction(s32 action); // 0030EA2C v54
    virtual s32 checkTalkBranch(s32 a1, s32 a2, s32 rupeeNum); // 0030E4F4 v58
    virtual void onSpeakStart(); // 0030F1B0 v64
    virtual void updateNpc(); // 0030E51C v90
    bool updateAppear(); // 0030E1D8
    bool startAppear(); // 0030E2B8
    void startAction(FairyRupeeAction action); // 0030E724
    bool updateAction(); // 0030EA5C
    bool updateWait(bool looksAtPlayer); // 006245CC
    void enterWait(); // 006248D4
    void executeWait(); // 00624E78
    void enterWalk(); // 00624974
    void executeWalk(); // 00624E88
    void enterEvent(); // 00624AFC
    void executeEvent(); // 0062424C
    void enterEventEnd(); // 00624D10
    void executeEventEnd(); // 00624868
    void exitEventEnd(s32 next); // 00624D0C
    void enterCheckPlayer(); // 0030F19C
    void executeCheckPlayer(); // 0030E604
    void enterHide(); // 0030E5CC
    void executeHide(); // 0030F218

    xlink::HandleELink mCureEffect; // 98C
    sead::Vector3f mCureEffectPosition; // 994
    sead::Random mRandom; // 9A0
    f32 mAlpha; // 9B0
    s32 mActionFrames; // 9B4
    u16 mStartRupeeNum; // 9B8
    s8 mHealLife; // 9BA
    FairyRupeeAction mAction; // 9BB
    u8 mPayStep; // 9BC
    bool mCanStartTalk; // 9BD
    bool mIsCameraMoving; // 9BE
    u8 unk9BF[0x1];
    s32 unk9C0; // 9C0
};

extern s32 sNpcFairyBigRupeeTalkAngle;
extern NpcAnimEntry sNpcFairyBigRupeeAnimTable[4];
extern sead::SafeString sNpcFairyBigRupeeExtraAnimNames[2];
extern NpcParam sNpcFairyBigRupeeParam;
extern NpcModelInfo sNpcFairyBigRupeeModelInfo;
