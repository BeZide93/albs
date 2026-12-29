#pragma once

#include "Actor/TalkActorTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorModel;
class ActorParam;
class Animator;
class ModelResource;
class MojDiary;
struct S_MojDiary_788;

// 0x4 bytes, as far as is known
struct S_MojDiary_788
{
    u8 unk0[0x4];
};

// A diary that opens while the player reads it. It is only there once the save file has a certain flag.
// 0x7b8 bytes
class MojDiary : public TalkActor
{
public:
    enum State {
        cState_OpenWait = 0,
        cState_Open = 1,
        cState_CloseWait = 2,
        cState_Close = 3,
    };

    SEAD_RTTI_OVERRIDE(MojDiary, TalkActor);
    MojDiary(ActorParam* param); // 004D9618
    ~MojDiary(); // 004D9CB4
    virtual void calc(); // 004D9508 v1C
    virtual s32 getAction(ActionInfo* info); // 00585C7C v4C
    virtual s32 startAction(ActionInfo* info); // 004D9310 v50
    virtual bool updateTalkAction(s32 action); // 001E6904 v54
    virtual s32 checkTalkBranch(s32 a1, s32 a2, s32 branch); // 001E6944 v58
    virtual void onTalkEnd(); // 004D93D4 v74
    void executeOpenWait(); // 004D9478
    void enterOpenWait(); // 004D9500
    void enterOpen(); // 004D93F8
    void executeOpen(); // 004D958C
    void enterCloseWait(); // 004D9504
    void executeCloseWait(); // 004D947C
    void enterClose(); // 004D9480
    void executeClose(); // 004D9348

    StateMachine<MojDiary> mStateMachine; // 788
    ModelResource* mModelResource; // 7AC
    ActorModel* mModel; // 7B0
    Animator* mAnimator; // 7B4
};
