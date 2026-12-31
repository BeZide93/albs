#pragma once

#include "Actor/Actor.hpp"
#include "Camera/CameraRequest.hpp"
#include "Math/Vector.hpp"
#include "Scene/ColorFade.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class CollisionShapeOrientedBox;
class ObjPictureZelda;
class RailMover;
struct S_ObjPictureZelda_40C;
struct S_ObjPictureZelda_418;
struct S_ObjPictureZelda_424;
struct S_ObjPictureZelda_42C;
struct S_ObjPictureZelda_444;
struct S_ObjPictureZelda_49C;
struct S_ObjPictureZelda_4E8;

// 0x4 bytes, as far as is known
struct S_ObjPictureZelda_40C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjPictureZelda_49C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjPictureZelda_4E8
{
    u8 unk0[0x4];
};

// 0x1c bytes, as far as is known
struct S_ObjPictureZelda_444
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x128 bytes, as far as is known
struct S_ObjPictureZelda_418
{
    u8 unk0[0x120];
    sead::SafeString unk120; // 120
};

// 0x8 bytes, as far as is known
struct S_ObjPictureZelda_42C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_ObjPictureZelda_424
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// The painting of Princess Zelda: it falls off the wall, floats, is carried by Yuga, and hangs on rails.
// 0x4ec bytes
class ObjPictureZelda : public Actor
{
public:
    enum State {
        cState_Display = 0,
        cState_Float = 1,
        cState_Fall = 2,
        cState_Carry = 3,
        cState_Hide = 4,
        cState_Move = 5,
        cState_Appear = 6,
        cState_Rail = 7,
        cState_EventCamera = 8,
        cState_Flash = 9,
        cState_SenseTalk = 10,
        cState_Revert = 11,
    };

    SEAD_RTTI_OVERRIDE(ObjPictureZelda, Actor);
    ObjPictureZelda(ActorParam* param); // 002CF96C
    ~ObjPictureZelda(); // 002D0394
    virtual void calc(); // 002CF09C v1C
    void executeDisplay(); // 002CE758
    void enterDisplay(); // 002CEF3C
    void enterFloat(); // 002CEA44
    void executeFloat(); // 002CE258
    void enterFall(); // 002CE75C
    void executeFall(); // 002CF134
    void enterCarry(); // 002CEA08
    void executeCarry(); // 002CE148
    void enterHide(); // 002CE9B0
    void executeHide(); // 002CF2EC
    void enterMove(); // 002CE9C0
    void executeMove(); // 002CF448
    void enterAppear(); // 002CEBCC
    void executeAppear(); // 002CE314
    void enterRail(); // 002CE9EC
    void executeRail(); // 002CF7F4
    void enterEventCamera(); // 002CEFCC
    void executeEventCamera(); // 002CEE00
    void enterFlash(); // 002CEA40
    void executeFlash(); // 002CE254
    void enterSenseTalk(); // 002CEFC8
    void executeSenseTalk(); // 002CEA48
    void enterRevert(); // 002CEC9C
    void executeRevert(); // 002CE754
    void playActionAnim(s32 action); // 002CDFC4
    void startMove(s32* targetId); // 002CF064
    void startCarry(); // 002CF084
    void startAppear(s32* targetId); // 002CF114
    void startEventAction(s32 action); // 002CEF40
    bool updateEventCamera(); // 002CECA0

    StateMachine<ObjPictureZelda> mStateMachine; // 40C
    ActorModel* mModel; // 430
    Animator* mAnimator; // 434
    Animator* mMaterialAnimator; // 438
    RailMover* mRailMover; // 43C
    CollisionShapeOrientedBox* mShape; // 440
    CollisionBody* mCollisionBody; // 444
    sead::Matrix34f mBaseMatrix; // 448
    s32 mTargetId; // 478
    s32 mTiltAngle; // 47C
    s32 mLeanAngle; // 480
    s32 mTiltSpeed; // 484
    sead::Vector3f mMoveStartPosition; // 488
    f32 mGroundDistance; // 494
    f32 mFallOffset; // 498
    s32 mFrames; // 49C
    bool mIsHeld; // 4A0
    bool mIsAttached; // 4A1
    bool mIsRailStarted; // 4A2
    u8 unk4A3; // 4A3
    s32 unk4A4; // 4A4
    ColorFade mColorFade; // 4A8
    CameraRequest mCameraRequest; // 4E0
    s32 mCameraStep; // 4E8
};

f32 interpolateSmoothly(f32 start, f32 end, f32 rate); // 002CEFDC

extern sead::SafeString sObjPictureZeldaMaterialAnimNames[1];
extern sead::SafeString sObjPictureZeldaAnimNames[10];
extern sead::Vector3f sObjPictureZeldaHandOffset;
