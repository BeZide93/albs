#pragma once

#include "Actor/Npc/NpcGameStadiumStateBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class NpcAnimEntry;

// The people of the Octoball Derby; NpcGameStadium swings the bat now and then while nobody is near.
// 0x98c bytes
class NpcGameStadiumBase : public NpcGameStadiumStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_Swing = 5,
    };

    SEAD_RTTI_OVERRIDE(NpcGameStadiumBase, NpcGameStadiumStateBase);
    NpcGameStadiumBase(ActorParam* param, s32 firstState, s8 runAnim); // 0035D864
    ~NpcGameStadiumBase(); // 0035DCFC
    virtual bool updateTalkAction(s32 action); // 0035D708 v54
    virtual s32 checkTalkBranch(s32 a1, s32 a2, s32 branch); // 0035D758 v58
    virtual void onTalkEnd(); // 00629E74 v74
    virtual void updateNpc(); // 0035D760 v90
    bool updateWait(bool looksAtPlayer); // 00629F48
    void enterWait(); // 0062A29C
    void executeWait(); // 0062AA38
    void enterWalk(); // 0062A33C
    void executeWalk(); // 0062AA48
    void enterEvent(); // 0062A4C4
    void executeEvent(); // 00629BC4
    void enterEventEnd(); // 0062A6D8
    void executeEventEnd(); // 0062A1E4
    void exitEventEnd(s32 next); // 0062A6D4
    void enterHide(); // 0062A250
    void executeHide(); // 0062AA34
    void exitHide(s32 next); // 0062A228
    void enterSwing(); // 0035D850
    void executeSwing(); // 0035D734

};

inline NpcGameStadiumBase::~NpcGameStadiumBase()
{

}

extern s32 cActorId_NpcGameStadium;
extern NpcAnimEntry sNpcGameStadiumAnimTable[6];
extern NpcAnimEntry sNpcGameStadiumGirlAnimTable[3];
