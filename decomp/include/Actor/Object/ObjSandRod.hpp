#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjSandRodDelegate.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class ObjSandPillar;
class ObjSandRod;
struct S_ObjSandRod_43C;
struct S_ObjSandRod_490;

// 0x4 bytes, as far as is known
struct S_ObjSandRod_43C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjSandRod_490
{
    u8 unk0[0x4];
};

// The sand rod's magic: shows where the pillars will rise while the rod is held, raises them one after another and lets them fall.
// 0x730 bytes
class ObjSandRod : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Pillar = 1,
        cState_Destroy = 2,
    };

    SEAD_RTTI_OVERRIDE(ObjSandRod, Actor);
    ObjSandRod(ActorParam* param); // 00148C18
    ~ObjSandRod(); // 00149174
    virtual void calc(); // 00148AF0 v1C
    virtual bool onGroundContact(ContactInfo* contact); // 001488DC v4C
    virtual bool filterGround(ContactInfo* contact); // 00148978 v50
    virtual bool onPathContact(ContactInfo* contact); // 00147BC8 v54
    void enterWait(); // 00145B64
    void executeWait(); // 00145CE8
    void enterPillar(); // 00147BA4
    void executePillar(); // 00145904
    void enterDestroy(); // 00148344
    void executeDestroy(); // 00145AD4
    void updateSight(); // 00145CEC
    void removePillar(s32 pillarId); // 00145A30
    bool isPlayers(); // 00520814
    ObjSandPillar* getPillar(s32 index); // 00520770
    static bool isOnPillar(sead::Vector3f* position, s32 rodId); // 00145B68
    bool destroy(s32 nextRodId); // 0014835C
    bool isPathClear(sead::Vector3f* start, sead::Vector3f* end, s32 side); // 00148614
    bool createPillars(); // 00147DBC
    static s32 create(sead::Vector3f* position, s32 angle, s32 oldRodId, bool isLong); // 001488B8
    static s32 create(s32 ownerId, sead::Vector3f* position, s32 angle, s32 oldRodId, bool isLong); // 00148724
    bool cancel(); // 00147DA0
    void destroy(); // 00148354
    s32 getPillarIds(s32* ids); // 00520828

    ObjSandRodDelegate mGroundDelegate; // 40C
    ObjSandRodDelegate mGroundFilter; // 41C
    ObjSandRodDelegate mPathDelegate; // 42C
    StateMachine<ObjSandRod> mStateMachine; // 43C
    ObjSandRodDelegate unk460; // 460
    f32 mGroundHeight; // 470
    bool mHasContact; // 474
    u8 unk475[0x3];
    f32 mContactHeight; // 478
    f32 mMinHeight; // 47C
    f32 mMaxHeight; // 480
    sead::Vector3f mTargetPosition; // 484
    Timer mTimer; // 490
    s16 mPillarNum; // 49C
    s16 mDestroyIndex; // 49E
    bool mIsLastHalf; // 4A0
    bool mIsSand; // 4A1
    bool mIsDestroyRequested; // 4A2
    bool mIsLong; // 4A3
    s16 mNeedleNum; // 4A4
    u8 unk4A6[0x2];
    s32 mOwnerId; // 4A8
    s32 mPillarIds[16]; // 4AC
    xlink::HandleELink mSightEffects[16]; // 4EC
    xlink::HandleELink mEdgeEffects[16]; // 56C
    sead::Vector3f mOldPillarPositions[16]; // 5EC
    s32 mOldPillarIds[16]; // 6AC
    s32 mOldPillarFrames[16]; // 6EC
    s16 mOldPillarNum; // 72C
    u8 unk72E[0x2];
};
