#pragma once

#include "Actor/Npc/NpcGuardManCaughtStep.hpp"
#include "Actor/Npc/NpcGuardManStateBase.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class Event;
class ModelResource;
class NpcGuardMan;
struct S_NpcGuardMan_998_20;
class TextureHook;

// 0x10 bytes, as far as is known
struct S_NpcGuardMan_998_20
{
    s32 unk0; // 0
    TextureHook* unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// Guard who throws the player out when they step into the light of the lamp. mArgs: 0 entrance to go to, 1 how he looks around, 2 his textures, 3 kind (0 to 2 only talk, 3 to 9 search).
// 0xafc bytes
class NpcGuardMan : public NpcGuardManStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_GuardManWait = 5,
        cState_CheckPlayer = 6,
        cState_SearchPlayer = 7,
        cState_SceneChange0 = 8,
        cState_SceneChange1 = 9,
    };

    SEAD_RTTI_OVERRIDE(NpcGuardMan, NpcGuardManStateBase);
    NpcGuardMan(ActorParam* param); // 00184D18
    ~NpcGuardMan(); // 001857A4
    virtual void init(); // 00183738 v14
    virtual void onEventCalc(Event* event); // 001844E8 v28
    virtual bool isInRange(); // 00184820 v34
    virtual bool updateTalkAction(s32 action); // 001833BC v54
    virtual void onSpeakStart(); // 00184D00 v64
    virtual void onSpeakEnd(); // 001E6C88 v68
    virtual void onTalkLeave(); // 001E6A4C v6C
    virtual void onTalkJoin(); // 001E6CA4 v70
    virtual void onTalkEnd(); // 001E6A24 v74
    virtual void updateNpc(); // 001837A0 v90
    void updateModelAndLight(); // 00183820
    void updateLightPosition(); // 001843B0
    void enterWait(); // 006116AC
    void executeWait(); // 00611C54
    void enterWalk(); // 0061174C
    void executeWalk(); // 00611C64
    void enterEvent(); // 006118D4
    void executeEvent(); // 00610FD8
    void enterEventEnd(); // 00611AE8
    void executeEventEnd(); // 006115F4
    void exitEventEnd(s32 next); // 00611AE4
    void enterHide(); // 00611660
    void executeHide(); // 00611C50
    void exitHide(s32 next); // 00611638
    void enterGuardManWait(); // 0018489C
    void executeGuardManWait(); // 00183D54
    void enterCheckPlayer(); // 001847A8
    void executeCheckPlayer(); // 00183AE8
    void enterSearchPlayer(); // 00184A84
    void executeSearchPlayer(); // 001841F0
    void enterSceneChange0(); // 001848B0
    void executeSceneChange0(); // 00183D58
    void enterSceneChange1(); // 0018498C
    void executeSceneChange1(); // 00184024
    bool updateWait(bool looksAtPlayer); // 00611358
    void updateSearchDirection(); // 00183A34
    void recordTrail(); // 00183CCC
    static bool isPlayerCatchable(); // 00184440
    bool isPlayerInSight(); // 00184538
    bool isWallBefore(sead::Vector3f* position, f32 height); // 001846B0
    bool isGroundUntil(sead::Vector3f* position); // 00184B1C

    ModelResource* mLightResource; // 98C
    ActorModel* mLightModel; // 990
    Animator* mLightAnimator; // 994
    TextureHook* mTextureHook0; // 998
    TextureHook* mTextureHook1; // 99C
    f32 unk9A0; // 9A0
    f32 unk9A4; // 9A4
    f32 unk9A8; // 9A8
    sead::Vector3f mSearchDirection; // 9AC
    s32 mLightScaleAngle; // 9B8
    f32 mLightLength; // 9BC
    u16 mChaseTimer; // 9C0
    u16 mTrailTimer; // 9C2
    u16 mCheckTimer; // 9C4
    NpcGuardManCaughtStep mCaughtStep; // 9C6
    bool mSnapsToGround; // 9C7
    bool mIsStoppedByRail; // 9C8
    bool mIsInRange; // 9C9
    u8 unk9CA[0x2];
    f32 mSightDistance; // 9CC
    s32 mSearchAngle; // 9D0
    s32 mTargetSearchAngle; // 9D4
    s32 unk9D8; // 9D8
    s32 unk9DC; // 9DC
    s32 unk9E0; // 9E0
    s32 mSearchTurnSpeed; // 9E4
    s32 mSearchCenterAngle; // 9E8
    s32 mBeamJoint; // 9EC
    u16 mSearchPauseTimer; // 9F0
    u16 mSurpriseTimer; // 9F2
    s16 mTrailNum; // 9F4
    s16 mTrailIndex; // 9F6
    u8 mSearchStep; // 9F8
    u8 mKind; // 9F9
    u8 mTextureIndex; // 9FA
    u8 mSearchKind; // 9FB
    u8 mEntrance; // 9FC
    u8 unk9FD[0x3];
    f32 unkA00; // A00
    f32 unkA04; // A04
    f32 unkA08; // A08
    sead::Vector2f mTrail[30]; // A0C
};

extern u8 data_006E16C8[];
