#pragma once

#include "Actor/Npc/NpcSahasrahlaStateBase.hpp"
#include "Camera/CameraRequest.hpp"
#include "Scene/ColorFade.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class CameraParam;
class CollisionBody;
class CollisionShape;
class NpcAnimEntry;
class NpcParam;
class NpcSahasrahla;
struct S_NpcSahasrahla_9C4;
struct S_NpcSahasrahla_9CC;

// 0x4 bytes, as far as is known
struct S_NpcSahasrahla_9CC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_NpcSahasrahla_9C4
{
    u8 unk0[0x4];
};

// Shows the player the barrier of the castle with the camera and saves the game, as steps of its talk.
// 0x9e4 bytes
class NpcSahasrahla : public NpcSahasrahlaStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_SleepWait = 5,
        cState_LookAtPlayer = 6,
    };

    SEAD_RTTI_OVERRIDE(NpcSahasrahla, NpcSahasrahlaStateBase);
    NpcSahasrahla(ActorParam* a1); // 0024550C
    ~NpcSahasrahla(); // 00245B38
    virtual void init(); // 00244A04 v14
    virtual bool updateTalkAction(s32 action); // 0024497C v54
    virtual void onTalkEnd(); // 00244CF4 v74
    virtual void updateNpc(); // 00244C40 v90
    virtual s32 getHomeAngle(); // 0024540C vA8
    void updateBarrierCamera(); // 00244B24
    bool updateSaving(); // 00244D64
    bool startBarrierCamera(); // 00244FFC
    bool endBarrierCamera(); // 00245270
    bool updateWait(bool looksAtPlayer); // 0061C26C
    void enterWait(); // 0061C688
    void executeWait(); // 0061CC30
    void enterWalk(); // 0061C728
    void executeWalk(); // 0061CC40
    void enterEvent(); // 0061C8B0
    void executeEvent(); // 0061BEE4
    void enterEventEnd(); // 0061CAC4
    void executeEventEnd(); // 0061C5D0
    void exitEventEnd(s32 next); // 0061CAC0
    void enterHide(); // 0061C63C
    void executeHide(); // 0061CC2C
    void exitHide(s32 next); // 0061C614
    void enterSleepWait(); // 0061C460
    void executeSleepWait(); // 0061C264
    void enterLookAtPlayer(); // 00245470
    void executeLookAtPlayer(); // 0024516C
    static void calcCameraParam(CameraParam* out, NpcSahasrahla* npc, f32 rate); // 00244E68
    static f32 interpolate(f32 from, f32 to, f32 rate); // 00245484
    void startWait(bool playsAnim); // 0061C490

    ColorFade mColorFade; // 98C
    s32 mPrevActionStep; // 9C4
    s32 mActionStep; // 9C8
    s32 mActionTimer; // 9CC
    CameraRequest mCameraRequest; // 9D0
    bool mIsCameraMoving; // 9D8
    u8 mKind; // 9D9
    u8 unk9DA[0x2];
    CollisionBody* mCollisionBody; // 9DC
    CollisionShape* mCollisionShape; // 9E0
};

extern s32 cActorId_MojBarrier;
extern NpcAnimEntry sNpcSahasrahlaAnimTable[6];
extern NpcParam sNpcSahasrahlaParam;
