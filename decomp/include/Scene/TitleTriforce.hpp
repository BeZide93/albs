#pragma once

#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Gfx/LookAtCamera.hpp"
#include "Gfx/PerspectiveProjection.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class Animator;
class ModelResource;

// The Triforce that comes together on the title screen, in front of a black filter that fades away.
// 0x198 bytes
class TitleTriforce : public EventPlayerHost
{
public:
    enum State {
        cState_Sleep = 0,
        cState_Playing = 1,
        cState_Wait = 2,
        cState_FadeOut = 3,
    };

    TitleTriforce(); // 0025FCB4
    virtual void load(ModelResource* resource); // 0025EE50 v5C
    virtual void calc(); // 0025FBA4 v60
    void executeSleep(); // 0025EE4C
    void setUpCamera(); // 0025F4BC
    void enterSleep(); // 0025F76C
    void updateModels(); // 0025F794
    void enterPlaying(); // 0025F9AC
    void executePlaying(); // 0025F374
    void enterWait(); // 0025F414
    void executeWait(); // 0025FCB0
    void enterFadeOut(); // 0025F99C
    void executeFadeOut(); // 0025F354
    void startWait(s32 isSkipped); // 0025F9FC

    EventPlayer mEventPlayer; // 4
    s32 unk44; // 44
    StateMachine<TitleTriforce> mStateMachine; // 48
    ActorModel* mModel; // 6C
    ActorModel* mFilterModel; // 70
    Animator* mAnimator; // 74
    Animator* mMaterialAnimator; // 78
    f32 mFilterAlpha; // 7C
    s32 mFrame; // 80
    sead::LookAtCamera mCamera; // 84
    sead::PerspectiveProjection mProjection; // DC
    bool mIsCameraStarting; // 194
    bool mIsLogoStarting; // 195
    u8 unk196[0x2];
};
