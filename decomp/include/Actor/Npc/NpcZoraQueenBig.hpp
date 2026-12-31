#pragma once

#include "Actor/Npc/NpcZoraQueenBigStateBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;

// The queen of the Zoras in her swollen shape; gone for good once event flag 0x144 is on.
// 0x994 bytes
class NpcZoraQueenBig : public NpcZoraQueenBigStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_Idle = 5,
    };

    SEAD_RTTI_OVERRIDE(NpcZoraQueenBig, NpcZoraQueenBigStateBase);
    NpcZoraQueenBig(ActorParam* param); // 002CD968
    ~NpcZoraQueenBig(); // 002CDF48
    virtual bool updateTalkAction(s32 action); // 002CD390 v54
    virtual void onSpeakEnd(); // 002CD808 v68
    virtual void updateNpc(); // 002CD4E0 v90
    void enterWait(); // 00623A8C
    void executeWait(); // 00624034
    void enterWalk(); // 00623B2C
    void executeWalk(); // 00624044
    void enterEvent(); // 00623CB4
    void executeEvent(); // 006233B8
    void enterEventEnd(); // 00623EC8
    void executeEventEnd(); // 006239D4
    void exitEventEnd(s32 next); // 00623EC4
    void enterHide(); // 00623A40
    void executeHide(); // 00624030
    void exitHide(s32 next); // 00623A18
    void enterIdle(); // 002CD798
    void executeIdle(); // 002CD830
    bool updateWait(bool looksAtPlayer); // 00623738

    ActorModel* mFishModel; // 98C
    Animator* mFishAnimator; // 990
};
