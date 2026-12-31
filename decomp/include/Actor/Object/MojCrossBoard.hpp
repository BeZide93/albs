#pragma once

#include "Actor/EventPlayer.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class CollisionShape;
class EventPlayerTarget;
class MojCrossBoard;
class SRCSignBoard;
struct S_002C425C_0;
struct S_00352908__2C;
struct S_00352908__30;
struct S_MojCrossBoard_788;
class Shadow;
namespace xlink { class RootParam; }

// 0x4 bytes, as far as is known
struct S_MojCrossBoard_788
{
    u8 unk0[0x4];
};

// What effects without a joint of their own follow: a matrix or a position, and a scale.
// 0xc bytes, as far as is known
class xlink::RootParam
{
public:
    RootParam(); // 004A1AEC

    sead::Matrix34f* mMatrix; // 0
    sead::Vector3f* mPosition; // 4
    sead::Vector3f* mScale; // 8
};

// What an event player's effects follow, and the animation and states whose events it plays.
// 0x14 bytes, as far as is known
class EventPlayerTarget
{
public:
    xlink::RootParam mRoot; // 0
    Animator* mAnimator; // C
    StateMachineBase* mStateMachine; // 10
};

// 0x30 bytes, as far as is known
struct S_002C425C_0
{
    u8 unk0[0x28];
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0x14 bytes, as far as is known
struct S_00352908__30
{
    u8 unk0[0x6];
    u8 unk6; // 6
    u8 unk7[0x9];
    EventPlayer* unk10; // 10
};

// 0xa8 bytes, as far as is known
struct S_00352908__2C
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x9c];
    EventPlayer* unkA4; // A4
};

// The sign of a shadow Link met over StreetPass: reading it shows who it is, and it can be taken away.
// 0x7d8 bytes
class MojCrossBoard : public TalkActor
{
public:
    enum State {
        cState_Hide = 0,
        cState_Appear = 1,
        cState_Wait = 2,
        cState_Read = 3,
        cState_Disappear = 4,
    };

    SEAD_RTTI_OVERRIDE(MojCrossBoard, TalkActor);
    MojCrossBoard(ActorParam* param); // 0023E834
    ~MojCrossBoard(); // 0023F198
    virtual void calc(); // 0023E710 v1C
    virtual bool isInRange(); // 0023E630 v34
    virtual void initModelMaterial(); // 0023E684 v40
    virtual s32 getAction(ActionInfo* info); // 005345D4 v4C
    virtual s32 startAction(ActionInfo* info); // 0023DD54 v50
    virtual bool updateTalkAction(s32 action); // 0023DE38 v54
    virtual s32 checkTalkBranch(s32 a1, s32 a2, s32 branch); // 0023DED0 v58
    void enterHide(); // 0023DCD4
    void hideNewMark(); // 0023DCD8
    void showNewMark(); // 0023DF30
    void updatePlacement(); // 0023E21C
    void executeHide(); // 0023E7BC
    void enterAppear(); // 0023E0E8
    void executeAppear(); // 0023DF18
    void enterWait(); // 0023E0A8
    void executeWait(); // 0023E830
    void enterRead(); // 0023E054
    void executeRead(); // 0023E82C
    void enterDisappear(); // 0023E570
    void executeDisappear(); // 0023E0AC

    StateMachine<MojCrossBoard> mStateMachine; // 788
    CollisionShape* mShape; // 7AC
    CollisionBody* mBoardBody; // 7B0
    ActorModel* mModels[4]; // 7B4
    ActorModel* mModel; // 7C4
    Animator* mNewMarkAnimator; // 7C8
    Shadow* mShadow; // 7CC
    bool mIsRemoveRequested; // 7D0
    bool mIsNew; // 7D1
    u8 unk7D2[0x2];
    SRCSignBoard* mSignBoard; // 7D4
};

extern sead::SafeString sMojCrossBoardModelName;
