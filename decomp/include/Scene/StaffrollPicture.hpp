#pragma once

#include "Actor/Object/MojSwitchColor.hpp"
#include "Gfx/LookAtCamera.hpp"
#include "Gfx/PerspectiveProjection.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class Animator;

// The picture of the staff roll that turns around: the back shows while the next one is loaded.
// 0x16c bytes
class StaffrollPicture : public sead::IDisposer
{
public:
    enum State {
        cState_Sleep = 0,
        cState_BackWait = 1,
        cState_BackRoll = 2,
        cState_FrontWait = 3,
        cState_FrontRoll = 4,
    };

    StaffrollPicture(); // 0031DA18
    ~StaffrollPicture(); // 0031E28C
    virtual void calc(); // 0031D4FC v08
    void setupCamera(); // 0031D1B0
    void updateModels(); // 0031D578
    void executeSleep(); // 0031D074
    void enterBackWait(); // 0031D7C8
    void executeBackWait(); // 0031D184
    void enterBackRoll(); // 0031D75C
    void executeBackRoll(); // 0031D094
    void enterFrontWait(); // 0031D8A0
    void executeFrontWait(); // 0031D4C8
    void enterFrontRoll(); // 0031D7E8
    void executeFrontRoll(); // 0031D460
    bool turn(); // 0031D8CC
    void setPictureFrame(f32 frame); // 0031D4D4

    StateMachine<StaffrollPicture> mStateMachine; // 10
    ActorModel* mPictureModel; // 34
    ActorModel* mStencilModel; // 38
    Animator* mChangeAnimator; // 3C
    Animator* mRollAnimator; // 40
    f32 mAlpha; // 44
    f32 mRollFrames; // 48
    Timer mTimer; // 4C
    sead::LookAtCamera mCamera; // 58
    sead::PerspectiveProjection mProjection; // B0
    bool mHasTurnedToBack; // 168
    bool mIsNextReady; // 169
    bool mIsLast; // 16A
    u8 unk16B[0x1];
};
