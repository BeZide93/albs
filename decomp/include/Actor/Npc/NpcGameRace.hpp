#pragma once

#include "Actor/Npc/NpcGameRaceStateBase.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
class NpcAnimEntry;
class NpcGameRace;
struct S_C_006C982C_98C;

// 0x4 bytes, as far as is known
struct S_C_006C982C_98C
{
    u8 unk0[0x4];
};

// The race's men at the start and at the goal, each with a flag in the hand.
// 0x99c bytes
class NpcGameRace : public NpcGameRaceStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_Normal = 5,
    };

    SEAD_RTTI_OVERRIDE(NpcGameRace, NpcGameRaceStateBase);
    NpcGameRace(ActorParam* param); // 00182E50
    ~NpcGameRace(); // 00183340
    virtual void updateNpc(); // 00182D90 v90
    bool updateWait(bool looksAtPlayer); // 006102CC
    void enterWait(); // 00610620
    void executeWait(); // 00610DC0
    void enterWalk(); // 006106C0
    void executeWalk(); // 00610DD0
    void enterEvent(); // 00610848
    void executeEvent(); // 0060FF4C
    void enterEventEnd(); // 00610A5C
    void executeEventEnd(); // 00610568
    void exitEventEnd(s32 next); // 00610A58
    void enterHide(); // 006105D4
    void executeHide(); // 00610DBC
    void exitHide(s32 next); // 006105AC
    void enterNormal(); // 00182E1C
    void executeNormal(); // 00182D24

    Timer mAnimResetTimer; // 98C
    u8 mRaceLevel; // 998
    bool mHasRungBell; // 999
    u8 unk99A[0x2];
};

inline NpcGameRace::~NpcGameRace()
{

}

extern sead::SafeString sNpcGameRaceSubModelJointName;
extern NpcAnimEntry sNpcGameRaceSubModelAnimTable[5];
