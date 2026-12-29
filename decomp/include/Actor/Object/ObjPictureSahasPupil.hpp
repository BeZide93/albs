#pragma once

#include "Actor/Actor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class ObjPictureSahasPupil;
struct S_003899B8;
struct S_ObjPictureSahasPupil_40C;

// 0x4 bytes, as far as is known
struct S_ObjPictureSahasPupil_40C
{
    u8 unk0[0x4];
};

// 0x2c bytes, as far as is known
struct S_003899B8
{
    u8 unk0[0x2a];
    u16 unk2A; // 2A
};

// The painting of Sahasrahla's pupil. It floats up, moves to the NpcMedium and is put away.
// 0x484 bytes
class ObjPictureSahasPupil : public Actor
{
public:
    enum State {
        cState_Display = 0,
        cState_Hide = 1,
        cState_Float = 2,
        cState_Move = 3,
        cState_PutAway = 4,
    };

    SEAD_RTTI_OVERRIDE(ObjPictureSahasPupil, Actor);
    ObjPictureSahasPupil(ActorParam* param); // 003899B8
    ~ObjPictureSahasPupil(); // 00389F70
    virtual void calc(); // 00389820 v1C
    void executeDisplay(); // 003895BC
    void enterDisplay(); // 003897DC
    void enterHide(); // 00389680
    void executeHide(); // 00389898
    void enterFloat(); // 0038979C
    void executeFloat(); // 003893E4
    void enterMove(); // 00389690
    void executeMove(); // 0038989C
    void enterPutAway(); // 00389808
    void executePutAway(); // 003895C0
    void startFloat(); // 00389558
    bool isMoveEnd(); // 00389570
    void startMove(s32* targetId); // 00389584
    void startPutAway(); // 003895A4
    bool isPutAwayEnd(); // 003897C8
    bool isFloatEnd(); // 00389790

    StateMachine<ObjPictureSahasPupil> mStateMachine; // 40C
    sead::Matrix34f mMatrix; // 430
    ActorModel* mModel; // 460
    Animator* mAnimator; // 464
    Animator* mMaterialAnimator; // 468
    s32 mTargetId; // 46C
    sead::Vector3f mTargetPosition; // 470
    s32 mTargetAngle; // 47C
    bool mIsMaterialAnimPlaying; // 480
    bool mIsFloatEnd; // 481
    u8 unk482[0x2];
};
