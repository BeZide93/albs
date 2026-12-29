#pragma once

#include "Actor/Npc/NpcWoodGirlStateBase.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/CameraRequest.hpp"
#include "Math/Vector.hpp"
#include "Scene/FilterFade.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class Event;
class NpcAnimEntry;
class NpcParam;

// The kind (the actor's fourth argument) decides which part she plays: 1 the opening behind the glass filter, 2 sitting, 10 one of the sages.
// 0xa10 bytes
class NpcWoodGirl : public NpcWoodGirlStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_Surprise = 5,
    };

    SEAD_RTTI_OVERRIDE(NpcWoodGirl, NpcWoodGirlStateBase);
    NpcWoodGirl(ActorParam* param); // 00186CB4
    ~NpcWoodGirl(); // 001873A8
    virtual void onEventCalc(Event* event); // 004C04F0 v28
    virtual bool updateTalkAction(s32 action); // 00186848 v54
    virtual void onTalkEnd(); // 00613E44 v74
    virtual void updateNpc(); // 00186870 v90
    bool updateSageAction(s32 action); // 001868F8
    bool updateOpeningAction(s32 action); // 00186A6C
    bool updateWait(bool looksAtPlayer); // 00613F28
    void enterWait(); // 0061427C
    void executeWait(); // 00614824
    void enterWalk(); // 0061431C
    void executeWalk(); // 00614834
    void enterEvent(); // 006144A4
    void executeEvent(); // 00613B94
    void enterEventEnd(); // 006146B8
    void executeEventEnd(); // 006141C4
    void exitEventEnd(s32 next); // 006146B4
    void enterHide(); // 00614230
    void executeHide(); // 00614820
    void exitHide(s32 next); // 00614208
    void enterSurprise(); // 001868F4
    void executeSurprise(); // 001868F0

    FilterFade mFade; // 98C
    u16 mOpeningTimer; // 9C4
    u8 mKind; // 9C6
    u8 unk9C7; // 9C7
    CameraRequest mCameraRequest; // 9C8
    sead::Vector3f mCameraTarget; // 9D0
    CameraParam mCameraParam; // 9DC
    f32 unkA08; // A08
    f32 mCameraDistance; // A0C
};

extern s32 cActorId_MojSagesPlaceStep;
extern s32 cActorId_TagSageRoomCameraMgr;
extern NpcAnimEntry sNpcWoodGirlAnimTable[7];
extern NpcParam sNpcWoodGirlParam;
