#pragma once

#include "Actor/Npc/NpcShopManBombDelegate.hpp"
#include "Actor/Npc/NpcShopManBombStateBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
class Event;
class NpcAnimEntry;
class NpcParam;

// Sells the big bomb; says something when the player wants to leave the area while it follows them.
// 0x9a0 bytes
class NpcShopManBomb : public NpcShopManBombStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
    };

    SEAD_RTTI_OVERRIDE(NpcShopManBomb, NpcShopManBombStateBase);
    NpcShopManBomb(ActorParam* param); // 00285BA4
    ~NpcShopManBomb(); // 00285FA8
    virtual bool preCalc(); // 00285950 v18
    virtual void onEventCalc(Event* event); // 00285B34 v28
    virtual void updateNpc(); // 00285A24 v90
    bool blocksExit(); // 00285AA4
    bool updateWait(bool looksAtPlayer); // 00621AAC
    void enterWait(); // 00621E00
    void executeWait(); // 006223A8
    void enterWalk(); // 00621EA0
    void executeWalk(); // 006223B8
    void enterEvent(); // 00622028
    void executeEvent(); // 0062172C
    void enterEventEnd(); // 0062223C
    void executeEventEnd(); // 00621D48
    void exitEventEnd(s32 next); // 00622238
    void enterHide(); // 00621DB4
    void executeHide(); // 006223A4
    void exitHide(s32 next); // 00621D8C

    NpcShopManBombDelegate mExitDelegate; // 98C
    bool mIsExitTried; // 99C
    u8 unk99D[0x3];
};

extern sead::SafeString sBigBombDomeLabel;
extern sead::SafeString sBigBombDarkDomeLabel;
extern NpcAnimEntry sNpcShopManBombAnimTable[4];
extern NpcParam sNpcShopManBombParam;
