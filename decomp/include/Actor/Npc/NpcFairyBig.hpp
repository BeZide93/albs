#pragma once

#include "Actor/Npc/NpcFairyBigStateBase.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
class NpcAnimEntry;
class NpcModelInfo;
class NpcParam;

// Great Fairy: heals the player with light that flies to them, then fades away.
// 0x9b4 bytes
class NpcFairyBig : public NpcFairyBigStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_Hide = 4,
        cState_CheckPlayer = 5,
        cState_EventEnd = 6,
    };

    SEAD_RTTI_OVERRIDE(NpcFairyBig, NpcFairyBigStateBase);
    NpcFairyBig(ActorParam* param); // 0017E2C0
    ~NpcFairyBig(); // 0017E7A4
    virtual bool updateTalkAction(s32 action); // 0017DDA4 v54
    virtual void onSpeakStart(); // 0017E274 v64
    virtual void updateNpc(); // 0017E194 v90
    bool updateWait(bool looksAtPlayer); // 0060E640
    void enterWait(); // 0060E950
    void executeWait(); // 0060EEA0
    void enterWalk(); // 0060E9F0
    void executeWalk(); // 0060EEB0
    void enterEvent(); // 0060EB78
    void executeEvent(); // 0060E2C0
    void enterHide(); // 0060E904
    void executeHide(); // 0060EE9C
    void exitHide(s32 next); // 0060E8DC
    void enterCheckPlayer(); // 0017E260
    void executeCheckPlayer(); // 0017E228
    void enterEventEnd(); // 0017E25C
    void executeEventEnd(); // 0017E21C
    void exitEventEnd(s32 next); // 0060ED88

    s32 unk98C; // 98C
    xlink::HandleELink mRemedyEffect; // 990
    sead::Vector3f mRemedyPosition; // 998
    f32 mAlpha; // 9A4
    u16 mFadeFrames; // 9A8
    u16 mDisappearFrames; // 9AA
    u16 mFadeTimer; // 9AC
    u16 mTalkActionTimer; // 9AE
    bool mIsDisappearing; // 9B0
    u8 unk9B1[0x3];
};

extern sead::SafeString sNpcFairyBigExtraAnimNames[1];
extern NpcAnimEntry sNpcFairyBigAnimTable[5];
extern NpcParam sNpcFairyBigParam;
extern NpcModelInfo sNpcFairyBigModelInfo;
