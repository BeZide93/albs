#pragma once

#include "Actor/Object/PictureKind.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class CollisionShape;
class Event;
class ModelResource;
class ObjPicture;
class RailMover;
struct S_00144AE0;
struct S_ObjPicture_790;

// 0x7cc bytes, as far as is known
struct S_00144AE0
{
    u8 unk0[0x78c];
    s32 unk78C; // 78C
    u8 unk790[0x38];
    u8 unk7C8; // 7C8
    u8 unk7C9[0x3];
};

// 0x4 bytes, as far as is known
struct S_ObjPicture_790
{
    u8 unk0[0x4];
};

// A painting of one of the seven sages on a wall of Hyrule Castle.
// 0x7cc bytes
class ObjPicture : public TalkActor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Rail = 1,
        cState_Fall = 2,
        cState_SceneChange = 3,
    };

    SEAD_RTTI_OVERRIDE(ObjPicture, TalkActor);
    ObjPicture(ActorParam* param); // 00144F4C
    ~ObjPicture(); // 001458B8
    virtual void init(); // 001E6914 v14
    virtual void calc(); // 00144C10 v1C
    virtual void onEventCalc(Event* event); // 00144A50 v28
    virtual s32 getAction(ActionInfo* info); // 00520598 v4C
    virtual bool updateTalkAction(s32 action); // 001449B4 v54
    void enterWait(); // 001449F8
    void executeWait(); // 00144F48
    void enterRail(); // 001449F4
    void executeRail(); // 00144D80
    void enterFall(); // 001449E4
    void executeFall(); // 00144D04
    void enterSceneChange(); // 00144ADC
    void executeSceneChange(); // 001449FC
    bool brighten(); // 00144AE0

    ModelResource* mModelResource; // 788
    ActorModel* mModel; // 78C
    StateMachine<ObjPicture> mStateMachine; // 790
    Animator* mAnimator; // 7B4
    CollisionShape* mShape; // 7B8
    CollisionBody* mBody; // 7BC
    RailMover* mRailMover; // 7C0
    s32 mAngleX; // 7C4
    u8 mBrightness; // 7C8
    PictureKind mKind; // 7C9
    bool mIsSceneChangeRequested; // 7CA
    bool mIsMoving; // 7CB
};
