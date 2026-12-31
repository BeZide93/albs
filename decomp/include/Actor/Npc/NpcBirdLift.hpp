#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcBirdLiftDelegate.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActionInfo;
class Actor;
class ActorModel;
class ActorParam;
class Animator;
class CollisionShape;
class ContactInfo;
class HitInfo;
class ModelResource;
class NpcBirdLift;
struct S_0017B378;
struct S_0017B90C;
struct S_NpcBirdLift_788;
struct S_NpcBirdLift_7D4;
struct S_NpcBirdLift_7DC;
struct S_NpcBirdLift_7E0;
struct S_NpcBirdLift_85C;
class Shadow;

// 0x4 bytes, as far as is known
struct S_0017B378
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_NpcBirdLift_788
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_NpcBirdLift_7D4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_NpcBirdLift_7DC
{
    S_NpcBirdLift_7E0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0017B90C
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_NpcBirdLift_85C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_NpcBirdLift_7E0
{
    S_NpcBirdLift_7E0* unk0; // 0
};

// The white bird of the rental shop's keeper; it carries the rented items off when the player has fallen, and takes the first Sand Rod away.
// 0x88c bytes
class NpcBirdLift : public TalkActor
{
public:
    enum State {
        cState_Wait = 0,
        cState_EventTalk = 1,
        cState_PreCollectRental = 2,
        cState_CollectRental = 3,
        cState_PreCollectSandRod = 4,
        cState_CollectSandRod = 5,
    };

    SEAD_RTTI_OVERRIDE(NpcBirdLift, TalkActor);
    NpcBirdLift(ActorParam* param); // 0017D61C
    ~NpcBirdLift(); // 0017DD40
    virtual void calc(); // 0017D488 v1C
    virtual s32 getAction(ActionInfo* info); // 00524890 v4C
    virtual s32 startAction(ActionInfo* info); // 0017B370 v50
    virtual bool playAnimByName(const sead::SafeString& name); // 0017B90C v5C
    virtual s32 getTalkPosition(sead::Vector3f* out); // 00524898 v60
    virtual void onSpeakStart(); // 0017D584 v64
    virtual void onTalkJoin(); // 0017D564 v70
    virtual void onTalkEnd(); // 0017B620 v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 0017BDA8 v8C
    void updateModel(); // 0017BFB0
    void enterWait(); // 0017B688
    void executeWait(); // 0017D5A4
    void enterEventTalk(); // 0017C6AC
    void executeEventTalk(); // 0017BDE8
    void exitEventTalk(s32 next); // 0017C69C
    void enterPreCollectRental(); // 0017D38C
    void executePreCollectRental(); // 0017CCC8
    void enterCollectRental(); // 0017CD70
    void executeCollectRental(); // 0017C0BC
    void enterPreCollectSandRod(); // 0017D3D8
    void executePreCollectSandRod(); // 0017CED0
    void enterCollectSandRod(); // 0017D250
    void executeCollectSandRod(); // 0017C724
    void fly(s32* angle, s32 a2, bool turnsFreely); // 0017B378
    bool onHit(ContactInfo* contact); // 0017D46C
    void show(); // 0017B8D0
    void hide(); // 0017BF74
    static bool spawnForSandRod(); // 0017D1A0
    static bool removeIfFinished(); // 0017B7F8

    StateMachine<NpcBirdLift> mStateMachine; // 788
    ModelResource* mModelResource; // 7AC
    ActorModel* mModel; // 7B0
    Animator* mAnimator; // 7B4
    CollisionShape* mShape; // 7B8
    Shadow* mShadow; // 7BC
    HitInfo* mHitInfo; // 7C0
    NpcBirdLiftDelegate mHitDelegate; // 7C4
    sead::PtrArrayImpl mItemIds; // 7D4
    s32* mFreeItemId; // 7E0
    s32* mItemIdWork; // 7E4
    s32 mItemIdBuffer[10]; // 7E8
    s32* mItemIdPtrs[10]; // 810
    sead::Vector3f mTargetPosition; // 838
    sead::Vector3f mHomePosition; // 844
    Timer mTimer; // 850
    Timer mItemTimer; // 85C
    s32 mHoverAngle; // 868
    S_0013C688 mFlyAngle; // 86C
    s32 mTalkAngle; // 874
    s32 mTalkAnim; // 878
    s32 mNextTalkAnim; // 87C
    u8 mPhase; // 880
    bool mFacesRight; // 881
    bool mIgnoresWalls; // 882
    bool mIsFinished; // 883
    bool mHasPlayerDied; // 884
    bool mHasTalkTarget; // 885
    u8 unk886[0x2];
    f32 mAnimSpeed; // 888
};

s32 func_006592AC(StateMachine<NpcBirdLift>* a0, s32 a1); // 006592AC

extern s32 sNpcBirdLiftSideAngle;
